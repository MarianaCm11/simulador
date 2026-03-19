/**
 * @file FactoriaAlgoritmos.cpp
 * @brief Factory implementation — maps AI output labels to Algoritmo objects.
 *
 * The label comparison is made case-insensitive by transforming it to
 * uppercase before matching, so "hanoi", "HANOI", and "Hanoi" all work.
 */

#include "../include/FactoriaAlgoritmos.h"
#include "../include/ClaseHanoi.h"
#include "../include/ClaseQuickSort.h"
#include "../include/ClaseMergeSort.h"
#include "../include/ClasePilayCola.h"
#include "../include/ClaseBST.h"
#include "../include/ClaseListaEnlazada.h"
#include "../include/ClaseRecursion.h"
#include "../include/ClaseOrdenSimple.h"
#include "../include/ClasePOO.h"

#include <algorithm>
#include <cctype>

static std::string toUpper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c){ return std::toupper(c); });
    return s;
}

std::unique_ptr<Algoritmo> FactoriaAlgoritmos::crear(const std::string& etiqueta) {
    const std::string label = toUpper(etiqueta);

    if (label == "HANOI")        return std::make_unique<ClaseHanoi>();
    if (label == "QUICK_SORT")   return std::make_unique<ClaseQuickSort>();
    if (label == "MERGE_SORT")   return std::make_unique<ClaseMergeSort>();
    if (label == "STACK")        return std::make_unique<ClasePila>();
    if (label == "QUEUE")        return std::make_unique<ClaseCola>();
    if (label == "LINKED_LIST")  return std::make_unique<ClaseListaEnlazada>();
    if (label == "BST")          return std::make_unique<ClaseBST>();
    if (label == "RECURSION")    return std::make_unique<ClaseRecursion>();
    if (label == "SIMPLE_SORT")  return std::make_unique<ClaseOrdenSimple>();
    if (label == "POO")          return std::make_unique<ClasePOO>();

    return nullptr; // Unknown label — caller must handle this case.
}
