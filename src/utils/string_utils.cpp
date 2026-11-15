#include "string_utils.hpp"
#include <cctype>

std::string string_utils::trim(const std::string& text) {
    // Crear una variable de texto auxiliar
    std::string aux = "";

    // Si esta vacio devolvemos texto vacío
    if (text.empty()) return aux;
    
    // Declarar dos variables de posicion para hallar el inicio y el final de la cadena
    size_t start = 0;
    size_t end = text.length() -1;

    // Hallar el incio de la cadena
    while (start <= end && std::isspace(static_cast<unsigned char>(text[start]))) ++start;

    // Si la cadena contenía unicamente espacios
    if (start > end) return aux;

    // Hallar el final de la cadena
    while (end >= start && std::isspace(static_cast<unsigned char>(text[end]))) --end;

    // Devolver la subcadena
    aux = text.substr(start, end - start +1);
    return aux;
}