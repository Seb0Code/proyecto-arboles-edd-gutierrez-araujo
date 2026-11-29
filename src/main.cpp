#include <string>

#include "app/family_manager.hpp"
#include "io/console_output.hpp"
#include "io/menu.hpp"
#include "utils/constants.hpp"
#include "utils/loggers.hpp"

int main() {
    //ConsoleOutput::configureConsole();   // configurar UTF-8 y locale para acentos y caracteres especiales

    Logger logger(Constants::ERROR_LOG_PATH, true, false); // un unico logger para todo el programa
    FamilyManager manager(logger); // Creamos el gestor
    Menu menu(manager, std::string(Constants::CSV_PATH)); // Creamos el menu y lo iniciamos
    menu.run();
    return 0;
}