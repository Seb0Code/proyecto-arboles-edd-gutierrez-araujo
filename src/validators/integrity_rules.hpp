#pragma once
#include <string>
#include "structures/linked_list.hpp"

enum class IntegrityError { OK, DUPLICATE_ID, SELF_BOSS, NO_ROOT, MULTIPLE_ROOTS };
std::string toString(IntegrityError error);

namespace IntegrityRules {
    // OffendingId representa el id del nodo que genera el error
    // offendingId solo sirve para DUPLICATE_ID, SELF_BOSS y MULTIPLE_ROOTS (en NO_ROOT vale 0)

    // Esta funcion sera utilizada al momento de evaluar si la lista es valida y los datos no contienen incoherencias
    // con el fin de no construir un arbol con errores
    IntegrityError check(const LinkedList& members, int& offendingId);
}

