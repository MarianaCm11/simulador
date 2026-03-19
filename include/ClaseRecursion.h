/**
 * @file ClaseRecursion.h
 * @brief Generic recursion showcase: Fibonacci and factorial.
 */

#pragma once
#include "Algoritmo.h"

/**
 * @class ClaseRecursion
 * @brief Demonstrates classic recursion patterns (Fibonacci, factorial).
 */
class ClaseRecursion : public Algoritmo {
public:
    explicit ClaseRecursion(int n = 10);

    void ejecutar() override;
    std::string nombre()      const override;
    std::string complejidad() const override;

private:
    int m_n;
    long long fibonacci(int n);
    long long factorial(int n);
};
