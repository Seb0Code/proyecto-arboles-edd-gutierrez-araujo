#pragma once

#include <string>

// Espacio de nombre para funciones que se encargan de validar y parsear a datos pedidos recibiendo un string
namespace Validator {
    // Valida si la cantidad de columnas del archivo csv es igual a la cantidad de columnas solicitadas ('count')
    bool isValidColumnCount(int count);

    // Valida si una cadena de texto cumple con las condiciones de un nombre válido
    bool isValidName(const std::string& text);

    // Validad que el genero de la cadena corresponda con los dos tipos de generos permitidos ('H', 'M')
    bool isValidGender(const std::string& text, char& outGender);

    // Valida que el valor que contiene la cadena de texto sea convertible a un booleano (0 o 1)
    bool isValidBool(const std::string& text, bool& outBool);

    // Valida que la cadena de texto sea convertible a un id y que el id sea valido
    bool isValidId(const std::string& text, int& outId);

    // valida que la cadena de texto sea convertible al valor de un id y que el id sea un id_boss valido
    bool isValidBossId(const std::string& text, int& outBossId);
    
    // Valida que el string sea convertible a el valor de una edad y que este sea valida en un rango de 0 a 120 años
    bool isValidAge(const std::string& text, int& outAge);

}