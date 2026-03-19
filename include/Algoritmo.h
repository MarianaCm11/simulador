/**
 * @file Algoritmo.h
 * @brief Abstract base class for all DSA algorithm categories.
 *
 * Each concrete subclass overrides ejecutar() to PRINT a generated
 * C++ code block tailored to the tamanio and tipo_dato parameters
 * received from the AI bridge (argv[2] and argv[3]).
 */

#pragma once
#include <string>

/**
 * @class Algoritmo
 * @brief Abstract base. Carries context extracted from user input.
 */
class Algoritmo {
public:
    /** Size of the problem (e.g., "10", "N"). Set by main() from argv[2]. */
    std::string tamanio   = "N";

    /** Data type to use in generated code ("int", "float", "string").
     *  Set by main() from argv[3]. */
    std::string tipo_dato = "int";

    /** Main subject detected from user input (e.g., "Pokemon", "Animal").
     *  Used by ClasePOO to rename classes dynamically.
     *  Set by main() from argv[4]. Empty = use default Figura hierarchy. */
    std::string sujeto    = "";

    /**
     * @brief Generate and print a C++ code block for this algorithm.
     *
     * The output is a self-contained, compilable C++ snippet that uses
     * tipo_dato and tamanio as provided by the AI context extractor.
     */
    virtual void ejecutar() = 0;

    /**
     * @brief Return a human-readable name for display.
     */
    virtual std::string nombre() const = 0;

    /** Complexity description (displayed after the generated code). */
    virtual std::string complejidad() const { return "O(?)"; }

    virtual ~Algoritmo() = default;
};
