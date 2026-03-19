/**
 * @file ClaseListaEnlazada.h
 * @brief Singly Linked List data structure.
 */

#pragma once
#include "Algoritmo.h"
#include <memory>

/// Single node in the linked list.
struct NodoLista {
    int valor;
    std::shared_ptr<NodoLista> siguiente;
    explicit NodoLista(int v) : valor(v), siguiente(nullptr) {}
};

/**
 * @class ClaseListaEnlazada
 * @brief Singly linked list with insert, remove, and print operations.
 */
class ClaseListaEnlazada : public Algoritmo {
public:
    ClaseListaEnlazada();

    /// Inserts sample values and prints the list.
    void ejecutar() override;

    std::string nombre()      const override;
    std::string complejidad() const override;

    void insertarAlFrente(int valor);
    void insertarAlFinal(int valor);
    bool eliminar(int valor);
    void imprimir() const;

private:
    std::shared_ptr<NodoLista> m_cabeza; ///< Head of the list.
};
