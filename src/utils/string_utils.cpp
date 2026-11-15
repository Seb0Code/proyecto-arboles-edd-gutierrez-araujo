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

int string_utils::splitLine(const std::string& line, char delimiter,std::string fields[], const int maxFields) {
    // Declarar variable de inicio y final para extraer el texto
    size_t start = 0;
    size_t end = line.find(delimiter, start);

    // Declarar variables de conteo
    int fields_counter = 0;

    // Declarar campo auxiliar
    std::string aux_field = "";

    // Recorrer hasta no encontrar delimitadores
    while (end != std::string::npos) {
        // Si el numero de campos almacenados es igual al maximo permitido y aun el bucle no finaliza devoler maxFields + 1
        if (fields_counter >= maxFields) return maxFields +1;

        // Extraer la cadena y alamcenar en la variable auxiliar
        aux_field = line.substr(start, end - start);

        // Aplicar la fucion trim a la cadena extraida
        aux_field = trim(aux_field);

        // Almacenar el campo extraido en el arreglo
        fields[fields_counter] = aux_field;

        // Aumentar contador de campos almacenados
        ++fields_counter;

        // Actualizar los valores de start y end
        start = end + 1;
        end = line.find(delimiter, start);        
    }

    // Validar que quedó un campo libre para el ultimo elemento
    if (fields_counter >= maxFields) return maxFields +1;

    // Extraer el ultimo campo y se almacena en el array    
    aux_field = line.substr(start);
    aux_field = trim(aux_field); // Aplicar funcion trim para eliminar espacios
    fields[fields_counter] = aux_field;

    ++fields_counter; // Aumentamos el contador de campos

    // Retornar la cantidad de campos extraidos de line
    return fields_counter;
}