/**
 * @file ClaseHanoi.h
 * @brief Towers of Hanoi — recursive algorithm.
 */

#pragma once
#include "Algoritmo.h"

/**
 * @class ClaseHanoi
 * @brief Solves the Tower of Hanoi problem recursively.
 *
 * Classic divide-and-conquer recursion:
 *   1. Move N-1 disks from source to auxiliary peg.
 *   2. Move the largest disk from source to target peg.
 *   3. Move N-1 disks from auxiliary to target peg.
 */
class ClaseHanoi : public Algoritmo {
public:
    /**
     * @brief Construct a Hanoi solver.
     * @param discos Number of disks to solve for (default 3).
     */
    explicit ClaseHanoi(int discos = 3);

    /// Entry point: calls the recursive helper with default peg names.
    void ejecutar() override;

    std::string nombre()      const override;
    std::string complejidad() const override;

private:
    int m_discos; ///< Number of disks.

    /**
     * @brief Recursive helper that prints each disk move.
     * @param n     Number of disks remaining.
     * @param desde Source peg label.
     * @param hasta Target peg label.
     * @param aux   Auxiliary peg label.
     */
    void hanoi(int n, char desde, char hasta, char aux);
};
