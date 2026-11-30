#include "io/csv_handler.hpp"

#include <fstream>
#include <string>
#include <filesystem>
#include "models/member.hpp"
#include "utils/constants.hpp"
#include "utils/string_utils.hpp"
#include "validators/validator.hpp"

namespace {
    // Definir el nombre del modulo (usado por lloger)
    const char* const LOG_MODULE = "csv";

    // Definir los nombres de las columnas del csv 
    const char* const COLUMN_NAMES[Constants::EXPECTED_COLUMNS] = {
        "id", "name", "last_name", "gender", "age",
        "id_boss", "is_dead", "in_jail", "was_boss", "is_boss"
    };

    // Funcion para reportar errores en la carga/descarga en el archivo csv
    void reportError(Logger& logger, int lineNumber, int column, const std::string& value) {
        logger.error(LOG_MODULE, "linea " + std::to_string(lineNumber) + ", columna " + COLUMN_NAMES[column] + ": valor invalido '" + value + "'");
    }

    // Funcion para reportar errores relacionandos con la cantidad de columnas recibidas del csv en comparacion
    // con la cantidad esperada
    void reportColumnCount(Logger& logger, int lineNumber, int found) {
        std::string foundText = (found > Constants::EXPECTED_COLUMNS)
                                 ? "mas de " + std::to_string(Constants::EXPECTED_COLUMNS) : std::to_string(found);
        logger.error(LOG_MODULE, "linea " + std::to_string(lineNumber) + ": se esperaban " +
                     std::to_string(Constants::EXPECTED_COLUMNS) + " columnas y hay " + foundText);
    }

    // Encabezado esperado como texto
    std::string expectedHeader() {
        std::string header;
        for (int e = 0; e < Constants::EXPECTED_COLUMNS; ++e) {
            if (e > 0) header += Constants::CSV_DELIMITER;
            header += COLUMN_NAMES[e];
        }
        return header;
    }

    // Retorna true si la linea ya separada en campos es exactamente el encabezado esperado
    bool isExpectedHeader(const std::string fields[], int n) {
        if (n != Constants::EXPECTED_COLUMNS) return false;

        // Comprueba una a una si cada nombre de la columna coincide con el nombre esperado/correcto
        for (int e = 0; e < Constants::EXPECTED_COLUMNS; ++e) {
            if (fields[e] != COLUMN_NAMES[e]) return false;
        }
        return true;
    }

    // Escribe un miembro como una linea del csv 
    void writeMemberLine(std::ostream& out, const Member& m) {
        const char d = Constants::CSV_DELIMITER;
        out << m.getId()       << d
            << m.getName()     << d
            << m.getLastName() << d
            << m.getGender()   << d
            << m.getAge()      << d
            << m.getIdBoss()   << d
            << m.isDead()      << d
            << m.inJail()      << d
            << m.wasBoss()     << d
            << m.isBoss()      << '\n';
    }
}

std::string toString(CsvReadResult result) {
    switch (result) {
        case CsvReadResult::OK:              return "OK";
        case CsvReadResult::FILE_NOT_OPEN:   return "No se logro abrir el archivo";
        case CsvReadResult::INVALID_CONTENT: return "Contenido invalido o erroneo";
        case CsvReadResult::INVALID_HEADER:  return "Encabezado invalido o incompleto";
    }
    return "error desconocido";
}

CsvReadResult CsvHandler::readMembers(const std::string& path, LinkedList& members, Logger& logger) {
    std::ifstream file(path);
    
    // si se produjo un error al abrir el archivo se reporta el error y se loggea 
    if (!file.is_open()) {
        logger.error(LOG_MODULE, "no se pudo abrir el archivo '" + path + "'");
        return CsvReadResult::FILE_NOT_OPEN;
    }

    std::string line; // Linea que sera procesada
    std::string fields[Constants::EXPECTED_COLUMNS]; // Campos en los que sera extraida la informacion de la linea
    int lineNumber = 0; 
    int errorCount = 0; // Catidad de errores encontrados en esta lectura
    int validCount = 0; // Cantidad de registros validas encontradas
    bool firstDataLine = true;   // Revisa el encabezado 

    // Extraemos linea por linea hasta terminar el archivo
    while (std::getline(file, line)) {
        // Aumentar en cada iteracion la linea que se esta revisadno
        ++lineNumber;
        // Evitar errores con archivos de excel o otras extensiones (evitar lecturas erroneas o falsos errores con el encabezado)
        if (lineNumber == 1 && line.compare(0, 3, "\xEF\xBB\xBF") == 0) line.erase(0, 3);

        if (string_utils::trim(line).empty()) {
            continue; // linea vacia
        }

        // Extraer los campos 
        int n = string_utils::splitLine(line, Constants::CSV_DELIMITER, fields, Constants::EXPECTED_COLUMNS);

        // Si es la primera linea
        if (firstDataLine) {
            firstDataLine = false;

            // Si el primer campo no es un numero, la linea no es un registro, por tanto es el encabezado
            // (Para evitar errores con archivos sin encabezado)
            int firstValue = 0;
            if (!string_utils::tryParseInt(fields[0], firstValue)) {
                // Validar el encabezado
                if (!isExpectedHeader(fields, n)) {
                    // Reportar el error de la linea
                    logger.error(LOG_MODULE, "linea " + std::to_string(lineNumber) +
                                 ": encabezado invalido o incompleto (se encontro '" +
                                 string_utils::trim(line) + "'). Debe ser: " + expectedHeader());
                    return CsvReadResult::INVALID_HEADER; // No se continua procesando el csv y se reportar el error
                }
                continue; // encabezado correcto
            }
        }

        // Si la linea no posee la cantidad de campos establecida se reporta el error
        if (!Validator::isValidColumnCount(n)) {
            reportColumnCount(logger, lineNumber, n); //Reportar en el log
            ++errorCount;
            continue; // Saltar a la siguiente iteracion para evitar almacenar en la lista 'members'
        }

        int id = 0, age = 0, idBoss = 0;
        char gender = 'H';
        bool isDead = false, inJail = false, wasBoss = false, isBoss = false;
        bool lineOk = true; // Bandera que decide si la linea que se esta procesando es valida o n 

        // Funcion lambda para reportar rapidamente errores encontrado en cada columna
        auto fail = [&](int column) {
            reportError(logger, lineNumber, column, fields[column]);
            lineOk = false; // Se descativa la badnera para evitar procesar una linea con errores
        };

        // Validar cada campo
        if (!Validator::isValidId(fields[0], id))           fail(0);
        if (!Validator::isValidName(fields[1]))             fail(1);
        if (!Validator::isValidName(fields[2]))             fail(2);
        if (!Validator::isValidGender(fields[3], gender))   fail(3);
        if (!Validator::isValidAge(fields[4], age))         fail(4);
        if (!Validator::isValidBossId(fields[5], idBoss))   fail(5);
        if (!Validator::isValidBool(fields[6], isDead))     fail(6);
        if (!Validator::isValidBool(fields[7], inJail))     fail(7);
        if (!Validator::isValidBool(fields[8], wasBoss))    fail(8);
        if (!Validator::isValidBool(fields[9], isBoss))     fail(9);

        // si la linea es invalida se aumenta la cantidad de errores y se salta a la siguiente iteracion para no leer datos
        // erroneos
        if (!lineOk) {
            ++errorCount;
            continue; 
        }

        // Si paso todos los filtros se agrega como nuevo miembro a la lista y se aumenta la cantidad de columnas validas
        members.append(Member(id, fields[1], fields[2], gender, age, idBoss, isDead, inJail, wasBoss, isBoss));
        ++validCount;
    }

    // Si hubo errores en la lectura se genera un informe en el log con informacion sobre la cantidad de errores detectados 
    // al realizar la carga de archivos
    if (errorCount > 0) {
        logger.info(LOG_MODULE, "carga rechazada: " + std::to_string(errorCount) +
                    " linea(s) con errores");
        members.clear(); // Limpiamos la lista 
        return CsvReadResult::INVALID_CONTENT; // Retornar el  tipo de error
    }

    // Si no hubo errores se genera un informe con la cantidad de registros procesados y la ruta del archivo 
    // ademas de retornar el estado de OK
    logger.info(LOG_MODULE, std::to_string(validCount) + " registro(s) leidos de '" + path + "'");
    return CsvReadResult::OK;
}

// Escribe los datos enviados como paramtero en el archivo csv
bool CsvHandler::writeMembers(const std::string& path, const LinkedList& members, Logger& logger) {
    namespace fs = std::filesystem;
    // Crea una ruta temporal en este caso familia.csv.tmp
    const std::string tmpPath = path + ".tmp";
    // Crea una ruta para un backup // familia.bak
    const std::string bakPath = fs::path(path).replace_extension(".bak").string();
    const std::string oldPath = path + ".old";
    std::error_code ec;

    // Escribir en el archivo temporal
    std::ofstream file(tmpPath);
    if (!file.is_open()) {
        logger.error(LOG_MODULE, "no se pudo abrir '" + tmpPath + "' para escribir");
        return false;
    }

    // Copiar el header y los miembros
    file << expectedHeader() << '\n';
    for (const ListNode* node = members.getHead(); node != nullptr; node = node->getNext()) {
        writeMemberLine(file, node->getData());
    }
    file.close(); // Cerrar antes de renombrar

    // Si la escritura termino con fallos se remueve el archivo temporal y se cancela la operacion de escritura
    if (file.fail()) {
        logger.error(LOG_MODULE, "Fallo al escribir en '" + tmpPath + "'. El archivo original no se modifico");
        fs::remove(tmpPath, ec);
        return false;
    }

    // Crea  una copia/respaldo de seguridad del primer archivo csv original 
    if (fs::exists(path, ec) && !fs::exists(bakPath, ec)) {
        fs::copy_file(path, bakPath, ec);
        if (ec) {
            logger.warning(LOG_MODULE, "No se pudo crear la copia de seguridad '" + bakPath + "': " + ec.message());
            ec.clear();
        }
    }

    // Mover temporalmente el archivo original si existe para evitar fallos al sobrescribir en Windows
    bool hadOriginal = fs::exists(path, ec);
    if (hadOriginal) {
        fs::remove(oldPath, ec);
        ec.clear();
        fs::rename(path, oldPath, ec);
        if (ec) {
            logger.error(LOG_MODULE, "no se pudo reemplazar '" + path + "': " + ec.message() + ". El archivo original no se modifico");
            fs::remove(tmpPath, ec);
            return false;
        }
    }

    // Renombrar el archivo temporal 
    fs::rename(tmpPath, path, ec);
    if (ec) {
        logger.error(LOG_MODULE, "no se pudo reemplazar '" + path + "': " + ec.message() + ". El archivo original no se modifico");
        fs::remove(tmpPath, ec);   // no dejar el temporal suelto
        if (hadOriginal) {
            std::error_code restoreEc;
            fs::rename(oldPath, path, restoreEc);
        }
        return false;
    }

    if (hadOriginal) {
        fs::remove(oldPath, ec);
    }

    logger.info(LOG_MODULE, std::to_string(members.getSize()) + " registro(s) escritos en '" + path + "'");
    return true;
}