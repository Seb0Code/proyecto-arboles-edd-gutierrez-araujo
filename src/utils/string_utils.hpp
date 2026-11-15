#pragma once

#include <string>

namespace string_utils {

    // Esta funcion se encarga de eliminar espacios en la cadena de texto, tabulaciones y saltos de linea 
    // Deja preparado el string para que sea procesado correctamente
    std::string trim(const std::string& text);

    // Funcion que divide una linea de texto ('line') en campos ('fields') para un delimitador dado 
    // y los almacena en un arreglo de strings de tamaño fijo (maxFields)
    // Devuelve la cantidad de campos encontrados (número de delimitadores + 1) y su hay mas campos que el maximo permitido
    // devuelve maxFields + 1 sin escribir fuera del arreglo
    int splitLine(const std::string& line, char delimiter,std::string fields[], const int maxFields);

}