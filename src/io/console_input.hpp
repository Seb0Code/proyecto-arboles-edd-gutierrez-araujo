#pragma once
#include <string>

// Se encarga del flujo de entrada de datos al programa de forma correcta
namespace ConsoleInput {
    // Estados de input
    enum class InputStatus {
        OK, // El usuario ingreso de forma correcta los datos de entrada 
        CANCELLED, // El usuario cancelo la operacion
        ERROR // El usuario ingreso incorrectamente los datos a la entrada
    };

    // Transforma el estado de input a texto
    std::string toString(InputStatus inputResult);

    // Recibe una entrada y determina si el usuario querie cancelar
    bool isCancel(const std::string &input);

    // Se encarga de extraer correctamente la linea y obtener los datos ingresados por el usuario
    std::string readLine();

    // Lee la entrada y lo intenta convertir a tipo entero   
    InputStatus readInt (int &out);

    // Lee la entrada y lo intenta convertir a tipo entero
    InputStatus readBool (bool &out);

    // Lee la entrada y lo intenta convertir a tipo entero
    InputStatus readString(std::string &out);
}