#pragma once

#include <string>
#include <cctype>
#include <algorithm>

namespace string_utils {

    // Esta funcion se encarga de eliminar espacios en la cadena de texto, tabulaciones y saltos de linea 
    // Deja preparado el string para que sea procesado correctamente
    std::string trim(const std::string& text);

    // Funcion que divide una linea de texto ('line') en campos ('fields') para un delimitador dado 
    // y los almacena en un arreglo de strings de tamaño fijo (maxFields)
    // Devuelve la cantidad de campos encontrados (número de delimitadores + 1) y su hay mas campos que el maximo permitido
    // devuelve maxFields + 1 sin escribir fuera del arreglo
    int splitLine(const std::string& line, char delimiter,std::string fields[], const int maxFields);

    // Funcion que convierte un string ('text') a un tipo de dato entero ('out'). 
    // Devuelve false si el parsing no fue exitoso (no fue posible convertir todo el texto a entero)
    // Acepta negativos (el rango lo revisa el validador).
    bool tryParseInt(const std::string& text, int& out);

    // Convertir caracter a mayusculas
    char toUpper(char c);

    // Convertir caracter a minusculas
    char toLower(char c);

    // Convertir cadena a mayusculas
    std::string toUpper(std::string text);

    // Convertir cadena a minusculas
    std::string toLower(std::string text);

    // Elimina espacios repetidos entre palabras y recorta los espacios externos
    std::string normalizeSpaces(const std::string &input);
}