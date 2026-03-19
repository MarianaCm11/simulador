/**
 * @file ClaseOrdenSimple.h
 * @brief Simple sorting algorithm — Bubble Sort.
 */

#pragma once
#include "Algoritmo.h"
#include <vector>

/**
 * @class ClaseOrdenSimple
 * @brief Bubble Sort: O(n^2) comparison-based sorting.
 */
class ClaseOrdenSimple : public Algoritmo {
public:
    explicit ClaseOrdenSimple(std::vector<int> datos = {5, 3, 8, 4, 2});

    void ejecutar() override;
    std::string nombre()      const override;
    std::string complejidad() const override;

private:
    std::vector<int> m_datos;
    int bubbleSort(); ///< Returns the number of passes performed.
};
