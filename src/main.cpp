/**
 * @file main.cpp
 * @brief DSA AI Solver — Code Generator v1.0
 *
 * Modes:
 *   [A] CLI  (argc >= 2):
 *         argv[1] = AI label          (e.g. "QUICK_SORT")
 *         argv[2] = problem size      (e.g. "20")   — optional, default "N"
 *         argv[3] = data type         (e.g. "float") — optional, default "int"
 *
 *   [B] Interactive menu (no args):
 *         Prompts the user for a label, size, and type, then generates code.
 *
 * The algorithm's ejecutar() prints a complete, self-contained C++ snippet
 * parameterised by tamanio and tipo_dato.
 */

#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
#include <limits>
#include "../include/FactoriaAlgoritmos.h"
#include "../include/Colores.h"

// ─── Helpers ──────────────────────────────────────────────────────────────────

static std::string toUpper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c){ return std::toupper(c); });
    return s;
}

static void mostrarMenu() {
    UI::separador();
    std::cout << UI::CYAN << UI::BOLD
              << "  DSA Code Generator  -  Selecciona un modulo\n" << UI::RESET;
    UI::separador();
    std::cout << UI::AMARILLO
              << "  HANOI        ->  Torres de Hanoi\n"
              << "  QUICK_SORT   ->  Quick Sort\n"
              << "  MERGE_SORT   ->  Merge Sort\n"
              << "  STACK        ->  Pila  (Stack LIFO)\n"
              << "  QUEUE        ->  Cola  (Queue FIFO)\n"
              << "  LINKED_LIST  ->  Lista Enlazada Simple\n"
              << "  BST          ->  Arbol Binario de Busqueda\n"
              << "  RECURSION    ->  Recursion  (Fibonacci / Factorial)\n"
              << "  SIMPLE_SORT  ->  Bubble Sort\n"
              << "  POO          ->  Principios de POO\n"
              << "  salir        ->  Salir\n"
              << UI::RESET;
    UI::separador();
    std::cout << UI::AZUL << UI::BOLD << "user@dsa_solver ~> " << UI::RESET;
}

/**
 * @brief Validate that tipo_dato is one of the three accepted types.
 *        Falls back to "int" for any unknown value.
 */
static std::string validarTipo(const std::string& tipo) {
    if (tipo == "float" || tipo == "string" || tipo == "int") return tipo;
    return "int";
}

static int despachar(const std::string& etiqueta,
                     const std::string& tamanio,
                     const std::string& tipo_dato,
                     const std::string& sujeto = "") {
    auto algoritmo = FactoriaAlgoritmos::crear(etiqueta);
    if (!algoritmo) {
        std::cerr << UI::ROJO
                  << "\n  [ERROR] Etiqueta desconocida: \"" << etiqueta << "\"\n"
                  << UI::RESET;
        return 1;
    }
    // Inject context extracted by Python.
    algoritmo->tamanio   = tamanio;
    algoritmo->tipo_dato = validarTipo(tipo_dato);
    algoritmo->sujeto    = sujeto;

    algoritmo->ejecutar();
    return 0;
}

// ─── Main ─────────────────────────────────────────────────────────────────────

int main(int argc, char* argv[]) {
    // ── Mode A: CLI ──────────────────────────────────────────────────────
    if (argc >= 2) {
        const std::string etiqueta  = toUpper(std::string(argv[1]));
        const std::string tamanio   = (argc >= 3) ? std::string(argv[2]) : "N";
        const std::string tipo_dato = (argc >= 4) ? std::string(argv[3]) : "int";
        const std::string sujeto    = (argc >= 5) ? std::string(argv[4]) : "";

        std::cout << UI::MAGENTA << "  >> Algoritmo : " << UI::BOLD << etiqueta  << UI::RESET << "\n";
        std::cout << UI::MAGENTA << "  >> Tamano    : " << UI::BOLD << tamanio   << UI::RESET << "\n";
        std::cout << UI::MAGENTA << "  >> Tipo      : " << UI::BOLD << tipo_dato << UI::RESET << "\n";
        if (!sujeto.empty())
        std::cout << UI::MAGENTA << "  >> Sujeto    : " << UI::BOLD << sujeto   << UI::RESET << "\n";

        return despachar(etiqueta, tamanio, tipo_dato, sujeto);
    }

    // ── Mode B: Interactive ──────────────────────────────────────────────
    std::cout << UI::CYAN << UI::BOLD
              << "\n  DSA IA Solver  -  Code Generator v1.0\n"
              << UI::RESET;

    std::string etiqueta, tamanio, tipo_dato;

    while (true) {
        mostrarMenu();
        if (!(std::cin >> etiqueta)) break;
        if (toUpper(etiqueta) == "SALIR") {
            std::cout << UI::AMARILLO << "\n  Cerrando sistemas...\n" << UI::RESET;
            break;
        }

        std::cout << UI::AZUL << "  Tamano del problema (ej: 10, N): " << UI::RESET;
        std::cin >> tamanio;

        std::cout << UI::AZUL << "  Tipo de dato (int / float / string): " << UI::RESET;
        std::cin >> tipo_dato;

        std::string sujeto;
        if (toUpper(etiqueta) == "POO") {
            std::cout << UI::AZUL << "  Sujeto/Tema (ej: Pokemon, Animal, Vehiculo): " << UI::RESET;
            std::cin >> sujeto;
        }

        despachar(toUpper(etiqueta), tamanio, tipo_dato, sujeto);
    }

    return 0;
}
