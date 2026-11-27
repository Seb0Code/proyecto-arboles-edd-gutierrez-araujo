#include "integrity_rules.hpp"
#include "validators/integrity_rules.hpp"
#include "models/member.hpp"
#include "utils/constants.hpp"

std::string toString(IntegrityError error) {
    switch (error) {
        case IntegrityError::OK:             return "OK";
        case IntegrityError::DUPLICATE_ID:   return "ID duplicado";
        case IntegrityError::SELF_BOSS:      return "Miembro que es su propio jefe";
        case IntegrityError::NO_ROOT:        return "No hay raiz (id_boss = 0)";
        case IntegrityError::MULTIPLE_ROOTS: return "Hay mas de una raiz";
    }
    return "Error desconocido";
}


IntegrityError IntegrityRules::check(const LinkedList& members, int& offendingId) {
    // Inicializar el offending Id y el contador de raices en 0
    offendingId = 0;
    int rootCount = 0;

    // Recorrer la lista desde el primer elemento hasta que no existan mas elementos
    for (const ListNode* a = members.getHead(); a != nullptr; a = a->getNext()) {
        // Crear una referencia al dato almacenado en el puntero acctual para facilitar las comparaciones
        const Member& m = a->getData();

        // Si el id del nodo que se esta procesando coincide con el id de su 'padre' 
        // significa que es su propio jefe/padre y se reportar el error
        if (m.getId() == m.getIdBoss()) {
            offendingId = m.getId();
            return IntegrityError::SELF_BOSS;
        }

        // Comparar el id del nodo actual con el id de los nodos posteriores en busca de ids}'s duplicados 
        for (const ListNode* b = a->getNext(); b != nullptr; b = b->getNext()) {
            if (b->getData().getId() == m.getId()) {
                offendingId = m.getId(); // Es el dato que genera el error // El nodo que tiene el id duplicado
                return IntegrityError::DUPLICATE_ID;
            }
        }

        // Si encontramos un nodo que es el jefe/raiz del arbol, aumentamos el contador rootCount
        if (m.getIdBoss() == Constants::ROOT_BOSS_ID) {
            ++rootCount;
            // Si el contador es mayor a 1, se reporta el error 
            if (rootCount > 1) {
                offendingId = m.getId(); // Representa el id que genera el error // Segundo nodo raiz
                return IntegrityError::MULTIPLE_ROOTS;
            }
        }
    }

    // Si no se encontro el nodo raiz se reporta el error
    if (rootCount == 0) {
        return IntegrityError::NO_ROOT;
    }
    return IntegrityError::OK;
}