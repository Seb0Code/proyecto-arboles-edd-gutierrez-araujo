#include "validator.hpp"
#include "../utils/string_utils.hpp"
#include "../utils/constants.hpp"
#include <cctype>

bool Validator::isValidColumnCount(int count) {
    return count == Constants::EXPECTED_COLUMNS;
}

bool Validator::isValidName(const std::string& text) {

    // Aplicar funcion trim al texto original y almacenar en una variable auxiliar
    std::string aux_temp = string_utils::trim(text);

    // Validar la longitud mínima y máxima
    if (aux_temp.length() < Constants::MIN_NAME_LENGTH || aux_temp.length() > Constants::MAX_NAME_LENGTH) {
        return false;
    }

    // Declarar una bandera para verificar que existe al menos una letra
    bool tieneLetra = false;

    // Recorrer la variable auxiliar de texto
    for (unsigned char c : aux_temp) {
        // Si es un digito o un signo de puntuación retornamos false
        if (std::isdigit(c) || std::ispunct(c)) {
            // Si es una ' o un '-' no retornamos false
            if (c != '\'' && c != '-') {
                return false;
            }

        // Si es una letra activamos la bandera (conseguimos al menos una letra)
        } else if (!std::isspace(c)) { // Isspace evita contar tabulaciones o otros tipo des espacio dentro del nombre
            tieneLetra = true;
        }
    }
    return tieneLetra;
}


bool Validator::isValidGender(const std::string& text, char& outGender) {

    // Aplicar funcion trim y guardar en variable auxiliar
    std::string aux_text = string_utils::trim(text);

    // Si la longitud no es uno retornar false
    if (aux_text.length() != 1) return false;

    // Convertir a char y evaluar si el genero es valido
    char c = static_cast<char>(std::toupper(static_cast<unsigned char>(aux_text[0])));
    if (c != Constants::GENDER_MALE && c != Constants::GENDER_FEMALE) return false; 

    outGender = c;
    return true;
}

bool Validator::isValidBool(const std::string& text, bool& outBool) {
    // Aplicar funcion trim
    std::string aux = string_utils::trim(text);

    if (aux == "0") { outBool = false; return true; }
    if (aux == "1") { outBool = true;  return true; }

    return false;
}

bool Validator::isValidId(const std::string& text, int& outId) {
    // Aplicar funcion trim y guardar en una variable auxiliar
    std::string aux_text = string_utils::trim(text);
    
    // Declarar variable entero temporal
    int temp;

    // Convertir a entero
    if (!string_utils::tryParseInt(aux_text, temp)) return false;

    // Validar si el id es valido
    if (temp < Constants::MIN_VALID_ID) return false;

    outId = temp;
    return true;
}

bool Validator::isValidBossId(const std::string& text, int& outBossId) {
    // Aplicar funcion trim y guardar en una variable auxiliar
    std::string aux_text = string_utils::trim(text);
    
    // Declarar variable entero temporal
    int temp;

    // Convertir a entero
    if (!string_utils::tryParseInt(aux_text, temp)) return false;

    // Validar si el id_boss es valido
    if (temp != Constants::ROOT_BOSS_ID && temp < Constants::MIN_VALID_ID) return false;

    outBossId = temp;
    return true;
}

bool Validator::isValidAge(const std::string& text, int& outAge) {
    // Aplicar funcion trim y guardar en una variable auxiliar
    std::string aux_text = string_utils::trim(text);
    
    // Declarar variable entero temporal
    int temp;

    // Convertir a entero
    if (!string_utils::tryParseInt(aux_text, temp)) return false;

    // Validar la edad
    if (temp < Constants::MIN_AGE || temp > Constants::MAX_AGE) return false;

    outAge = temp;
    return true;
}
