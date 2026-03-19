/**
 * @file ClasePilayCola.h
 * @brief Template-based Stack (Pila) and Queue (Cola) data structures.
 *
 * Both are implemented as thin wrappers around std::deque with a
 * clean public interface, and wrapped in classes that inherit from
 * Algoritmo so they can be dispatched via the factory.
 */

#pragma once
#include "Algoritmo.h"
#include <deque>
#include <stdexcept>
#include <string>

// ─────────────────────────────────────────────────────────────────────────────
// Generic Stack (Pila)
// ─────────────────────────────────────────────────────────────────────────────

/**
 * @class Pila
 * @brief LIFO stack (Last-In First-Out) templated container.
 * @tparam T Element type stored in the stack.
 */
template<typename T>
class Pila {
public:
    /// Push an element onto the top.
    void push(const T& valor) { m_datos.push_back(valor); }

    /// Remove and return the top element.
    T pop() {
        if (empty()) throw std::underflow_error("Pila vacia");
        T tope = m_datos.back();
        m_datos.pop_back();
        return tope;
    }

    /// Peek at the top element without removing it.
    const T& tope() const {
        if (empty()) throw std::underflow_error("Pila vacia");
        return m_datos.back();
    }

    bool empty() const { return m_datos.empty(); }
    std::size_t size() const { return m_datos.size(); }

private:
    std::deque<T> m_datos;
};

// ─────────────────────────────────────────────────────────────────────────────
// Generic Queue (Cola)
// ─────────────────────────────────────────────────────────────────────────────

/**
 * @class Cola
 * @brief FIFO queue (First-In First-Out) templated container.
 * @tparam T Element type stored in the queue.
 */
template<typename T>
class Cola {
public:
    /// Enqueue an element at the back.
    void encolar(const T& valor) { m_datos.push_back(valor); }

    /// Dequeue and return the front element.
    T desencolar() {
        if (empty()) throw std::underflow_error("Cola vacia");
        T frente = m_datos.front();
        m_datos.pop_front();
        return frente;
    }

    /// Peek at the front element without removing it.
    const T& frente() const {
        if (empty()) throw std::underflow_error("Cola vacia");
        return m_datos.front();
    }

    bool empty() const { return m_datos.empty(); }
    std::size_t size() const { return m_datos.size(); }

private:
    std::deque<T> m_datos;
};

// ─────────────────────────────────────────────────────────────────────────────
// Algoritmo wrappers for Factory dispatch
// ─────────────────────────────────────────────────────────────────────────────

/**
 * @class ClasePila
 * @brief Algoritmo wrapper that demonstrates an integer Pila<int>.
 */
class ClasePila : public Algoritmo {
public:
    void ejecutar() override;
    std::string nombre()      const override;
    std::string complejidad() const override;
};

/**
 * @class ClaseCola
 * @brief Algoritmo wrapper that demonstrates an integer Cola<int>.
 */
class ClaseCola : public Algoritmo {
public:
    void ejecutar() override;
    std::string nombre()      const override;
    std::string complejidad() const override;
};
