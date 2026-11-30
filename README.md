# Sucesión familiar mafiosa con árbol binario

Proyecto de Estructuras de Datos (C++17). Prototipo de consola que mantiene informada a una familia mafiosa sobre la línea de sucesión del jefe. Los miembros se cargan desde un CSV, se organizan en un árbol binario y el jefe se reasigna automáticamente cuando muere, va a prisión o pasa de 70 años.

No se usa `std::vector`: las colecciones son una lista enlazada propia y un árbol binario propio.

## Compilar y ejecutar

Requiere un compilador con C++17 (por ejemplo `g++`). Todos los comandos se ejecutan **desde la raíz del proyecto**, la carpeta que contiene `src/` y `bin/`.

```bash
# Con make
make

# Directamente en Linux / macOS / Git Bash
g++ -std=c++17 -I src $(find src -name '*.cpp') -o bin/programa

# Directamente en Windows (PowerShell)
g++ -std=c++17 -I src (Get-ChildItem -Recurse -Filter *.cpp src).FullName -o bin/programa.exe
```
Ejecutar:

```bash
./bin/programa        # Linux / macOS
bin\programa.exe      # Windows (cmd / PowerShell)
```

El programa lee y escribe con rutas relativas (`bin/familia.csv` y `bin/errores.log`), por eso debe ejecutarse desde la raíz.

## Formato del CSV

Archivo de ejemplo: `bin/familia.csv`. Encabezado y columnas, en este orden:

```
id,name,last_name,gender,age,id_boss,is_dead,in_jail,was_boss,is_boss
1,Antonio,Rossi,H,60,0,0,0,0,1
2,Marco,Rossi,H,40,1,0,0,0,0
```

| Columna | Regla |
|---|---|
| `id` | Entero mayor o igual a 1, único |
| `name`, `last_name` | De 2 a 50 caracteres; sin dígitos ni puntuación, salvo `'` y `-` |
| `gender` | `H` o `M` |
| `age` | Entero de 0 a 120 |
| `id_boss` | `id` del jefe directo (padre en el árbol). `0` indica la raíz |
| `is_dead`, `in_jail`, `was_boss`, `is_boss` | `0` o `1` |

Reglas del conjunto:

- Exactamente una raíz (`id_boss = 0`).
- Sin `id` repetidos.
- Nadie es su propio jefe.
- Cada miembro tiene como máximo **dos** sucesores.
- Los registros pueden venir en cualquier orden.
- El encabezado es opcional al leer, pero debe ser exacto si está. Se aceptan finales de línea `\r\n` y BOM de UTF-8.

**La carga es todo o nada.** Si hay cualquier error, no se carga nada y el detalle (línea y columna) queda en `bin/errores.log`. Si ya había datos cargados, se conservan.

## Opciones del menú

| Opción | Qué hace |
|---|---|
| 1. Cargar archivo CSV | Pide la ruta (Enter usa `bin/familia.csv`) y construye el árbol |
| 2. Ver línea de sucesión | Lista en preorden solo a los miembros **vivos** y marca al jefe actual |
| 3. Buscar miembro por ID | Muestra la ficha completa |
| 4. Editar miembro | Cambia nombre, apellido, género, edad, fallecido, preso, si fue jefe y si es jefe actual (no id ni id_boss). Muestra el resultado y pide confirmación |
| 5. Reportar muerte de un miembro | Marca al miembro como fallecido y reasigna el jefe si hace falta |
| 6. Agregar miembro | Alta en ejecución: el miembro entra vivo y libre, debajo de un jefe existente con lugar |
| 7. Guardar cambios | Reescribe el CSV (la primera vez conserva una copia `.bak`) |
| 0. Salir | Si hay cambios sin guardar, ofrece guardar, salir sin guardar o volver |

Las opciones 2 a 7 están bloqueadas hasta cargar un CSV. En las preguntas con `C` se cancela la operación. Al editar, Enter conserva el valor actual.

Después de editar, reportar una muerte o agregar, el programa avisa si cambió el jefe o si la familia quedó sin jefe.

## Reglas de sucesión

Un miembro es **elegible** si está vivo, libre (fuera de la cárcel) y tiene 70 años o menos. Cuando el jefe actual muere, va a prisión o pasa de 70 años, el nuevo jefe se busca en este orden. Se recorre en preorden y el primer sucesor es el hijo izquierdo:

1. En el subárbol del jefe actual (izquierda y luego derecha). Si el jefe actual sigue vivo y libre pero pasa de 70 años y no tiene sucesores libres en su subárbol, conserva el cargo.
2. Subiendo por los ancestros: el subárbol de su compañero sucesor y luego el propio compañero.
3. Respaldo: el anterior jefe libre más cercano subiendo por sus ancestros y, si no hay ninguno, el primer miembro libre del árbol.
4. Si no queda ningún libre, se usan los presos vivos, empezando por los más cercanos al jefe actual.
5. Si el jefe actual sigue vivo y libre y nadie más puede reemplazarlo, se queda en el puesto aunque pase de 70 años.
6. Si no hay nadie, la familia queda sin jefe y el programa lo avisa.

El jefe anterior queda con `was_boss = 1` e `is_boss = 0`. Solo hay un jefe a la vez: si el CSV trae cero o varios `is_boss = 1`, o el jefe marcado ya no es elegible, la carga lo ajusta, avisa y marca cambios sin guardar.

## Estructura del proyecto

```
.
├── README.md
├── Makefile
├── bin/
│   └── familia.csv          datos de prueba (el ejecutable y errores.log se generan aquí)
└── src/
    ├── main.cpp             crea logger, gestor y menú
    ├── app/                 family_manager       casos de uso: carga, edición, alta, guardado
    ├── io/                  menu, console_input, console_output, csv_handler
    ├── tree/                binary_tree, tree_builder      árbol y reglas de sucesión
    ├── validators/          validator, integrity_rules     validación de campos y del conjunto
    ├── structures/          linked_list                    lista enlazada propia
    ├── models/              member
    └── utils/               string_utils, constants, loggers
```

Arquitectura por capas: el menú solo habla con el usuario y le pide todo a `FamilyManager`; el gestor posee el árbol y no imprime nada; las capas bajas devuelven resultados y no escriben en consola ni en el log. El menú nunca toca nodos: trabaja con copias de `Member`.

## Decisiones y supuestos

- Los registros desordenados se cargan primero a una lista auxiliar y se insertan en el árbol por pasadas, hasta que no se pueda ubicar a nadie más.
- Primer sucesor insertado = hijo izquierdo; segundo = hijo derecho. El CSV se guarda en preorden, así que al recargar el árbol conserva su forma.
- `is_boss` y `was_boss` pueden editarse desde el menú, pero el sistema garantiza que haya un único jefe activo y reevalúa la sucesión tras cada cambio.
- La línea de sucesión incluye a los presos vivos (aparecen como "Preso") pero un preso solo llega a jefe si no hay ningún libre.
- Guardar usa un archivo temporal y lo reemplaza en un solo paso; si falla, el original no se modifica. Si el CSV está abierto en Excel, cierra el archivo y reintenta.
- Los errores y avisos se registran en `bin/errores.log` con el formato `[fecha] [NIVEL] [módulo] mensaje`.

## Reparto del trabajo

| Integrante | Parte |
|---|---|
| Sebastián Gutiérrez | Carga y escritura del CSV, validaciones, logger, gestor general y consola |
| David Araujo | Árbol binario, construcción del árbol, reglas de sucesión y Modelos |