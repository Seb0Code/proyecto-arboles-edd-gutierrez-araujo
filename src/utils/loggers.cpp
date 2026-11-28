#include "utils/loggers.hpp"
#include <ctime>
#include <iostream>


// Crea un logger que intenta abrir el archivo y si no lo logra avisa por std::cerr 
Logger::Logger(const std::string& file_path, bool append, bool mirror_to_console) : file_path_(file_path),
      mirror_to_console_(mirror_to_console), error_count_(0), warning_count_(0) {

    // Escoger el modo en el que se abrira el logger
    std::ios_base::openmode mode = std::ios::out | (append ? std::ios::app : std::ios::trunc);
    file_.open(file_path_, mode);

    // si ocurrio un error al abrir el log
    if (!file_.is_open()) {
        std::cerr << "[CRITICAL] [LOGGER] No se pudo abrir el archivo de log: " << file_path_ << "\n";
    }
}

Logger::~Logger() {
    // Cierra el archivo
    if (file_.is_open()) {
        file_.flush(); // Vacia el buffer antes de cerrar el archivo
        file_.close();
    }
}

// Verificar si el logger esta abierto
bool Logger::isOpen() const {
    return file_.is_open();
}

// Obtiene la fecha y hora actual y la transforma a texto, por ejemplo: "2026-11-15 10:02:11"
std::string Logger::getCurrentTimestamp() const {
    std::time_t now = std::time(nullptr);
    std::tm* local_time = std::localtime(&now);
    char buffer[20];

    if (local_time != nullptr &&std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", local_time) > 0) {
        return std::string(buffer); // transformar a string y retornar la fecha a texto
    }
    return "0000-00-00 00:00:00"; // si local time devuelve nullptr por alguna razon
}

// Dependiendo del tipo de nivel/tipo de loggeo, devuelve su equivalente en texto
std::string Logger::levelToString(LogLevel level) const {
    switch (level) {
        case LogLevel::Info:    return "INFO";
        case LogLevel::Warning: return "WARNING";
        case LogLevel::Error:   return "ERROR";
    }
    return "UNKNOWN";  // Si por alguna razon llega un valor fuera de enum
}

// Funcion que se encarga de escribir los logs en el archivo
void Logger::log(LogLevel level, const std::string& module, const std::string& message) {
    // Se contabilizan los errores al principio para evitar que en caso de que el archivo de logger no abra  y no se puedan
    // registrar los errores, ya el sistema de loggers sabe que se procesaron errores gracias a la informacion de los contadores
    if (level == LogLevel::Error) ++error_count_;
    else if (level == LogLevel::Warning) ++warning_count_;

    // Armar el log
    std::string formatted = "[" + getCurrentTimestamp() + "] [" + levelToString(level) + "] [" + module + "] " + message;

    if (file_.is_open()) {
        file_ << formatted << "\n"; // Escribibimos el log en el archivo
        file_.flush(); // fuerza la escritura inmediata en el archivo 
    }

    // Si el logger fue creado para imprimir el mensaje en consola durante la ejecucion 
    // se imprime el mensaje usando el flujo de errores cerr     
    if (mirror_to_console_ || !file_.is_open()) {
        std::cerr << formatted << "\n";
    }
}

// Realizar log directo de tipo info
void Logger::info(const std::string& module, const std::string& message) {
    log(LogLevel::Info, module, message);
}

// Realizar log directo de tipo warning
void Logger::warning(const std::string& module, const std::string& message) {
    log(LogLevel::Warning, module, message);
}

// Realizar log directo de tipo error
void Logger::error(const std::string& module, const std::string& message) {
    log(LogLevel::Error, module, message);
}

// obtener cantidad de errores
int Logger::getErrorCount() const {
    return error_count_;
}

// obtener cantidad de advertencias
int Logger::getWarningCount() const {
    return warning_count_;
}

// devuelve true si se han producido errores caso contrario false
bool Logger::hasErrors() const {
    return error_count_ > 0;
}

// Resetea contador de errores y advertencias
void Logger::resetCounters() {
    error_count_ = 0;
    warning_count_ = 0;
}