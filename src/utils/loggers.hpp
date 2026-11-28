#pragma once

#include <fstream>
#include <string>
#include "constants.hpp"

// Niveles de gravedad
enum class LogLevel {
    Info, // Informativo
    Warning, // Advertencia, el programa sigue ejecutandose pero es algo a lo que estar atento
    Error // Error o error critico que generaria que el programa se caiga o deje de ejecutar
};

// Esta clase se encarga de escirbir una linea en un archivo de texto por cada evento que suceda en el programa
// con el formato [YYYY-MM-DD HH:MM:SS] [NIVEL] [MODULO] mensaje
// tambien lleva la cuenta de cuantos warnings y errores se han reportado en total (a menos que el contador haya sido reseteado)

// Es un archivo de logs general y puede usarse para cualquier tipo de log 
class Logger {
private:
    std::ofstream file_;          
    std::string file_path_;       
    bool mirror_to_console_; // Ademas de escribir en el .log tambien envia el mensaje del log en la consola
    int error_count_;
    int warning_count_;

    // Devuelve la fecha actual en el formato mencionado
    std::string getCurrentTimestamp() const;

    // Convierte un tipo level en su etiqueta de texto, por ejemplo: info -> "INFO"
    std::string levelToString(LogLevel level) const;

public:
    explicit Logger(const std::string& file_path = Constants::ERROR_LOG_PATH,
                    bool append = true,
                    bool mirror_to_console = true);
    ~Logger();

    // Evitan asignaciones y paso por copia en funciones
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    // Verificar si el archivo esta abierto
    bool isOpen() const; 

    // Funcion que se encarga de crear un log
    void log(LogLevel level, const std::string& module, const std::string& message);

    // Funcion atajo para un log de tipo info
    void info(const std::string& module, const std::string& message);

    // Funcion atajo para un log de tipo warning
    void warning(const std::string& module, const std::string& message);

    // Funcion atajo para un log de tipo error
    void error(const std::string& module, const std::string& message);

    int getErrorCount() const; // Retorna cantidad de errores encontrados en esta ejecucion si no se han reseteado
    int getWarningCount() const; // Retorna cantidad de advertencias encontradas en esta ejecucion si no se han reseteado
    bool hasErrors() const; // retorna un bool que indica si se han encontrado errores o no
    void resetCounters(); // Resetea los contadores de errores
};