/**
 * @file ClaseRecursion.cpp
 * @brief Code generator — complete, compilable Fibonacci & Factorial program.
 */

#include "../include/ClaseRecursion.h"
#include "../include/Colores.h"
#include "../include/Utils.h"
#include <iostream>
#include <algorithm>
#include <cctype>

ClaseRecursion::ClaseRecursion(int n) : m_n(n) {}

std::string ClaseRecursion::nombre()      const { return "RECURSION  (FIBONACCI & FACTORIAL)"; }
std::string ClaseRecursion::complejidad() const {
    return "Fibonacci O(2^n) naive  |  Factorial O(n)  |  O(n) pila";
}

void ClaseRecursion::ejecutar() {
    const std::string& N = tamanio;

    bool numerico = !N.empty() &&
        std::all_of(N.begin(), N.end(), [](unsigned char c){ return std::isdigit(c); });
    const std::string tamVal  = numerico ? N : "10";
    const std::string tamComt = numerico ? "" : "  // Ajusta al valor deseado\n";

    UI::separador();
    std::cout << UI::CYAN << UI::BOLD
              << "[ CODIGO GENERADO: " << nombre() << " ]\n" << UI::RESET;
    std::cout << UI::MAGENTA
              << "  Contexto : calcular hasta N=" << N << "\n" << UI::RESET;
    UI::separador();

    std::cout << UI::VERDE;

    // ---- Build generated code block then print with typing effect ------------
    std::string codigo;
    codigo += "// Estructura: Recursion\n";

    codigo +=
        "#include <iostream>\n"
        "using namespace std;\n"
        "\n"
        "const int N = " + tamVal + ";" + tamComt +
        "\n"
        "long long fibonacci(int n) {\n"
        "    if (n <= 0) return 0;\n"
        "    if (n == 1) return 1;\n"
        "    return fibonacci(n - 1) + fibonacci(n - 2);\n"
        "}\n"
        "\n"
        "long long factorial(int n) {\n"
        "    if (n <= 1) return 1;\n"
        "    return n * factorial(n - 1);\n"
        "}\n"
        "\n"
        "int main() {\n"
        "    int num = N;\n"
        "    while (true) {\n"
        "        cout << \"\\nPresione ENTER para continuar...\";\n"
        "        cin.clear(); cin.ignore(10000, '\\n'); cin.get();\n"
        "        system(\"cls\");\n"
        "        cout << \"\\n=== MENU INTERACTIVO: RECURSION ===\\n\";\n"
        "        cout << \"1. Cambiar valor de N (Actual: \" << num << \")\\n\";\n"
        "        cout << \"2. Calcular Factorial de N\\n\";\n"
        "        cout << \"3. Calcular Fibonacci de N\\n\";\n"
        "        cout << \"4. Mostrar Serie Fibonacci hasta N\\n\";\n"
        "        cout << \"5. Salir\\n\";\n"
        "        cout << \"Elige una opcion: \";\n"
        "        int op;\n"
        "        if (!(cin >> op)) { cin.clear(); cin.ignore(10000, '\\n'); continue; }\n"
        "\n"
        "        if (op == 5) break;\n"
        "\n"
        "        switch(op) {\n"
        "            case 1: {\n"
        "                cout << \"\\n[+] Ingresa nuevo valor positivo para N: \";\n"
        "                int d;\n"
        "                if (cin >> d && d >= 0) {\n"
        "                    num = d;\n"
        "                    cout << \"[+] N actualizado a \" << num << \".\\n\";\n"
        "                } else {\n"
        "                    cout << \"[X] Numero invalido. Intenta de nuevo.\\n\";\n"
        "                    cin.clear(); cin.ignore(10000, '\\n');\n"
        "                }\n"
        "                break;\n"
        "            }\n"
        "            case 2: {\n"
        "                cout << \"\\n[+] Calculando Factorial de \" << num << \"...\\n\";\n"
        "                cout << \"Resultado fact(\" << num << \") = \" << factorial(num) << \"\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 3: {\n"
        "                cout << \"\\n[+] Calculando Fibonacci para posicion \" << num << \"...\\n\";\n"
        "                cout << \"Resultado fib(\" << num << \") = \" << fibonacci(num) << \"\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 4: {\n"
        "                cout << \"\\n[+] Serie Fibonacci (Posiciones 0 a \" << num << \"):\\n[ \";\n"
        "                for (int i = 0; i <= num; i++) {\n"
        "                    cout << fibonacci(i);\n"
        "                    if (i < num) cout << \", \";\n"
        "                }\n"
        "                cout << \" ]\\n\";\n"
        "                break;\n"
        "            }\n"
        "            default: cout << \"[!] Opcion invalida.\\n\";\n"
        "        }\n"
        "    }\n"
        "    cout << \"\\n[+] Simulacion recursiva terminada. Saliendo...\\n\";\n"
        "    return 0;\n"
        "}\n";

    codigo += "\n[[FIN_DEL_BLOQUE_DSA]]\n";

    imprimirLento(codigo);

    std::cout << UI::RESET;
    UI::separador();
    std::cout << UI::AMARILLO << UI::BOLD << "  Complejidad : " << UI::RESET
              << UI::AMARILLO << complejidad() << "\n";
    std::cout << "  Consejo  : para N > 30 usa memoizacion para Fibonacci.\n"
              << "             fact(N) es exacto con long long hasta N=20.\n" << UI::RESET;
    UI::separador();
}

long long ClaseRecursion::fibonacci(int n) {
    if (n <= 0) return 0;
    if (n == 1) return 1;
    return fibonacci(n-1) + fibonacci(n-2);
}
long long ClaseRecursion::factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n-1);
}
