#include "io/menu.hpp"

#include "io/console_input.hpp"
#include "io/console_output.hpp"
#include "structures/linked_list.hpp"
#include "utils/constants.hpp"
#include "utils/string_utils.hpp"
#include "validators/validator.hpp"

namespace {

    // Para usar directamente los estados de entrada
    using ConsoleInput::InputStatus;

    // contiene las opciones del menu y como es su estructura
    struct MenuOption {
        int key;
        const char* label;
        bool requires_data;
    };

    // Opciones del menu 
    const MenuOption OPTIONS[] = {
        {1, "Cargar archivo CSV",            false},
        {2, "Ver linea de sucesion",         true},
        {3, "Buscar miembro por ID",         true},
        {4, "Editar miembro",                true},
        {5, "Reportar muerte de un miembro", true},
        {6, "Agregar miembro",               true},
        {7, "Guardar cambios",               true},
        {0, "Salir",                         false}
    };
    const int OPTION_COUNT = sizeof(OPTIONS) / sizeof(OPTIONS[0]);

    //tiempo q se deja visible un aviso corto antes de limpiar la pantalla
    const int NOTICE_MS = 1600;

    // APARTADO de Mensajes y pantallas visibles para el usuario

    // Avisos cortos que se muestran y se espera un instante para que el usuario alcance a leerlo
    void notice(const std::string& message) {
        ConsoleOutput::printLine(message);
        ConsoleOutput::sleepMs(NOTICE_MS);
    }

    // crear una nueva pantalla con su titulo
    void screen(const std::string& title) {
        ConsoleOutput::clearScreen();
        ConsoleOutput::printBanner(title);
        ConsoleOutput::printLine("");
    }

    // APARTADO de Lectura

    // Resultado de una pregunta de texto
    enum class Ask { VALUE, KEEP, CANCEL };

    // Repite la pregunta hasta que accept(texto) sea true
    //  - 'C' cancela 
    //  - Si el usuario ingresa una linea vacia se mantiene el valor actual o si no, vuelve a preguntar.
    // readString devuelve ERROR solo cuando la linea esta vacia.
    template <typename Accept>
    Ask askField(const std::string& prompt, bool allow_keep, Accept accept) {
        while (true) {
            ConsoleOutput::printPrompt(prompt);
            std::string text;
            InputStatus status = ConsoleInput::readString(text);

            if (status == InputStatus::CANCELLED) return Ask::CANCEL;
            if (status == InputStatus::ERROR) {
                if (allow_keep) return Ask::KEEP;
                ConsoleOutput::printLine("  [!] No puede quedar vacio. Intenta de nuevo (C = cancelar).");
                continue;
            }
            if (accept(text)) return Ask::VALUE;
            ConsoleOutput::printLine("  [!] Valor no valido. Intenta de nuevo (C = cancelar).");
        }
    }

    Ask askId(const std::string& prompt, int& id) {
        return askField(prompt, false, [&](const std::string& t) { return Validator::isValidId(t, id); });
    }

    // Pregunta de decision: repite hasta recibir una tecla de valid_keys 
    char askChoice(const std::string& question, const std::string& choices_text, const std::string& valid_keys) {
        while (true) {
            ConsoleOutput::printDecisionPrompt(question, choices_text);
            ConsoleOutput::printPrompt();
            std::string text = string_utils::toUpper(string_utils::trim(ConsoleInput::readLine()));

            // si la opcion ocupa mas de un caracter no es valida
            if (text.size() == 1 && valid_keys.find(text[0]) != std::string::npos) return text[0];
            ConsoleOutput::printLine("  [!] Opcion no valida. Teclas permitidas: " + valid_keys);
        }
    }

    // APARTADO de Presentacion 

    // Imprime datos basicos de un miembro para mostrar informaicon rapida, si el id es 0 significa que no existe ese miembro
    std::string describe(const FamilyManager& manager, int id) {
        if (id == 0) return "(nadie)"; // Si el miembro no es valido
        Member m;
        // Buscamos el miembro
        if (!manager.findMember(id, m)) return "id " + std::to_string(id);
        // se devuelve la descripcion breve
        return m.getName() + " " + m.getLastName() + " (id " + std::to_string(id) + ")";
    }

    // Avisa si el jefe cambio o si la familia se quedo sin jefe
    void reportBossChange(const FamilyManager& manager, const BossChange& change) {
        // si se quedo sin jefe
        if (change.newBossId == 0) {
            ConsoleOutput::printLine("[AVISO] No hay sucesor disponible: la familia se quedo sin jefe.");
        } 
        // si el jefe cambio
        else if (change.changed()) {
            ConsoleOutput::printLine("[AVISO] El jefe cambio: " + describe(manager, change.oldBossId) +
                                     " -> " + describe(manager, change.newBossId));
        }
    }

} // namespace

Menu::Menu(FamilyManager& manager, const std::string& default_csv_path)
    : manager_(manager), csv_path_(default_csv_path) {}

// El menu se redibuja en cada vuelta y se actualizan las etiquetas [BLOQUEADO]  con el estado actual,
void Menu::showMenu() const {
    std::string labels[OPTION_COUNT];
    bool blocked[OPTION_COUNT];
    for (int i = 0; i < OPTION_COUNT; ++i) {
        labels[i] = OPTIONS[i].label;
        blocked[i] = OPTIONS[i].requires_data && !manager_.isDataLoaded(); // guarda true o false
    }

    // Limpiamos la pantalla antes de mostrar el menu
    ConsoleOutput::clearScreen();
    ConsoleOutput::printMenu("SUCESION FAMILIAR", labels, blocked, OPTION_COUNT);

    // si ya se cargaron datos
    if (manager_.isDataLoaded()) {
        // se muestra debajo la ruta del csv y el jefe actual
        ConsoleOutput::printLine(" Datos: " + csv_path_ + "  |  Jefe actual: " +
                                 describe(manager_, manager_.getCurrentBossId()));

        // Si hay datos sin guardar se avisa al uduario
        if (manager_.hasUnsavedChanges()) {
            ConsoleOutput::printLine(" [AVISO] Hay cambios sin guardar (opcion 7).");
        }
    }
    // si no se avisa que no hay dato cargados
    else {
        ConsoleOutput::printLine(" No hay datos cargados. Empieza por la opcion 1.");
    }
    ConsoleOutput::printLine("");
}

// Ejecuta el menu
void Menu::run() {
    bool running = true;
    // Mientras que el usuario no confirme la salida // running == false signica q  el usuairo confirmo la salida
    while (running) {
        showMenu(); // Mostrar el menu y pedir la opcion debajo
        ConsoleOutput::printPrompt("Elige una opcion: ");
        int choice = -1;

        // Obtenemos la opcion elegida
        InputStatus status = ConsoleInput::readInt(choice);

        // Si la entrada no fue valida se avisa y se reinicia el menu
        if (status != InputStatus::OK) {
            notice("  [!] Opcion no valida: escribe el numero de una opcion del menu.");
            continue;
        }

        // ALmcaenar la opcion elgida y poder acceder a los datos de dicha opcion
        const MenuOption* option = nullptr;

        // SE recorren las opciones para verificar cual se escogio
        for (int i = 0; i < OPTION_COUNT; ++i) {
            if (OPTIONS[i].key == choice) option = &OPTIONS[i];
        }

        // si no escogio ninguna
        if (option == nullptr) {
            notice("  [!] La opcion " + std::to_string(choice) + " no existe.");
            continue;
        }

        // si la opcion requiere que se hayan cargado los datos y no se han cargado
        if (option->requires_data && !manager_.isDataLoaded()) {
            notice("  [AVISO] La opcion \"" + std::string(option->label) + "\" esta bloqueada: primero carga el CSV con la opcion 1.");
            continue;
        }

        // Ya validada la opcion se ejecuta el codigo correpondiente
        switch (choice) {
            case 1: loadData(); break;
            case 2: showSuccessionLine(); break;
            case 3: searchMember(); break;
            case 4: editMember(); break;
            case 5: reportDeath(); break;
            case 6: addMember(); break;
            case 7: saveChanges(); break;
            case 0: running = !confirmExit(); break; // pedimos la confirmacion del usuario para salir definitivamente
        }
    }

    ConsoleOutput::clearScreen();
    ConsoleOutput::printLine("Hasta luego.");
    ConsoleOutput::sleepMs(1000);
}

void Menu::loadData() {
    screen("CARGAR ARCHIVO CSV");

    // si los datos ya estan cargador
    if (manager_.isDataLoaded()) {
        ConsoleOutput::printLine("Ya hay datos cargados.");
        // Si hay cambios pendientes se avisa
        if (manager_.hasUnsavedChanges()) {
            ConsoleOutput::printLine("[AVISO] Hay cambios sin guardar que se perderian.");
        }

        // Preguntamos si quiere remplazar los datos actuales con los datos en memoria
        if (askChoice("Reemplazar los datos actuales?", "[E] Reemplazar  [C] Cancelar", "EC") == 'C') {
            // Si no se logra se cancela carga y se avisa
            notice("[AVISO] Carga cancelada. Se conservan los datos actuales.");
            return;
        }
        ConsoleOutput::printLine("");
    }

    ConsoleOutput::printPrompt("Ruta del CSV (Enter = " + csv_path_ + ", C = cancelar): ");
    std::string path;
    InputStatus status = ConsoleInput::readString(path);

    // si el usuario cancelo
    if (status == InputStatus::CANCELLED) {
        notice("[AVISO] Carga cancelada.");
        return;
    }

    // Si ingreso enter , o sea error
    if (status == InputStatus::ERROR) path = csv_path_;

    ConsoleOutput::printLine("Cargando '" + path + "'...");
    ConsoleOutput::sleepMs(500);

    // se llama al manger para que cargue el csv y se avisa que la carga fue exitosa
    if (manager_.loadFromCsv(path)) {
        csv_path_ = path;
        ConsoleOutput::printLine("");
        ConsoleOutput::printLine("Carga completada: " + std::to_string(manager_.getMemberCount()) + " miembro(s).");
        ConsoleOutput::printLine("Jefe actual: " + describe(manager_, manager_.getCurrentBossId()));

        // Si habian datos sin guardar se avisa de la actualizacion
        if (manager_.hasUnsavedChanges()) {
            ConsoleOutput::printLine("[AVISO] Al cargar se ajusto el jefe respecto al CSV. Debes usar la opcion 7 para guardar.");
        }
    }
    // si no se pudo se notifica
    else {
        ConsoleOutput::printLine("");
        ConsoleOutput::printLine("[ERROR] No se pudo cargar el archivo. El detalle esta en " +
                                 std::string(Constants::ERROR_LOG_PATH) + ".");
        ConsoleOutput::printLine("Verifica que la ruta exista (el programa se ejecuta desde la raiz del proyecto).");
        // si ya habian datos cargados se conservan y se avisan
        if (manager_.isDataLoaded()) {
            ConsoleOutput::printLine("Se conservan los datos que ya estaban cargados.");
        }
    }
    ConsoleOutput::pause();
}

void Menu::showSuccessionLine() {
    screen("LINEA DE SUCESION");

    LinkedList line;

    // si no se logro obtener la linea de sucesion
    if (!manager_.getSuccessionLine(line)) {
        ConsoleOutput::printLine("[ERROR] No se pudo obtener la linea de sucesion.");
    }
    // se imprime la linea de sucesion
    else {
        ConsoleOutput::printSuccessionList(line);
        ConsoleOutput::printLine("(Solo miembros vivos, en preorden. Los presos aparecen pero no pueden ser jefe.)");
        if (manager_.getCurrentBossId() == 0) {
            ConsoleOutput::printLine("[AVISO] No hay jefe asignado.");
        }
    }
    ConsoleOutput::pause();
}

void Menu::searchMember() {
    screen("BUSCAR MIEMBRO");

    int id = 0;
    // Si el usuraio cancelo la opcion
    if (askId("ID del miembro (C = cancelar): ", id) == Ask::CANCEL) {
        notice("[AVISO] Busqueda cancelada.");
        return;
    }

    Member m;
    ConsoleOutput::printLine("");

    // si no se encontro
    if (!manager_.findMember(id, m)) {
        ConsoleOutput::printLine("[AVISO] No existe un miembro con id " + std::to_string(id) + ".");
    } 
    // caso contrario mostramos detalle
    else {
        ConsoleOutput::printMemberDetails(m);
    }
    ConsoleOutput::pause();
}

void Menu::editMember() {
    screen("EDITAR MIEMBRO");

    int id = 0;
    // Si el usuraio cancelo la opcion
    if (askId("ID del miembro a editar (C = cancelar): ", id) == Ask::CANCEL) {
        notice("[AVISO] Edicion cancelada.");
        return;
    }

    Member copy;   // se crea una copia para no editar el original ydespues se remplaza

    // si no se encontro
    if (!manager_.findMember(id, copy)) {
        ConsoleOutput::printLine("[AVISO] No existe un miembro con id " + std::to_string(id) + ".");
        ConsoleOutput::pause();
        return;
    }

    ConsoleOutput::printLine("");
    ConsoleOutput::printMemberDetails(copy);
    ConsoleOutput::printLine("Enter deja el valor actual. C cancela. (El id y el jefe directo no se pueden cambiar.)");
    ConsoleOutput::printLine("");

    std::string text;
    char gender = 'H';
    int age = 0;
    bool flag = false;
    Ask result;

    // Se piden los campos al usuario y se pasa una funcion de validacion como parametro para aplicar la validacion 
    // y tambien modificar la variable externa
    result = askField("Nombre [" + copy.getName() + "]: ", true, [&](const std::string& t) {
        if (!Validator::isValidName(t)) return false;
        text = t; return true; });
    
    // Si el usuario cancelo
    if (result == Ask::CANCEL) { notice("[AVISO] Edicion cancelada. No se hicieron cambios."); return; }
    // Si el usuario ingreso un valor correcto se modifica la copia
    if (result == Ask::VALUE) copy.setName(text);

    result = askField("Apellido [" + copy.getLastName() + "]: ", true, [&](const std::string& t) {
        if (!Validator::isValidName(t)) return false;
        text = t; return true; });
    
    // Si el usuario cancelo
    if (result == Ask::CANCEL) { notice("[AVISO] Edicion cancelada. No se hicieron cambios."); return; }
    // Si el usuario ingreso un valor correcto se modifica la copia
    if (result == Ask::VALUE) copy.setLastName(text);

    result = askField(std::string("Genero H/M [") + copy.getGender() + "]: ", true, [&](const std::string& t) {
        return Validator::isValidGender(t, gender); });
    
    // Si el usuario cancelo
    if (result == Ask::CANCEL) { notice("[AVISO] Edicion cancelada. No se hicieron cambios."); return; }
    // Si el usuario ingreso un valor correcto se modifica la copia
    if (result == Ask::VALUE) copy.setGender(gender);

    result = askField("Edad [" + std::to_string(copy.getAge()) + "]: ", true, [&](const std::string& t) {
        return Validator::isValidAge(t, age); });
    
    // Si el usuario cancelo
    if (result == Ask::CANCEL) { notice("[AVISO] Edicion cancelada. No se hicieron cambios."); return; }
    // Si el usuario ingreso un valor correcto se modifica la copia
    if (result == Ask::VALUE) copy.setAge(static_cast<short>(age));

    result = askField(std::string("Fallecido 0=no 1=si [") + (copy.isDead() ? "1" : "0") + "]: ", true, [&](const std::string& t) {
        return Validator::isValidBool(t, flag); });
    
    // Si el usuario cancelo
    if (result == Ask::CANCEL) { notice("[AVISO] Edicion cancelada. No se hicieron cambios."); return; }
    // Si el usuario ingreso un valor correcto se modifica la copia
    if (result == Ask::VALUE) copy.setIsDead(flag);

    result = askField(std::string("Preso 0=no 1=si [") + (copy.inJail() ? "1" : "0") + "]: ", true, [&](const std::string& t) {
        return Validator::isValidBool(t, flag); });
    
    // Si el usuario cancelo
    if (result == Ask::CANCEL) { notice("[AVISO] Edicion cancelada. No se hicieron cambios."); return; }
    // Si el usuario ingreso un valor correcto se modifica la copia
    if (result == Ask::VALUE) copy.setInJail(flag);

    result = askField(std::string("Fue jefe 0=no 1=si [") + (copy.wasBoss() ? "1" : "0") + "]: ", true, [&](const std::string& t) {
        return Validator::isValidBool(t, flag); });

    // Si el usuario cancelo
    if (result == Ask::CANCEL) { notice("[AVISO] Edicion cancelada. No se hicieron cambios."); return; }
    // Si el usuario ingreso un valor correcto se modifica la copia
    if (result == Ask::VALUE) copy.setWasBoss(flag);

    result = askField(std::string("Es jefe actual 0=no 1=si [") + (copy.isBoss() ? "1" : "0") + "]: ", true, [&](const std::string& t) {
        return Validator::isValidBool(t, flag); });

    // Si el usuario cancelo
    if (result == Ask::CANCEL) { notice("[AVISO] Edicion cancelada. No se hicieron cambios."); return; }
    // Si el usuario ingreso un valor correcto se modifica la copia
    if (result == Ask::VALUE) {
        if (copy.isBoss() && !flag) {
            ConsoleOutput::printLine("  [AVISO] El jefe actual no puede quedar sin cargo: para cambiarlo, marca a otro miembro como jefe.");
        } else {
            copy.setIsBoss(flag);
        }
    }

    // si no es cancel o value, es keep, entonces se mantienen

    // imprimimos detalles de como quedaria
    ConsoleOutput::printLine("");
    ConsoleOutput::printLine("Asi quedaria el miembro:");
    ConsoleOutput::printMemberDetails(copy);

    // Se pide la confirmacion
    if (askChoice("Aplicar los cambios?", "[G] Guardar cambios  [C] Cancelar", "GC") == 'C') {
        notice("[AVISO] Edicion cancelada. No se hicieron cambios.");
        return;
    }

    BossChange change;
    ConsoleOutput::printLine("");
    if (manager_.editMember(id, copy, change)) {
        ConsoleOutput::printLine("Miembro actualizado (en memoria; usa la opcion 7 para guardar en el CSV).");
        reportBossChange(manager_, change);
    } else {
        ConsoleOutput::printLine("[ERROR] No se pudo editar el miembro.");
    }
    ConsoleOutput::pause();
}

void Menu::reportDeath() {
    screen("REPORTAR MUERTE");

    int id = 0;

    // si cancelo
    if (askId("ID del miembro fallecido (C = cancelar): ", id) == Ask::CANCEL) {
        notice("[AVISO] Operacion cancelada.");
        return;
    }

    Member m;
    ConsoleOutput::printLine("");

    // buscamos
    if (!manager_.findMember(id, m)) {
        ConsoleOutput::printLine("[AVISO] No existe un miembro con id " + std::to_string(id) + ".");
        ConsoleOutput::pause();
        return;
    }

    // si ya estaba muerto
    if (m.isDead()) {
        ConsoleOutput::printLine("[AVISO] Ese miembro ya esta registrado como fallecido.");
        ConsoleOutput::pause();
        return;
    }

    // se imprimen detalles de ese miembro antes de realizar alguna operaciony se pide confirmacion
    ConsoleOutput::printMemberDetails(m);
    if (askChoice("Reportar su muerte?", "[E] Confirmar  [C] Cancelar", "EC") == 'C') {
        notice("[AVISO] Operacion cancelada. No se hicieron cambios.");
        return;
    }

    BossChange change;
    ConsoleOutput::printLine("");

    // se reporta la muerte y si hubo cambio de jefe, sino error
    if (manager_.reportDeath(id, change)) {
        ConsoleOutput::printLine("[OK] Muerte registrada en memoria (usa la opcion 7 para guardar en el CSV).");
        reportBossChange(manager_, change);
    } else {
        ConsoleOutput::printLine("[ERROR] No se pudo registrar la muerte.");
    }
    ConsoleOutput::pause();
}


void Menu::addMember() {
    screen("AGREGAR MIEMBRO");
    ConsoleOutput::printLine("C cancela en cualquier pregunta. El miembro nuevo entra vivo y libre.");
    ConsoleOutput::printLine("");

    int id = 0, id_boss = 0, age = 0;
    char gender = 'H';
    std::string name, last_name;

    if (askField("ID nuevo: ", false, [&](const std::string& t) {
            if (!Validator::isValidId(t, id)) return false;
            Member existing;
            if (manager_.findMember(id, existing)) {
                ConsoleOutput::printLine("  [!] Ya existe un miembro con ese id.");
                return false;
            }
            return true; }) == Ask::CANCEL) { notice("[AVISO] Alta cancelada."); return; }

    if (askField("Nombre: ", false, [&](const std::string& t) {
            if (!Validator::isValidName(t)) return false;
            name = t; return true; }) == Ask::CANCEL) { notice("[AVISO] Alta cancelada."); return; }

    if (askField("Apellido: ", false, [&](const std::string& t) {
            if (!Validator::isValidName(t)) return false;
            last_name = t; return true; }) == Ask::CANCEL) { notice("[AVISO] Alta cancelada."); return; }

    if (askField("Genero (H/M): ", false, [&](const std::string& t) {
            return Validator::isValidGender(t, gender); }) == Ask::CANCEL) { notice("[AVISO] Alta cancelada."); return; }

    if (askField("Edad: ", false, [&](const std::string& t) {
            return Validator::isValidAge(t, age); }) == Ask::CANCEL) { notice("[AVISO] Alta cancelada."); return; }

    if (askField("ID del jefe directo: ", false, [&](const std::string& t) {
            return Validator::isValidBossId(t, id_boss); }) == Ask::CANCEL) { notice("[AVISO] Alta cancelada."); return; }

    // Un miembro nuevo entra vivo, libre y sin banderas de jefe
    Member member(id, name, last_name, gender, static_cast<short>(age), id_boss, false, false, false, false);

    ConsoleOutput::printLine("");
    ConsoleOutput::printLine("Se agregara este miembro:");
    ConsoleOutput::printMemberDetails(member);
    if (askChoice("Agregarlo?", "[G] Agregar  [C] Cancelar", "GC") == 'C') {
        notice("[AVISO] Alta cancelada.");
        return;
    }

    BossChange change;
    ConsoleOutput::printLine("");
    AddResult result = manager_.addMember(member, change);
    if (result == AddResult::OK) {
        ConsoleOutput::printLine("[OK] Miembro agregado (en memoria; usa la opcion 7 para guardar en el CSV).");
        reportBossChange(manager_, change);
    } else {
        ConsoleOutput::printLine("[ERROR] No se pudo agregar: " + toString(result) + ".");
    }
    ConsoleOutput::pause();
}

void Menu::saveChanges() {
    screen("GUARDAR CAMBIOS");

    // si no habia cambios pendientes
    if (!manager_.hasUnsavedChanges()) {
        ConsoleOutput::printLine("[AVISO] No hay cambios sin guardar.");
        ConsoleOutput::pause();
        return;
    }

    // confirmacion
    ConsoleOutput::printLine("Se sobrescribira " + csv_path_ + " (la primera vez se conserva una copia .bak).");
    if (askChoice("Guardar ahora?", "[G] Guardar  [C] Cancelar", "GC") == 'C') {
        notice("[AVISO] Guardado cancelado. Los cambios siguen en memoria.");
        return;
    }

    ConsoleOutput::printLine("");

    // se guarda al csv  o se avisa del error
    if (manager_.saveToCsv(csv_path_)) {
        ConsoleOutput::printLine("[OK] Cambios guardados en " + csv_path_ + ".");
    } else {
        ConsoleOutput::printLine("[ERROR] No se guardo. Si el CSV esta abierto en un programa externo, cierralo y reintente de nuevo.");
        ConsoleOutput::printLine("Los cambios siguen en memoria.");
    }
    ConsoleOutput::pause();
}

bool Menu::confirmExit() {
    if (!manager_.hasUnsavedChanges()) return true;

    // si hay cambios sin guardar avisamos

    screen("SALIR");
    ConsoleOutput::printLine("[AVISO] Hay cambios sin guardar.");
    char key = askChoice("Que deseas hacer?", "[G] Guardar y salir  [S] Salir sin guardar  [C] Volver", "GSC");
    if (key == 'S') return true;
    if (key == 'C') return false;

    // si desea guardar  
    ConsoleOutput::printLine("");
    if (manager_.saveToCsv(csv_path_)) {
        ConsoleOutput::printLine("[OK] Cambios guardados.");
        ConsoleOutput::sleepMs(NOTICE_MS);
        return true;
    }

    // si se produjo error en el guardado
    ConsoleOutput::printLine("[ERROR] No se pudo guardar.");
    ConsoleOutput::pause();
    return false;
}