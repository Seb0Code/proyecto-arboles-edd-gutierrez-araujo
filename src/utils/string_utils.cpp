#include "string_utils.hpp"
#include <cctype>
#include <climits> 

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

bool string_utils::tryParseInt(const std::string& text, int& out) {
    // Validar texto vacío
    if (text.empty()) return false;

    // Declarar una variable d eposicion y una variable para almacenar el signo
    size_t i = 0;
    int signo = 1;

    // Si el texto posee un signo al inicio (+ o -)
    if (text[0] == '-') {
        signo = -1; // Colocamos el signo negativo
        i = 1; // Adelantamos la posicion en 1
    } else if (text[0] == '+') {
        i = 1; // Adelantamos la posicion en 1
    }

    // Si solo había un signo en la cadena
    if (i == text.length()) return false; // Retornar false indicando error en el parsing

    // Declarar una variable de tamaño long long ya que es capaz de almacenar valores mas grandes que el tipo int
    long long acumulador = 0; 

    // Recorrer los caracteres sobrantes uno por uno
    for (; i < text.length(); ++i) { // No se declara variable para el for ya que se usa la variable de posicion declarada antes
        
        unsigned char c = static_cast<unsigned char>(text[i]); // Convertir a unsigner char

        // Si hay un caracter que no es un diigto retornar error (false)
        if (!std::isdigit(c)) return false;

        // Convertir el carácter a número de forma segura y acumular
        int digito = c - '0';
        acumulador = acumulador * 10 + digito;

        // Si el numero superó el límite de un int retornar false
        if (signo == 1 && acumulador > INT_MAX) return false;
        if (signo == -1 && (-acumulador) < INT_MIN) return false;
    }

    // Guardar el reultado final y devolver true
    out = static_cast<int>(acumulador * signo);
    return true;
}

char string_utils::toUpper(char c) {
    return static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
}

char string_utils::toLower(char c) {
    return static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
}

std::string string_utils::toUpper(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) {
        return static_cast<char>(std::toupper(c));
    });
    return text;
}

std::string string_utils::toLower(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return text;
}

std::string string_utils::normalizeSpaces(const std::string &text) {
    std::string processed_input = trim(text); // Eliminar espacios a los extremos
    std::string result; // Texto para almacenar los resultados
    bool spaceFound = false;

    // Recorremos la entrada procesada
    for (unsigned char c : processed_input) {
        // Si es un espacio y no se ha encontrado ningun espacio
        if (std::isspace(c)) {
            if (!spaceFound) {
                result += ' '; // Añadimos un espacio al texto final
                spaceFound = true; // Activamos la bandera para no contar espacios repetidos
            }
        } 
        // Si no, añadir el caracter al texto final
        else {
            result += static_cast<char>(c); 
            spaceFound = false; // Desactiva la bandera para que se active al encontrar el primer espacio nuevamente
        }
    }
    return result;
}