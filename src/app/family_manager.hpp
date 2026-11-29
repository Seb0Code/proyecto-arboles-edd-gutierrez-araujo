#pragma once

#include <string>
#include "structures/linked_list.hpp"
#include "tree/binary_tree.hpp"
#include "utils/loggers.hpp"

// Resultado de intentar agregar un miembro
enum class AddResult { OK, NO_DATA, DUPLICATE_ID, PARENT_NOT_FOUND, PARENT_FULL, FAILED };
std::string toString(AddResult result);

// Cambio de jefe producida por una operacion (editar, reportar muerte o agregar un miembro)
// Un id de 0 significa q no hay jefe
struct BossChange {
    int oldBossId = 0;
    int newBossId = 0;
    bool changed() const { return oldBossId != newBossId; }
};

// Se encarga de manejar y gestionar los casos de uso del programa
// tambien posee el arbol, coordina la carga, la edicion y el guardado
class FamilyManager {
private:
    Logger& logger_; // Para actualizar el log
    BinaryTree* tree_; // Es el dueño del arbol ya que se encarga de manejarlo
    bool data_loaded_; // Se coloca en true si la carga fue exitosa
    bool unsaved_changes_; // Es true si hay cambios en memoria que no estan en el CSV

public:
    explicit FamilyManager(Logger& logger);
    ~FamilyManager();

    // Evitan copiar el gestor 
    FamilyManager(const FamilyManager&) = delete;
    FamilyManager& operator=(const FamilyManager&) = delete;

    // Carga todo, sino se puede no carga nada y no toca el arbol que esta ya cargado
    bool loadFromCsv(const std::string& path);

    // Reescribe el CSV con todos los miembros (vivos y fallecidos) en preorden
    bool saveToCsv(const std::string& path);

    // Estado
    bool isDataLoaded() const; // true si ya se cargaron los datos del csv
    bool hasUnsavedChanges() const; // devuelve true si hay cambios sin guardar (se activo la bandera)
    int getCurrentBossId() const; // devuelve 0 si no hay jefe o no hay datos
    int getMemberCount() const;   // Obtiene cantidad de miembros

    // Consultas 
    bool getSuccessionLine(LinkedList& out) const;   // solo vivos y en preorden
    bool findMember(int id, Member& out) const;

    // Modificaciones
    // 'change' dice si el jefe cambio (o si no quedo ninguno: newBossId = 0)
    // Edita todo menos el id, id_boss, is_boss ni was_boss
    bool editMember(int id, const Member& newData, BossChange& change);

    // Reporta una muerte
    bool reportDeath(int id, BossChange& change);

    // Añadir un nueov miembro al arbol de la familia
    AddResult addMember(const Member& member, BossChange& change);
};