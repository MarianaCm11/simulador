/**
 * @file ClasePOO.h
 * @brief OOP showcase — demonstrates inheritance, encapsulation, polymorphism.
 *
 * This class is dispatched when the AI label is "POO". It prints a
 * small OOP example (a Figura hierarchy) to reinforce the concept.
 */

#pragma once
#include "Algoritmo.h"

/**
 * @class ClasePOO
 * @brief Showcases core OOP principles inline.
 */
class ClasePOO : public Algoritmo {
public:
    void ejecutar() override;
    std::string nombre()      const override;
    std::string complejidad() const override;
};
