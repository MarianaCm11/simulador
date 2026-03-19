#ifndef COLORES_H
#define COLORES_H

#include <string>

namespace UI {
    const std::string RESET   = "\033[0m";
    const std::string BOLD    = "\033[1m";
    const std::string CYAN    = "\033[96m";
    const std::string MAGENTA = "\033[95m";
    const std::string AZUL    = "\033[94m";
    const std::string VERDE   = "\033[92m";
    const std::string AMARILLO = "\033[93m";
    const std::string ROJO    = "\033[91m";
    
    inline void separador() {
        // Usamos el mismo estilo de separador que en Python
        std::printf("\033[95m---------------------------------------------------------------\033[0m\n");
    }
}

#endif