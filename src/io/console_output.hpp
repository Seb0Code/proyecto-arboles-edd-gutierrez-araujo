#pragma once

#include <string>

#include "../models/member.hpp"
#include "../structures/linked_list.hpp"

namespace ConsoleOutput {
    // Configura la consola para evitar errores con caracteres especiales
    void configureConsole();

    // Limpia la pantalla
    void clearScreen();
    
    // Pausa el programa hasta ingresar enter
    void pause();

    // Duerme el programa por x milisegundos
    void sleepMs(int milliseconds);

    // Dibuja un encabezado con caja
    void printBanner(const std::string& title);

    // Dibuja un menú genérico (si blocked[i] es true, añade la etiqueta "[BLOQUEADO]")
    void printMenu(const std::string& title, const std::string options[], const bool blocked[], int count);

    // Mensajes visuales de decisión (por ejemplo: "[E] Confirmar  [C] Cancelar")
    void printDecisionPrompt(const std::string& question, const std::string& choices);
    
    // Imprmime una linea con el mensaje mas salto de linea '\n'
    void printLine(const std::string& message);

    // Imprime el texto sin salto de linea
    void printPrompt(const std::string& text = "> ");

    // Imprime los detalles de un miembro de forma
    void printMemberDetails(const Member& m);

    // Imrpime la lista de sucesion ya ordenada 
    void printSuccessionList(const LinkedList& members);
}