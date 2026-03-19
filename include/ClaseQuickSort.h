/**
 * @file ClaseQuickSort.h
 * @brief Quick Sort algorithm with last-element pivot strategy.
 */

#pragma once
#include "Algoritmo.h"
#include <vector>

/**
 * @class ClaseQuickSort
 * @brief In-place Quick Sort using the last element as pivot.
 *
 * Partition step rearranges elements around the pivot so that
 * all elements smaller than the pivot appear before it, and all
 * elements greater appear after it. Recurse on both halves.
 */
class ClaseQuickSort : public Algoritmo {
public:
    /**
     * @brief Construct a QuickSort instance with a data set.
     * @param datos Vector of integers to sort (defaults to a sample dataset).
     */
    explicit ClaseQuickSort(std::vector<int> datos = {64, 34, 25, 12, 22, 11, 90});

    /// Sorts m_datos in-place and prints the result.
    void ejecutar() override;

    std::string nombre()      const override;
    std::string complejidad() const override;

private:
    std::vector<int> m_datos; ///< The dataset to sort.

    /**
     * @brief Partition m_datos[bajo..alto] around the pivot.
     * @return Index of the pivot after partitioning.
     */
    int partition(int bajo, int alto);

    /**
     * @brief Recursive Quick Sort driver.
     * @param bajo  Lower index (inclusive).
     * @param alto  Upper index (inclusive).
     */
    void quickSort(int bajo, int alto);
};
