/**
 * @file ClaseHanoi.cpp
 * @brief Code generator — complete, compilable Towers of Hanoi program.
 */

#include "../include/ClaseHanoi.h"
#include "../include/Colores.h"
#include "../include/Utils.h"
#include <iostream>
#include <algorithm>
#include <cctype>

ClaseHanoi::ClaseHanoi(int discos) : m_discos(discos) {}

std::string ClaseHanoi::nombre()      const { return "TORRES DE HANOI"; }
std::string ClaseHanoi::complejidad() const {
    return "O(2^n) tiempo  |  O(n) espacio en pila de llamadas";
}

void ClaseHanoi::ejecutar() {
    const std::string& N = tamanio;

    // Determine a compilable disk count
    bool numerico = !N.empty() &&
        std::all_of(N.begin(), N.end(), [](unsigned char c){ return std::isdigit(c); });
    const std::string tamVal  = numerico ? N : "4";
    const std::string tamComt = numerico ? "" : "  // Tamanio no detectado; se usa 4 por defecto\n";

    UI::separador();
    std::cout << UI::CYAN << UI::BOLD
              << "[ CODIGO GENERADO: " << nombre() << " ]\n" << UI::RESET;
    std::cout << UI::MAGENTA << "  Contexto : " << N << " disco(s)\n" << UI::RESET;
    UI::separador();

    std::cout << UI::VERDE;

    // ---- Build generated code block then print with typing effect ------------
    std::string codigo;
    codigo += "// Estructura: Torres de Hanoi\n";

    codigo +=
        "#include <iostream>\n"
        "using namespace std;\n"
        "\n"
        "const int DISCOS = " + tamVal + ";" + tamComt +
        "\n"
        "void hanoi(int n, char desde, char hasta, char aux) {\n"
        "    if (n == 0) return;                    // Caso base\n"
        "    hanoi(n - 1, desde, aux, hasta);       // Mover n-1 al auxiliar\n"
        "    cout << \"Disco \" << n << \": [\" << desde << \"] --> [\" << hasta << \"]\\n\";\n"
        "    hanoi(n - 1, aux, hasta, desde);       // Mover n-1 al destino\n"
        "}\n"
        "\n"
        "int main() {\n"
        "    int discos = DISCOS;\n"
        "    while (true) {\n"
        "        cout << \"\\nPresione ENTER para continuar...\";\n"
        "        cin.clear(); cin.ignore(10000, '\\n'); cin.get();\n"
        "        system(\"cls\");\n"
        "        cout << \"\\n=== MENU INTERACTIVO: TORRES DE HANOI ===\\n\";\n"
        "        cout << \"1. Ver Reporte Teorico\\n\";\n"
        "        cout << \"2. Cambiar Numero de Discos\\n\";\n"
        "        cout << \"3. EJECUTAR (Resolver)\\n\";\n"
        "        cout << \"4. Salir\\n\";\n"
        "        cout << \"Elige una opcion: \";\n"
        "        int op;\n"
        "        if (!(cin >> op)) { cin.clear(); cin.ignore(10000, '\\n'); continue; }\n"
        "\n"
        "        if (op == 4) break;\n"
        "\n"
        "        switch(op) {\n"
        "            case 1: {\n"
        "                cout << \"\\n--- REPORTE TEORICO ---\\n\";\n"
        "                cout << \"[+] Discos Actuales: \" << discos << \"\\n\";\n"
        "                unsigned long long pasos = (1ULL << discos) - 1;\n"
        "                cout << \"[+] Movimientos Necesarios: \" << pasos << \" (2 a la n menos 1)\\n\";\n"
        "                cout << \"[+] Rendimiento: Exponencial O(2 a la n)\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 2: {\n"
        "                cout << \"\\nIngresa el nuevo numero de discos: \";\n"
        "                int d;\n"
        "                if (cin >> d && d > 0) {\n"
        "                    discos = d;\n"
        "                    cout << \"[+] Torre actualizada a \" << discos << \" discos.\\n\";\n"
        "                } else {\n"
        "                    cout << \"[X] Numero invalido.\\n\";\n"
        "                    cin.clear(); cin.ignore(10000, '\\n');\n"
        "                }\n"
        "                break;\n"
        "            }\n"
        "            case 3: {\n"
        "                cout << \"\\n[+] Resolviendo Hanoi para \" << discos << \" discos...\\n\\n\";\n"
        "                hanoi(discos, 'A', 'C', 'B');\n"
        "                cout << \"\\n[✔] ¡Resolucion completada exitosamente!\\n\";\n"
        "                break;\n"
        "            }\n"
        "            default: cout << \"[!] Opcion invalida.\\n\";\n"
        "        }\n"
        "    }\n"
        "    cout << \"\\n[+] Saliendo de la simulacion de Hanoi...\\n\";\n"
        "    return 0;\n"
        "}\n";



    imprimirLento(codigo);

    std::cout << UI::RESET;
    UI::separador();
    std::cout << UI::AMARILLO << UI::BOLD << "  Complejidad : " << UI::RESET
              << UI::AMARILLO << complejidad() << "\n";
    std::cout << "  Movimientos : 2 a la " << tamVal << " menos 1 = exponencial.\n" << UI::RESET;
    UI::separador();
    std::cout << "\n[[FIN_DEL_BLOQUE_DSA]]" << std::endl;
}

void ClaseHanoi::hanoi(int, char, char, char) {}
