/**
 * @file ClaseListaEnlazada.cpp
 * @brief Code generator -- complete, compilable Linked List program.
 *        Generated main() auto-inserts tamano elements and prints the list.
 */

#include "../include/ClaseListaEnlazada.h"
#include "../include/Colores.h"
#include "../include/Utils.h"
#include <iostream>
#include <algorithm>
#include <cctype>

ClaseListaEnlazada::ClaseListaEnlazada() : m_cabeza(nullptr) {}

std::string ClaseListaEnlazada::nombre()      const { return "LISTA ENLAZADA SIMPLE"; }
std::string ClaseListaEnlazada::complejidad() const {
    return "O(1) insercion al frente  |  O(n) busqueda/insercion al final";
}

void ClaseListaEnlazada::ejecutar() {
    const std::string& T = tipo_dato;
    const std::string& N = tamanio;

    bool numerico = !N.empty() &&
        std::all_of(N.begin(), N.end(), [](unsigned char c){ return std::isdigit(c); });
    const std::string tamVal = numerico ? N : "8";

    // Always include <string> -- needed for to_string() in the generated main
    const std::string inclStr = "#include <string>\n";

    // Build the cin read statement for the detected type
    std::string cinRead;
    if (T == "string")
        cinRead = "        getline(cin >> ws, val);  // Acepta espacios";
    else
        cinRead = "        cin >> val;";

    // -------------------------------------------------------------------------

    UI::separador();
    std::cout << UI::CYAN << UI::BOLD
              << "[ CODIGO GENERADO: " << nombre() << " ]\n" << UI::RESET;
    std::cout << UI::MAGENTA
              << "  Contexto : " << tamVal << " nodo(s)  |  tipo: " << T << "\n"
              << UI::RESET;
    UI::separador();

    std::cout << UI::VERDE;

    // ---- Build generated code block then print with typing effect ------------
    std::string codigo;
    codigo += "// Estructura: Lista Enlazada\n";

    // Includes
    codigo +=
        "#include <iostream>\n"
        + inclStr +
        "using namespace std;\n"
        "\n";

    // Node struct
    codigo +=
        "struct Nodo {\n"
        "    " + T + " dato;\n"
        "    Nodo* siguiente;\n"
        "    Nodo(" + T + " d) : dato(d), siguiente(nullptr) {}\n"
        "};\n"
        "\n";

    // Functions
    codigo +=
        "void insertarAlFrente(Nodo*& cabeza, " + T + " valor) {\n"
        "    Nodo* nuevo = new Nodo(valor);\n"
        "    nuevo->siguiente = cabeza;\n"
        "    cabeza = nuevo;\n"
        "}\n"
        "\n"
        "void insertarAlFinal(Nodo*& cabeza, " + T + " valor) {\n"
        "    Nodo* nuevo = new Nodo(valor);\n"
        "    if (!cabeza) { cabeza = nuevo; return; }\n"
        "    Nodo* actual = cabeza;\n"
        "    while (actual->siguiente) actual = actual->siguiente;\n"
        "    actual->siguiente = nuevo;\n"
        "}\n"
        "\n"
        "void imprimir(Nodo* cabeza) {\n"
        "    cout << \"[HEAD] \";\n"
        "    while (cabeza) {\n"
        "        cout << \"-> (\" << cabeza->dato << \") \";\n"
        "        cabeza = cabeza->siguiente;\n"
        "    }\n"
        "    cout << \"-> [NULL]\\n\";\n"
        "}\n"
        "\n"
        "int contar(Nodo* cabeza) {\n"
        "    int c = 0; while (cabeza) { c++; cabeza = cabeza->siguiente; }\n"
        "    return c;\n"
        "}\n"
        "\n"
        + T + " obtenerTail(Nodo* cabeza) {\n"
        "    if (!cabeza) return " + T + "();\n"
        "    while (cabeza->siguiente) cabeza = cabeza->siguiente;\n"
        "    return cabeza->dato;\n"
        "}\n"
        "\n"
        "bool buscar(Nodo* cabeza, " + T + " valor, int& pasos) {\n"
        "    while (cabeza) {\n"
        "        pasos++;\n"
        "        if (cabeza->dato == valor) return true;\n"
        "        cabeza = cabeza->siguiente;\n"
        "    }\n"
        "    return false;\n"
        "}\n"
        "\n"
        "void eliminar(Nodo*& cabeza, " + T + " valor) {\n"
        "    if (!cabeza) return;\n"
        "    if (cabeza->dato == valor) {\n"
        "        Nodo* tmp = cabeza;\n"
        "        cabeza = cabeza->siguiente;\n"
        "        delete tmp;\n"
        "        return;\n"
        "    }\n"
        "    Nodo* actual = cabeza;\n"
        "    while (actual->siguiente && actual->siguiente->dato != valor) actual = actual->siguiente;\n"
        "    if (actual->siguiente) {\n"
        "        Nodo* tmp = actual->siguiente;\n"
        "        actual->siguiente = tmp->siguiente;\n"
        "        delete tmp;\n"
        "    }\n"
        "}\n"
        "\n"
        "void mover(Nodo*& cabeza, " + T + " valor, int nuevaPos) {\n"
        "    if (!cabeza) return;\n"
        "    Nodo* extraido = nullptr;\n"
        "    if (cabeza->dato == valor) {\n"
        "        extraido = cabeza;\n"
        "        cabeza = cabeza->siguiente;\n"
        "    } else {\n"
        "        Nodo* act = cabeza;\n"
        "        while (act->siguiente && act->siguiente->dato != valor) act = act->siguiente;\n"
        "        if (act->siguiente) {\n"
        "            extraido = act->siguiente;\n"
        "            act->siguiente = extraido->siguiente;\n"
        "        }\n"
        "    }\n"
        "    if (!extraido) {\n"
        "        cout << \"[X] Valor no encontrado para mover.\\n\";\n"
        "        return;\n"
        "    }\n"
        "    if (nuevaPos <= 1 || !cabeza) {\n"
        "        extraido->siguiente = cabeza;\n"
        "        cabeza = extraido;\n"
        "        return;\n"
        "    }\n"
        "    Nodo* act = cabeza;\n"
        "    for (int i = 1; i < nuevaPos - 1 && act->siguiente; i++) act = act->siguiente;\n"
        "    extraido->siguiente = act->siguiente;\n"
        "    act->siguiente = extraido;\n"
        "    cout << \"[+] Nodo movido a la posicion \" << nuevaPos << \".\\n\";\n"
        "}\n"
        "\n"
        "void liberar(Nodo*& cabeza) {\n"
        "    while (cabeza) {\n"
        "        Nodo* tmp = cabeza;\n"
        "        cabeza = cabeza->siguiente;\n"
        "        delete tmp;\n"
        "    }\n"
        "}\n"
        "\n";

    // Main
    codigo +=
        "int main() {\n"
        "    Nodo* lista = nullptr;\n"
        "    " + T + " val;\n"
        "\n"
        "    cout << \"--- Iniciando modo de captura manual ---\" << endl;\n"
        "    for (int i = 1; i <= " + tamVal + "; i++) {\n"
        "        cout << \"  Elemento [\" << i << \"] de tipo " + T + ": \";\n"
        + cinRead + "\n"
        "        insertarAlFinal(lista, val);\n"
        "    }\n"
        "\n"
        "    while (true) {\n"
        "        cout << \"\\nPresione ENTER para continuar...\";\n"
        "        cin.clear();\n"
        "        cin.ignore(10000, '\\n');\n"
        "        cin.get();\n"
        "        system(\"cls\");\n"
        "        \n"
        "        cout << \"\\n=== MENU INTERACTIVO: LISTA ENLAZADA ===\\n\";\n"
        "        cout << \"1. Mostrar Lista y Reporte Tecnico\\n\";\n"
        "        cout << \"2. Buscar Valor\\n\";\n"
        "        cout << \"3. Agregar Valor\\n\";\n"
        "        cout << \"4. Eliminar Valor\\n\";\n"
        "        cout << \"5. Mover Nodo de Posicion\\n\";\n"
        "        cout << \"6. Salir\\n\";\n"
        "        cout << \"Elige una opcion: \";\n"
        "        int opcion;\n"
        "        if (!(cin >> opcion)) {\n"
        "            cin.clear(); cin.ignore(10000, '\\n');\n"
        "            continue;\n"
        "        }\n"
        "\n"
        "        if (opcion == 6) break;\n"
        "\n"
        "        switch(opcion) {\n"
        "            case 1: {\n"
        "                cout << \"\\nLista generada: \";\n"
        "                imprimir(lista);\n"
        "                cout << \"\\n--- REPORTE TECNICO DE LA LISTA ---\\n\";\n"
        "                if (lista) {\n"
        "                    int total = contar(lista);\n"
        "                    cout << \"[+] Tamano Total: \" << total << \" nodos\\n\";\n"
        "                    cout << \"[+] HEAD (Inicio): \" << lista->dato << \"\\n\";\n"
        "                    cout << \"[+] TAIL (Fin): \" << obtenerTail(lista) << \"\\n\";\n"
        "                    cout << \"[+] Memoria Dinamica Total: \" << (total * sizeof(Nodo)) << \" bytes\\n\";\n"
        "                } else {\n"
        "                    cout << \"[!] La lista esta vacia.\\n\";\n"
        "                }\n"
        "                break;\n"
        "            }\n"
        "            case 2: {\n"
        "                cout << \"\\nValor a buscar: \";\n"
        + cinRead + "\n"
        "                int pasos = 0;\n"
        "                if (buscar(lista, val, pasos)) {\n"
        "                    cout << \"[+] ¡Encontrado en \" << pasos << \" saltos lineales!\\n\";\n"
        "                } else {\n"
        "                    cout << \"[X] No encontrado tras recorrer toda la lista (explorados \" << pasos << \" nodos).\\n\";\n"
        "                }\n"
        "                break;\n"
        "            }\n"
        "            case 3: {\n"
        "                cout << \"\\nNuevo valor a insertar (al final): \";\n"
        + cinRead + "\n"
        "                insertarAlFinal(lista, val);\n"
        "                cout << \"[+] Valor agregado.\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 4: {\n"
        "                cout << \"\\nValor a eliminar (primera coincidencia): \";\n"
        + cinRead + "\n"
        "                eliminar(lista, val);\n"
        "                cout << \"[-] Operacion de borrado ejecutada.\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 5: {\n"
        "                cout << \"\\nValor del nodo a mover: \";\n"
        + cinRead + "\n"
        "                cout << \"Nueva posicion (1-based): \";\n"
        "                int pos;\n"
        "                cin >> pos;\n"
        "                mover(lista, val, pos);\n"
        "                break;\n"
        "            }\n"
        "            default:\n"
        "                cout << \"[!] Opcion invalida.\\n\";\n"
        "        }\n"
        "    }\n"
        "\n"
        "    liberar(lista);\n"
        "    cout << \"\\nMemoria liberada. Saliendo...\" << endl;\n"
        "    return 0;\n"
        "}\n";

    codigo += "\n[[FIN_DEL_BLOQUE_DSA]]\n";

    imprimirLento(codigo);

    std::cout << UI::RESET;
    UI::separador();
    std::cout << UI::AMARILLO << UI::BOLD << "  Complejidad : " << UI::RESET
              << UI::AMARILLO << complejidad() << "\n";
    std::cout << "  Tipo elegido: " << T
              << (T == "string" ? "  - lista de cadenas\n"
                : T == "float"  ? "  - lista de decimales\n"
                                : "  - lista de enteros\n");
    std::cout << UI::RESET;
    UI::separador();
}

void ClaseListaEnlazada::insertarAlFrente(int) {}
void ClaseListaEnlazada::insertarAlFinal(int)  {}
bool ClaseListaEnlazada::eliminar(int)         { return false; }
void ClaseListaEnlazada::imprimir()      const {}
