/**
 * @file FactoriaAlgoritmos.h
 * @brief Factory class that maps AI output labels to Algoritmo instances.
 *
 * Accepted labels (case-insensitive):
 *   QUICK_SORT, MERGE_SORT, STACK, QUEUE, LINKED_LIST,
 *   BST, HANOI, RECURSION, SIMPLE_SORT, POO
 *
 * Returns nullptr if the label is unknown, so the caller must
 * always check before dereferencing the returned pointer.
 */

#pragma once
#include "Algoritmo.h"
#include <memory>
#include <string>

/**
 * @class FactoriaAlgoritmos
 * @brief Factory that instantiates the correct Algoritmo subclass.
 */
class FactoriaAlgoritmos {
public:
    /**
     * @brief Create and return the algorithm corresponding to the given label.
     * @param etiqueta  Label string produced by the neural network.
     * @return          Owning smart pointer to the algorithm, or nullptr if unknown.
     */
    static std::unique_ptr<Algoritmo> crear(const std::string& etiqueta);
};
