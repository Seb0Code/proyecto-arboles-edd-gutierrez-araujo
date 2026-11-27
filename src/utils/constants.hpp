#pragma once

#include <string>

namespace Constants {
    // Estructura del CSV
    inline constexpr char CSV_DELIMITER = ',';
    inline constexpr int EXPECTED_COLUMNS = 10;

    // Reglas del arbol y la raiz
    inline constexpr int ROOT_BOSS_ID = 0;    
    inline constexpr int MIN_VALID_ID = 1;    
    inline constexpr int MAX_CHILDREN = 2;    

    // Reglas de validación de miembros
    inline constexpr int MIN_AGE = 0;
    inline constexpr int MAX_AGE = 120;
    inline constexpr int RETIREMENT_AGE = 70; 

    inline constexpr size_t MIN_NAME_LENGTH = 2;
    inline constexpr size_t MAX_NAME_LENGTH = 50;

    inline constexpr char GENDER_MALE = 'H';
    inline constexpr char GENDER_FEMALE = 'M';

    // Rutas de archivos relativas
    inline const std::string CSV_PATH = "bin/familia.csv";
    inline const std::string ERROR_LOG_PATH = "bin/errores.log";
}
