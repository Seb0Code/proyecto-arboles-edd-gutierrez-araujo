#include "family_manager.hpp"
#include "../io/csv_handler.hpp"
#include "../tree/tree_builder.hpp"
#include "../validators/integrity_rules.hpp"

namespace {
    // Nombre del modulo en el log
    const char* const LOG_MODULE = "gestor";
}

FamilyManager::FamilyManager(Logger& logger)
    : logger_(logger), tree_(new BinaryTree()), data_loaded_(false), unsaved_changes_(false) {}

FamilyManager::~FamilyManager() {
    delete tree_;
}

bool FamilyManager::loadFromCsv(const std::string& path) {
    // Los miembros leidos se almacenan en una lista para preprocesarlos
    LinkedList pending;

    // Leemos el csv
    CsvReadResult read = CsvHandler::readMembers(path, pending, logger_);
    if (read != CsvReadResult::OK) {
        logger_.error(LOG_MODULE, "Carga del CSV abortada: " + toString(read));
        return false;
    }

    // Aplicamos el chequeo de las reglas de integridad para preprocesar los datos
    int offendingId = 0;
    IntegrityError integrity = IntegrityRules::check(pending, offendingId);

    // Si los datos poseen errores o incongruencias se rechaza la carga y se registra en el log el detalle
    if (integrity != IntegrityError::OK) {
        std::string detail = toString(integrity);
        if (offendingId != 0) detail += " (id " + std::to_string(offendingId) + ")";
        logger_.error(LOG_MODULE, "Carga del CSV abortada: " + detail);
        return false;
    }

    // Se construye una nuevo arbol para cargar los datos
    BinaryTree* newTree = new BinaryTree();

    // Si no se pudo insertar a todos los miembros 
    if (!TreeBuilder::buildFromList(pending, *newTree)) {
        
        // Buscamos los miembros que no pudierons er cargados y se reportan como error en el logger
        for (const ListNode* node = pending.getHead(); node != nullptr; node = node->getNext()) {
            int id = node->getData().getId();
            if (newTree->findById(id) == nullptr) {
                logger_.error(LOG_MODULE, "el miembro " + std::to_string(id) +
                              " no se pudo ubicar en el arbol (jefe inexistente, ciclo o jefe con dos sucesores)");
            }
        }
        logger_.error(LOG_MODULE, "Carga del CSV abortada: no se pudo construir el arbol");
        delete newTree;
        return false;
    }

    
    int csvBossFlags = 0;
    int csvBossId = 0;
    for (const ListNode* node = pending.getHead(); node != nullptr; node = node->getNext()) {
        if (node->getData().isBoss()) {
            if (csvBossFlags == 0) csvBossId = node->getData().getId();
            ++csvBossFlags;
        }
    }
    
    const Node* treeBoss = newTree->getCurrentBoss();
    int treeBossId = (treeBoss != nullptr) ? treeBoss->member.getId() : 0;

    // se remplaza y se activa la variable de carga de datos
    delete tree_;
    tree_ = newTree;
    data_loaded_ = true;

    unsaved_changes_ = (csvBossFlags != (treeBossId != 0 ? 1 : 0)) ||
                       (treeBossId != 0 && csvBossId != treeBossId);

    if (unsaved_changes_) {
        logger_.warning(LOG_MODULE, "La carga ajusto al jefe: el CSV tenia " + std::to_string(csvBossFlags) +
                        " jefe(s) marcado(s) y el jefe actual es el id " + std::to_string(treeBossId) +
                        ". Hay cambios sin guardar");
    }
    logger_.info(LOG_MODULE, "Carga del CSV completada: " + std::to_string(pending.getSize()) + " miembro(s)");
    return true;
}

bool FamilyManager::isDataLoaded() const {
    return data_loaded_;
}

bool FamilyManager::hasUnsavedChanges() const {
    return unsaved_changes_;
}

int FamilyManager::getMemberCount() const {
    if (!data_loaded_) return 0;
    LinkedList all;
    tree_->collectPreorder(all, false);
    return all.getSize();
}

int FamilyManager::getCurrentBossId() const {
    if (!data_loaded_) return 0;
    const Node* boss = tree_->getCurrentBoss();
    return (boss != nullptr) ? boss->member.getId() : 0;
}

bool FamilyManager::saveToCsv(const std::string& path) {
    // si no hay datos cargados se cancela la operacion
    if (!data_loaded_) {
        logger_.error(LOG_MODULE, "No se puede guardar: no hay datos cargados");
        return false;
    }

    // se obtienen todos los miembros (vivos y fallecidos) en preorden
    LinkedList all;
    tree_->collectPreorder(all, false);

    // si no se pueden escribir se informa del error en el logger y se retorna false
    if (!CsvHandler::writeMembers(path, all, logger_)) {
        logger_.error(LOG_MODULE, "No se guardo el CSV; los cambios siguen en memoria");
        return false;   
    }

    // Se resetea la variable y se informa en el logger
    unsaved_changes_ = false;
    logger_.info(LOG_MODULE, "CSV guardado: " + std::to_string(all.getSize()) + " miembro(s)");
    return true;
}

bool FamilyManager::getSuccessionLine(LinkedList& out) const {
    // si no hay nada cargado
    if (!data_loaded_) return false;
    out.clear();
    tree_->collectPreorder(out, true);   // solo vivos, en preorden
    return true;
}

bool FamilyManager::findMember(int id, Member& out) const {
    // si no hay datos
    if (!data_loaded_) return false;
    
    // buscamos
    const Node* node = tree_->findById(id);

    // si no se encontro devolvemos dalse  sino obtenemos la data del meimbro
    if (node == nullptr) return false;

    out = node->member;   // copia: el menu nunca toca un Node
    return true;
}

bool FamilyManager::editMember(int id, const Member& newData, BossChange& change) {
    change = BossChange();

    // si no hay data
    if (!data_loaded_) return false;

    // guardamos el id del viejo jefe
    change.oldBossId = getCurrentBossId();

    // actualizamos el nuevo miembro 

    // si no se pudo decimos que el jefe se mantiene
    if (!tree_->updateMember(id, newData)) {
        change.newBossId = change.oldBossId;
        return false;   // el id no existe
    }

    // Preguntamos cual es el nuevo jefe y lo asignamos como nuevo jefe en change y se activa la variable 
    change.newBossId = getCurrentBossId();
    unsaved_changes_ = true;

    // si la familia quedo sin jefe
    if (change.newBossId == 0) {  
        logger_.warning(LOG_MODULE, "No hay sucesor disponible: la familia se quedo sin jefe");
    } 
    // si el jefe cambio se informa tambien
    else if (change.changed()) {
        logger_.info(LOG_MODULE, "Nuevo jefe: id " + std::to_string(change.newBossId));
    }
    return true;
}

bool FamilyManager::reportDeath(int id, BossChange& change) {
    change = BossChange();
    Member copy;
    if (!findMember(id, copy)) return false;

    // Si el miembro ya esta muerto
    if (copy.isDead()) {
        logger_.warning(LOG_MODULE, "El miembro " + std::to_string(id) + " ya estaba fallecido");
        change.oldBossId = change.newBossId = getCurrentBossId();
        return false;
    }
    copy.setIsDead(true); // Lo matamos en el codigo
    return editMember(id, copy, change); // se edita el miembro
}

AddResult FamilyManager::addMember(const Member& member, BossChange& change) {
    change = BossChange();
    
    // si no hay data
    if (!data_loaded_) return AddResult::NO_DATA;

    // guardamos el jefe actual
    change.oldBossId = getCurrentBossId();

    // insertamos el nuevo miembro
    switch (tree_->insertMember(member)) {
        case InsertResult::OK:               break;
        case InsertResult::DUPLICATE_ID:     return AddResult::DUPLICATE_ID;
        case InsertResult::PARENT_NOT_FOUND: return AddResult::PARENT_NOT_FOUND;
        case InsertResult::PARENT_FULL:      return AddResult::PARENT_FULL;
        default:                             return AddResult::FAILED;
    }

    // si se logro insertar se actualiza la succesion por si no habia jefe y el recien llegado es elegible
    tree_->updateSuccession();   
    change.newBossId = getCurrentBossId();
    unsaved_changes_ = true;

    // si aun no hay jefe o no hay sucesor
    if (change.newBossId == 0) {
        logger_.warning(LOG_MODULE, "No hay sucesor disponible: la familia se quedo sin jefe");
    }
    return AddResult::OK;
}

std::string toString(AddResult result) {
    switch (result) {
        case AddResult::OK:               return "OK";
        case AddResult::NO_DATA:          return "no hay datos cargados";
        case AddResult::DUPLICATE_ID:     return "el id ya existe";
        case AddResult::PARENT_NOT_FOUND: return "el jefe directo no existe";
        case AddResult::PARENT_FULL:      return "el jefe directo ya tiene dos sucesores";
        case AddResult::FAILED:           return "no se pudo agregar";
    }
    return "desconocido";
}