/**
 * @file ClaseMergeSort.h
 * @brief Merge Sort algorithm — stable, divide-and-conquer sort.
 */

#pragma once
#include "Algoritmo.h"
#include <vector>

/**
 * @class ClaseMergeSort
 * @brief Stable Merge Sort that splits, sorts, then merges sub-arrays.
 */
class ClaseMergeSort : public Algoritmo {
public:
    explicit ClaseMergeSort(std::vector<int> datos = {38, 27, 43, 3, 9, 82, 10});

    void ejecutar() override;
    std::string nombre()      const override;
    std::string complejidad() const override;

private:
    std::vector<int> m_datos;

    void mergeSort(std::vector<int>& arr, int izq, int der);
    void merge(std::vector<int>& arr, int izq, int mid, int der);
};
