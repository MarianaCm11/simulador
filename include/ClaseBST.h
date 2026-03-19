/**
 * @file ClaseBST.h
 * @brief Binary Search Tree (BST) — raw-pointer node implementation.
 *
 * Uses manual memory management (new/delete) as required by the project
 * to demonstrate dynamic memory allocation and cleanup explicitly.
 */

#pragma once
#include "Algoritmo.h"

// ─────────────────────────────────────────────────────────────────────────────
// BST Node
// ─────────────────────────────────────────────────────────────────────────────

/**
 * @struct NodoBST
 * @brief A single node in the Binary Search Tree.
 */
struct NodoBST {
    int valor;
    NodoBST* izquierdo;
    NodoBST* derecho;

    explicit NodoBST(int v) : valor(v), izquierdo(nullptr), derecho(nullptr) {}
};

// ─────────────────────────────────────────────────────────────────────────────
// BST Class
// ─────────────────────────────────────────────────────────────────────────────

/**
 * @class ClaseBST
 * @brief Binary Search Tree with insert, search, and in-order traversal.
 *
 * Properties maintained:
 *   - Left subtree contains only nodes with values  < current node.
 *   - Right subtree contains only nodes with values > current node.
 *
 * Memory is managed manually: destructor calls liberarArbol() which
 * recurses through all nodes and calls delete on each one.
 */
class ClaseBST : public Algoritmo {
public:
    ClaseBST();
    ~ClaseBST(); ///< Destructor: frees all nodes with delete.

    /// Interactive: lets the user insert values and search for one.
    void ejecutar() override;

    std::string nombre()      const override;
    std::string complejidad() const override;

    /// Insert a value into the BST.
    void insertar(int valor);

    /// Search for a value; returns true if found.
    bool buscar(int valor) const;

    /// Print the tree in-order (ascending order).
    void inOrden() const;

private:
    NodoBST* m_raiz; ///< Root of the tree (raw pointer).

    // ── Recursive helpers ──────────────────────────────────────────────────
    NodoBST* insertarRec(NodoBST* nodo, int valor);
    bool     buscarRec(const NodoBST* nodo, int valor) const;
    void     inOrdenRec(const NodoBST* nodo) const;
    void     liberarArbol(NodoBST* nodo); ///< Recursively deletes all nodes.
};
