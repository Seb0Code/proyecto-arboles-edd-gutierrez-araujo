#pragma once

#include <string>

namespace string_utils {

    // Esta funcion se encarga de eliminar espacios en la cadena de texto, tabulaciones y saltos de linea 
    // Deja preparado el string para que sea procesado correctamente
    std::string trim(const std::string& text);

}