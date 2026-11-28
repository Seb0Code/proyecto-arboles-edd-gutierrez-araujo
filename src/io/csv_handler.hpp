#pragma once

#include <string>
#include "structures/linked_list.hpp"
#include "utils/loggers.hpp"

enum class CsvReadResult { OK, FILE_NOT_OPEN, INVALID_HEADER, INVALID_CONTENT };
std::string toString(CsvReadResult result);

namespace CsvHandler {

    // Lee el csv linea a linea, valida cada campo y guarda los miembros en la lista 'members'.
    // Si hay algun error, vacia 'members' y devuelve INVALID_CONTENT.
    CsvReadResult readMembers(const std::string& path, LinkedList& members, Logger& logger);

    // Reescribe el csv con los miembros de la lista pasada como parametro
    bool writeMembers(const std::string& path, const LinkedList& members, Logger& logger);
}