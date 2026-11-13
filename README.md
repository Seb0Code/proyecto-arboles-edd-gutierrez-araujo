# Sistema de Sucesión - Familia de la Mafia Italiana

Prototipo en **C++** que modela la jerarquía y línea de sucesión de una familia mafiosa mediante un **Árbol Binario** cargado desde un archivo `.csv`. El sistema gestiona automáticamente el cambio de mando ante muerte, encarcelamiento o retiro por edad (+70 años) del jefe actual.



---

## Características Principales

* **Carga desde CSV:** Lectura y parseo de datos (`id`, `name`, `last_name`, `gender`, `age`, `id_boss`, `is_dead`, `in_jail`, `was_boss`, `is_boss`) para construir el árbol binario en memoria.
* **Línea de Sucesión:** Visualización ordenada de los miembros vivos candidatos al liderazgo.
* **Sucesión Automática:** Reasignación del puesto de jefe aplicando reglas de cercanía, libertad, estado vital y límite de edad (70 años), incluyendo respaldo para sucesores en prisión si no quedan candidatos libres.
* **Edición de Nodos:** Modificación de atributos de cualquier miembro (manteniendo inmutables el `id` y `id_boss`).
* **Gestión de Memoria:** Implementación pura mediante punteros y estructuras enlazadas (sin uso de `std::vector`).

---

## Requisitos Previos

Para compilar y ejecutar este proyecto necesitas tener instalado en tu sistema:

* **Compilador de C++:** `g++` (GCC 9 o superior) o `clang++` con soporte para **C++17** o superior.
* **Sistema Operativo:** Linux, macOS o Windows (usando MinGW / MSYS2 / WSL).
* **Git:** Para clonar el repositorio.
* *Dependencias externas:* Ninguna. Solo utiliza librerías estándar (`<iostream>`, `<fstream>`, `<sstream>`, `<string>`).

---

## Estructura del Proyecto

El repositorio respeta la organización requerida con separación de código fuente y binarios/datos:

```text
nombre_del_repositorio/
├── bin/
│   ├── datos.csv           # Archivo CSV con los datos iniciales de prueba
│   └── programa            # Ejecutable generado tras la compilación (programa.exe en Windows)
├── src/
│   ├── main.cpp            # Punto de entrada y menú principal
│   ├── arbol_sucesion.hpp  # Definición de nodos y clase del Árbol Binario
│   └── arbol_sucesion.cpp  # Lógica de sucesión, búsqueda y carga de CSV
└── README.md               # Documentación del proyecto
```

*(Nota: Asegúrate de actualizar los nombres de los archivos dentro de `src/` y `bin/` en esta sección si usaste otros nombres).*

---

## Compilación e Instalación

Sigue estos pasos desde la terminal en la raíz del proyecto para generar el ejecutable dentro de la carpeta `bin/`:

### 1. Clonar el repositorio
```bash
git clone https://github.com
cd nombre-del-repositorio
```

### 2. Compilar el código fuente
Asegúrate de que la carpeta `bin` exista y ejecuta el compilador apuntando a todos los `.cpp` dentro de `src/`:

**En Linux / macOS:**
```bash
mkdir -p bin
g++ -std=c++17 -Wall -Wextra src/*.cpp -o bin/programa
```

**En Windows (CMD / PowerShell con MinGW):**
```powershell
if not exist bin mkdir bin
g++ -std=c++17 -Wall -Wextra src/*.cpp -o bin/programa.exe
```

---

## Ejecución y Uso

**Importante:** Como el archivo `.csv` de prueba reside dentro de la carpeta `bin/`, debes ejecutar el programa posicionándote dentro de `bin/` (o asegurándote de que la ruta relativa al `.csv` coincida):

**En Linux / macOS:**
```bash
cd bin
./programa
```

**En Windows:**
```powershell
cd bin
.\programa.exe
```

### Formato del archivo `.csv` de prueba (`bin/datos.csv`)
El programa espera un archivo delimitado por comas con las siguientes 10 columnas:

```csv
id,name,last_name,gender,age,id_boss,is_dead,in_jail,was_boss,is_boss
1,Vito,Corleone,H,68,0,0,0,0,1
2,Sonny,Corleone,H,35,1,0,0,0,0
3,Michael,Corleone,H,30,1,0,0,0,0
```

* **`gender`:** `H` (Hombre) o `M` (Mujer).
* **`is_dead`, `in_jail`, `was_boss`, `is_boss`:** `1` (Sí / Afirmativo) o `0` (No / Negativo).

---

## Autores

* **Sebastián Gutiérrez** - *Parte A* - [@Seb0Code](https://github.com)
* **David Araujo** - *Parte B* - [@noonecaresok](https://github.com)
