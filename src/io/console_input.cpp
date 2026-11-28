#include "console_input.hpp"

#include <iostream>

#include "../validators/validator.hpp"
#include "../utils/string_utils.hpp"

std::string ConsoleInput::toString(InputStatus inputResult) {
    switch (inputResult) {
        case InputStatus::OK: return "OK";
        case InputStatus::CANCELLED: return "Operacion Cancelada por el usuario";
        case InputStatus::ERROR: return "Contenido invalido o erroneo ingresado por el usuario";
    }
    return "error desconocido";
}

bool ConsoleInput::isCancel(const std::string &input) {
    // Procesar la entrada
    std::string processedInput = string_utils::trim(input);
    
    // Entrada de datos con tamaño distinto a un caracter
    if (processedInput.size() != 1) return false;

    return "C" == string_utils::toUpper(processedInput);
}

std::string ConsoleInput::readLine() {   
    // Si el flujo tiene algun estado de error previo lo limpiamos
    if (std::cin.fail() && !std::cin.eof()) {
        std::cin.clear(); // Limpia el estado de error
    }

    std::string input;

    // Leemos la linea
    if (!std::getline(std::cin, input)) {
        // Si ocurrio un fallo limpiamos el estado de error
        std::cin.clear();
        return "";
    }

    // Eliminamos '\r' si la entrada viene en formato CRLF 
    while (!input.empty() && (input.back() == '\r' || input.back() == '\n')) {
        input.pop_back();
    }

    return input;
}

ConsoleInput::InputStatus ConsoleInput::readInt (int &out) {
    std::string input = "";
    
    // Leemos la linea 
    input = ConsoleInput::readLine();

    // Eliminamos espacios
    std::string processed_input = string_utils::trim(input);

    // Verificamos si quiere cancelar
    if (isCancel(processed_input)) return ConsoleInput::InputStatus::CANCELLED;

    // Si la linea esta vacia o no se puede transformar a int retorna error
    if (processed_input.empty() || !string_utils::tryParseInt(processed_input, out)) return ConsoleInput::InputStatus::ERROR;
    
    return ConsoleInput::InputStatus::OK;
}

ConsoleInput::InputStatus ConsoleInput::readBool (bool &out) {
    std::string input = "";
    
    // Leemos la linea 
    input = ConsoleInput::readLine();

    // Eliminamos espacios
    std::string processed_input = string_utils::trim(input);

    // Verificamos si quiere cancenlar
    if (isCancel(processed_input)) return ConsoleInput::InputStatus::CANCELLED;

    // Si la linea esta vacia o no se puede transformar a bool retorna error
    if (processed_input.empty() || !Validator::isValidBool(processed_input, out)) return ConsoleInput::InputStatus::ERROR;
    
    return ConsoleInput::InputStatus::OK;
}

ConsoleInput::InputStatus ConsoleInput::readString(std::string &out) {
    std::string input = "";
    
    // Leemos la linea 
    input = ConsoleInput::readLine();

    // Eliminamos espacios
    std::string processed_input = string_utils::trim(input);

    // Si la linea esta vacia
    if (processed_input.empty()) return ConsoleInput::InputStatus::ERROR;

    // Verificamos si quiere cancenlar
    if (isCancel(processed_input)) return ConsoleInput::InputStatus::CANCELLED;

    out = processed_input;
    return ConsoleInput::InputStatus::OK;
}
