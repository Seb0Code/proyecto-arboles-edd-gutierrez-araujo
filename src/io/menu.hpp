#pragma once

#include <string>
#include "app/family_manager.hpp"

// Menu de consola
// Se encarga de interactuar con el usuario pidiendole la informacion a family manager
class Menu {
private:
    FamilyManager& manager_;
    std::string csv_path_;    

    // Muestra el menu
    void showMenu() const;

    // Carga datos del csv
    void loadData();

    // Muestra la linea de sucesion
    void showSuccessionLine();

    // Busca un miembro
    void searchMember();

    // Edita un miembro
    void editMember();

    // Reporta una muerte
    void reportDeath();

    // Añade un miembro nueov y lo ingresa al arbol de la familia
    void addMember();

    // Guarda los cambios al csv
    void saveChanges();

    // Confirma si el usuario realmente quiere salir
    bool confirmExit();

public:
    Menu(FamilyManager& manager, const std::string& default_csv_path);
    void run(); // es el bucle principal de la ejecucion y termina cuando el usuario sale
};