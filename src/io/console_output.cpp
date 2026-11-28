#include "console_output.hpp"

#include <chrono>
#include <thread>
#include <iostream>
#include <cstdlib>
#include <locale>
#include <iomanip>

#include "../io/console_input.hpp"

#ifdef _WIN32
#include <windows.h> // SetConsoleOutputCP, SetConsoleCP, CP_UTF8
#endif

// Tamaño de los menus en caja
constexpr int BOX_WIDTH = 60;

void ConsoleOutput::configureConsole() {
    // Intentamos configurar el locale de forma segura
    try {
        std::locale::global(std::locale(""));
        std::cout.imbue(std::locale());
    } catch (const std::exception &e) {
        // Si Windows/MinGW da error con el locale vacío, forzamos el locale por defecto "C"
        std::locale::global(std::locale("C"));
        std::cout.imbue(std::locale());
    }

    // Código específico para Windows para arreglar los acentos y caracteres especiales en la terminal
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    #endif
}

void ConsoleOutput::clearScreen() {
    // Comando de borrado con codigo ANSI
    std::cout << "\x1B[2J\x1B[H" << std::flush;

    // Si la terminal no procesó el código ANSI ejecutamos el comando nativo.
    #ifdef _WIN32
        // Si estamos en Windows
        std::system("cls");
    #else
        /**/ // Si estamos en Linux o macOS
        /**/ std::system("clear");
    #endif
}

void ConsoleOutput::pause() {
    // Mostramos el mensaje y espera a que el usuario presione la tecla Enter
    std::cout << "\n Presione Enter para continuar...";
    ConsoleInput::readLine();
}

void ConsoleOutput::sleepMs(int milliseconds) {
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

namespace {
    // Imprime el texto centrado
    void printCenteredBoxLine(const std::string& text) {
        int len = static_cast<int>(text.size());

        // si la longitud del texto supera lo establecido se recorta y se imprimes
        if (len >= BOX_WIDTH) {
            std::cout << "||" << text.substr(0, BOX_WIDTH) << "||\n";
            return;
        }

        // Calculamos los espacios vacios de cada lado
        int padLeft = (BOX_WIDTH - len) / 2;
        int padRight = BOX_WIDTH - len - padLeft;

        // Imprimme el mensaje centrado
        std::cout << "||" << std::string(padLeft, ' ') << text << std::string(padRight, ' ') << "||\n";
    }
}

void ConsoleOutput::printBanner(const std::string& title) {
    const std::string border = "||" + std::string(BOX_WIDTH, '=') + "||";
    std::cout << border << "\n";
    printCenteredBoxLine(title);
    std::cout << border << "\n";
}

void ConsoleOutput::printMenu(const std::string& title, const std::string options[], const bool blocked[], int count) {
    const std::string border = "||" + std::string(BOX_WIDTH, '=') + "||";

    // Imprimimos el banner para el título
    printBanner(title);

    for (int i = 0; i < count; ++i) {

        // Creamos la linea a imprimir
        int number = (i == count - 1) ? 0 : (i + 1);
        std::string line = "  " + std::to_string(number) + ". " + options[i];   

        // Si tiene la etiqueta bloqueado
        if (blocked != nullptr && blocked[i]) {
            line += " [BLOQUEADO]";
        }

        int len = static_cast<int>(line.size());

        // Si supera la longitud maxima se recorta
        if (len >= BOX_WIDTH) {
            std::cout << "||" << line.substr(0, BOX_WIDTH) << "||\n";
        } 
        // sino se imprime normal hacia la izquierda
        else {
            int padRight = BOX_WIDTH - len;
            std::cout << "||" << line << std::string(padRight, ' ') << "||\n";
        }
    }

    std::cout << border << "\n";
}

void ConsoleOutput::printDecisionPrompt(const std::string& question, const std::string& choices) {
    std::cout << question << "   " << choices << "\n";
}

void ConsoleOutput::printLine(const std::string& message) { std::cout << message << "\n"; }

void ConsoleOutput::printPrompt(const std::string& text) { std::cout << text; }

void ConsoleOutput::printMemberDetails(const Member& m) {
    const std::string border = "==========================================";

    std::cout << border << "\n";
    std::cout << "  FICHA DEL MIEMBRO (ID: " << m.getId() << ")\n";
    std::cout << border << "\n";
    std::cout << "  Nombre completo : " << m.getName() << " " << m.getLastName() << "\n";
    std::cout << "  Genero          : " << (m.getGender() == 'H' ? "Hombre (H)" : "Mujer (M)") << "\n";
    std::cout << "  Edad            : " << m.getAge() << " anios\n";
    std::cout << "  ID Jefe directo : " << (m.getIdBoss() == 0 ? "Ninguno (Raiz)" : std::to_string(m.getIdBoss())) << "\n";
    std::cout << "  Estado vital    : " << (m.isDead() ? "Fallecido" : "Vivo") << "\n";
    std::cout << "  Libertad        : " << (m.inJail() ? "En prision" : "Libre") << "\n";
    std::cout << "  Cargo actual    : " << (m.isBoss() ? "Jefe actual" : "Miembro") << "\n";
    std::cout << "  Historial       : " << (m.wasBoss() ? "Fue jefe anteriormente" : "Nunca fue jefe") << "\n";
    std::cout << border << "\n";
}

void ConsoleOutput::printSuccessionList(const LinkedList& members) {
    if (members.isEmpty()) {
        std::cout << "No hay miembros vivos en la linea de sucesion.\n";
        return;
    }

    const std::string line = "--------------------------------------------------------------------------";
    std::cout << line << "\n";
    std::cout << std::left
              << std::setw(5)  << "POS"
              << std::setw(6)  << "ID"
              << std::setw(28) << "NOMBRE COMPLETO"
              << std::setw(7)  << "EDAD"
              << std::setw(12) << "LIBERTAD"
              << std::setw(14) << "CARGO" << "\n";
    std::cout << line << "\n";

    int position = 1;
    for (const ListNode* n = members.getHead(); n != nullptr; n = n->getNext()) {
        const Member& m = n->getData();
        std::string fullName = m.getName() + " " + m.getLastName();

        std::cout << std::left
                  << std::setw(5)  << position++
                  << std::setw(6)  << m.getId()
                  << std::setw(28) << fullName
                  << std::setw(7)  << m.getAge()
                  << std::setw(12) << (m.inJail() ? "Preso" : "Libre")
                  << std::setw(14) << (m.isBoss() ? "[JEFE ACTUAL]" : "Sucesor") << "\n";
    }
    std::cout << line << "\n";
}