/**
 * @file Utils.h
 * @brief Shared utility functions for DSA_IA_Solver.
 *
 * imprimirLento() prints a string character-by-character, imitating
 * the typing animation seen in tools like Cursor / ChatGPT.
 *
 * Speed rules:
 *   - Visible characters : `ms` milliseconds delay (default 10 ms).
 *   - Spaces / newlines  : 0 ms  →  code "flows" instead of feeling tedious.
 */

#pragma once
#include <iostream>
#include <string>
#include <thread>
#include <chrono>

/**
 * @brief Prints @p texto character-by-character with a typing effect.
 *
 * Spaces (' '), newlines ('\n') and tabs ('\t') are printed instantly
 * so indentation and line breaks don't drag the animation.
 *
 * @param texto  The string to animate.
 * @param ms     Delay in milliseconds for non-whitespace characters (default 10).
 */
inline void imprimirLento(const std::string& texto, int ms = 10) {
    for (char c : texto) {
        std::cout << c << std::flush;
        if (c != ' ' && c != '\n' && c != '\t')
            std::this_thread::sleep_for(std::chrono::milliseconds(ms));
    }
    // Delimitador estricto para que Python sepa exactamente donde termina el codigo
    std::cout << "\n###END_OF_DSA_CODE_XYZZY###\n" << std::flush;
}
