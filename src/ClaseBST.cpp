/**
 * @file ClaseBST.cpp
 * @brief Code generator -- complete, interactive BST program.
 *        Generated main() captures tamano values via cin and shows in-order.
 */

#include "../include/ClaseBST.h"
#include "../include/Colores.h"
#include "../include/Utils.h"
#include <iostream>
#include <algorithm>
#include <cctype>

ClaseBST::ClaseBST()  : m_raiz(nullptr) {}
ClaseBST::~ClaseBST() { liberarArbol(m_raiz); }

std::string ClaseBST::nombre()      const { return "ARBOL BINARIO DE BUSQUEDA (BST)"; }
std::string ClaseBST::complejidad() const {
    return "O(log n) promedio  |  O(n) peor caso (arbol degenerado)";
}

void ClaseBST::ejecutar() {
    const std::string& T = tipo_dato;
    const std::string& N = tamanio;
    // Sujeto: use detected word or generic fallback
    const std::string  S = sujeto.empty() ? "elemento" : sujeto;

    bool numerico = !N.empty() &&
        std::all_of(N.begin(), N.end(), [](unsigned char c){ return std::isdigit(c); });
    const std::string tamVal  = numerico ? N : "5";

    // cin read statement — string uses getline to handle spaces
    const std::string cinRead = (T == "string")
        ? "        getline(cin >> ws, val);  // Acepta espacios"
        : "        cin >> val;";

    UI::separador();
    std::cout << UI::CYAN << UI::BOLD
              << "[ CODIGO GENERADO: " << nombre() << " ]\n" << UI::RESET;
    std::cout << UI::MAGENTA
              << "  Contexto : " << tamVal << " nodo(s)  |  tipo de valor: " << T << "\n"
              << UI::RESET;
    UI::separador();

    std::cout << UI::VERDE;

    // ---- Build generated code block then print with typing effect ------------
    std::string codigo;
    codigo += "// Estructura: Arbol Binario de Busqueda\n";

    // Includes
    codigo +=
        "#include <iostream>\n"
        "#include <algorithm>\n"
        "#include <string>\n"
        "using namespace std;\n"
        "\n";

    // Node struct
    codigo +=
        "struct Nodo {\n"
        "    " + T + " dato;\n"
        "    Nodo* izquierdo;\n"
        "    Nodo* derecho;\n"
        "    Nodo(" + T + " d) : dato(d), izquierdo(nullptr), derecho(nullptr) {}\n"
        "};\n"
        "\n";

    // Recursive functions
    codigo +=
        "void insertar(Nodo*& raiz, " + T + " valor) {\n"
        "    if (!raiz) { raiz = new Nodo(valor); return; }\n"
        "    if (valor < raiz->dato)      insertar(raiz->izquierdo, valor);\n"
        "    else if (valor > raiz->dato) insertar(raiz->derecho,   valor);\n"
        "}\n"
        "\n"
        "Nodo* encontrarMinimoNodo(Nodo* nodo) {\n"
        "    while (nodo && nodo->izquierdo) nodo = nodo->izquierdo;\n"
        "    return nodo;\n"
        "}\n"
        "\n"
        "void eliminar(Nodo*& raiz, " + T + " valor) {\n"
        "    if (!raiz) return;\n"
        "    if (valor < raiz->dato) eliminar(raiz->izquierdo, valor);\n"
        "    else if (valor > raiz->dato) eliminar(raiz->derecho, valor);\n"
        "    else {\n"
        "        if (!raiz->izquierdo) {\n"
        "            Nodo* temp = raiz->derecho;\n"
        "            delete raiz;\n"
        "            raiz = temp;\n"
        "        } else if (!raiz->derecho) {\n"
        "            Nodo* temp = raiz->izquierdo;\n"
        "            delete raiz;\n"
        "            raiz = temp;\n"
        "        } else {\n"
        "            Nodo* temp = encontrarMinimoNodo(raiz->derecho);\n"
        "            raiz->dato = temp->dato;\n"
        "            eliminar(raiz->derecho, temp->dato);\n"
        "        }\n"
        "    }\n"
        "}\n"
        "\n"
        "bool buscar(Nodo* raiz, " + T + " valor, int& pasos) {\n"
        "    if (!raiz) return false;\n"
        "    pasos++;\n"
        "    if (valor == raiz->dato) return true;\n"
        "    if (valor < raiz->dato)  return buscar(raiz->izquierdo, valor, pasos);\n"
        "    return buscar(raiz->derecho, valor, pasos);\n"
        "}\n"
        "\n"
        "void imprimirInOrder(Nodo* raiz) {\n"
        "    if (!raiz) return;\n"
        "    imprimirInOrder(raiz->izquierdo);\n"
        "    cout << raiz->dato << \" \";\n"
        "    imprimirInOrder(raiz->derecho);\n"
        "}\n"
        "\n"
        "void imprimir2D(Nodo* raiz, int espacio = 0) {\n"
        "    if (!raiz) return;\n"
        "    espacio += 10;\n"
        "    imprimir2D(raiz->derecho, espacio);\n"
        "    cout << endl;\n"
        "    for (int i = 10; i < espacio; i++) cout << \" \";\n"
        "    cout << raiz->dato << \"\\n\";\n"
        "    imprimir2D(raiz->izquierdo, espacio);\n"
        "}\n"
        "\n"
        "int obtenerAltura(Nodo* raiz) {\n"
        "    if (!raiz) return 0;\n"
        "    return 1 + max(obtenerAltura(raiz->izquierdo), obtenerAltura(raiz->derecho));\n"
        "}\n"
        "\n"
        "int contarNodos(Nodo* raiz) {\n"
        "    if (!raiz) return 0;\n"
        "    return 1 + contarNodos(raiz->izquierdo) + contarNodos(raiz->derecho);\n"
        "}\n"
        "\n"
        + T + " valorMinimo(Nodo* raiz) {\n"
        "    if (!raiz) return " + T + "();\n"
        "    while (raiz->izquierdo) raiz = raiz->izquierdo;\n"
        "    return raiz->dato;\n"
        "}\n"
        "\n"
        + T + " valorMaximo(Nodo* raiz) {\n"
        "    if (!raiz) return " + T + "();\n"
        "    while (raiz->derecho) raiz = raiz->derecho;\n"
        "    return raiz->dato;\n"
        "}\n"
        "\n"
        "void liberarMemoria(Nodo* raiz) {\n"
        "    if (!raiz) return;\n"
        "    liberarMemoria(raiz->izquierdo);\n"
        "    liberarMemoria(raiz->derecho);\n"
        "    delete raiz;\n"
        "}\n"
        "\n";

    // Interactive main()
    codigo +=
        "int main() {\n"
        "    Nodo* raiz = nullptr;\n"
        "    " + T + " val;\n"
        "\n"
        "    cout << \"--- Capturando datos iniciales (" + S + ") ---\" << endl;\n"
        "    for (int i = 1; i <= " + tamVal + "; i++) {\n"
        "        cout << \"Ingrese el valor [\" << i << \"]: \";\n"
        + cinRead + "\n"
        "        insertar(raiz, val);\n"
        "    }\n"
        "\n"
        "    while (true) {\n"
        "        cout << \"\\nPresione ENTER para continuar...\";\n"
        "        cin.clear();\n"
        "        cin.ignore(10000, '\\n');\n"
        "        cin.get();\n"
        "        system(\"cls\");\n"
        "        \n"
        "        cout << \"\\n=== MENU INTERACTIVO: ARBOL BINARIO DE BUSQUEDA ===\\n\";\n"
        "        cout << \"1. Mostrar Arbol y Reporte Tecnico\\n\";\n"
        "        cout << \"2. Buscar Valor\\n\";\n"
        "        cout << \"3. Agregar Valor\\n\";\n"
        "        cout << \"4. Eliminar Valor\\n\";\n"
        "        cout << \"5. Mover (Re-insertar para mantener orden)\\n\";\n"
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
        "                cout << \"\\nEstructura visual del Arbol (rotado 90 grados):\\n\";\n"
        "                imprimir2D(raiz);\n"
        "                cout << \"\\n--- REPORTE TECNICO DEL ARBOL ---\\n\";\n"
        "                if (raiz) {\n"
        "                    cout << \"[+] Nodo Raiz: \" << raiz->dato << \"\\n\";\n"
        "                    cout << \"[+] Altura Total: \" << obtenerAltura(raiz) << \"\\n\";\n"
        "                    cout << \"[+] Total de Nodos: \" << contarNodos(raiz) << \"\\n\";\n"
        "                    cout << \"[+] Valor Minimo: \" << valorMinimo(raiz) << \"\\n\";\n"
        "                    cout << \"[+] Valor Maximo: \" << valorMaximo(raiz) << \"\\n\";\n"
        "                } else {\n"
        "                    cout << \"[!] El arbol esta vacio.\\n\";\n"
        "                }\n"
        "                break;\n"
        "            }\n"
        "            case 2: {\n"
        "                cout << \"\\nValor a buscar: \";\n"
        + cinRead + "\n"
        "                int pasos = 0;\n"
        "                if (buscar(raiz, val, pasos)) {\n"
        "                    cout << \"[✔] ¡Encontrado en \" << pasos << \" pasos!\\n\";\n"
        "                } else {\n"
        "                    cout << \"[X] No existe (explorados \" << pasos << \" niveles).\\n\";\n"
        "                }\n"
        "                break;\n"
        "            }\n"
        "            case 3: {\n"
        "                cout << \"\\nNuevo valor a insertar: \";\n"
        + cinRead + "\n"
        "                insertar(raiz, val);\n"
        "                cout << \"[+] Valor agregado.\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 4: {\n"
        "                cout << \"\\nValor a eliminar: \";\n"
        + cinRead + "\n"
        "                eliminar(raiz, val);\n"
        "                cout << \"[-] Operacion de borrado ejecutada.\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 5: {\n"
        "                cout << \"\\nValor a mover (eliminar): \";\n"
        + cinRead + "\n"
        "                eliminar(raiz, val);\n"
        "                cout << \"[!] Nodo extraido. Ingrese el nuevo valor a re-insertar: \";\n"
        + cinRead + "\n"
        "                insertar(raiz, val);\n"
        "                cout << \"[+] Arbol balanceo su orden automaticamente con el nuevo valor.\\n\";\n"
        "                break;\n"
        "            }\n"
        "            default:\n"
        "                cout << \"[!] Opcion invalida.\\n\";\n"
        "        }\n"
        "    }\n"
        "\n"
        "    liberarMemoria(raiz);\n"
        "    cout << \"\\nMemoria liberada. Saliendo...\" << endl;\n"
        "    return 0;\n"
        "}\n";

    codigo += "\n[[FIN_DEL_BLOQUE_DSA]]\n";

    imprimirLento(codigo);

    std::cout << UI::RESET;
    UI::separador();
    std::cout << UI::AMARILLO << UI::BOLD << "  Complejidad : " << UI::RESET
              << UI::AMARILLO << complejidad() << "\n";
    std::cout << "  El In-Order de un BST siempre produce la salida ordenada.\n";
    std::cout << "  Tipo elegido: " << T
              << (T == "string" ? "  - BST lexicografico\n"
                : T == "float"  ? "  - BST de decimales\n"
                                : "  - BST de enteros\n");
    std::cout << UI::RESET;
    UI::separador();
}

// Stubs
void     ClaseBST::insertar(int)     {}
bool     ClaseBST::buscar(int) const { return false; }
void     ClaseBST::inOrden()   const {}
NodoBST* ClaseBST::insertarRec(NodoBST* n, int) { return n; }
bool     ClaseBST::buscarRec(const NodoBST*, int) const { return false; }
void     ClaseBST::inOrdenRec(const NodoBST*) const {}
void     ClaseBST::liberarArbol(NodoBST* nodo) {
    if (!nodo) return;
    liberarArbol(nodo->izquierdo);
    liberarArbol(nodo->derecho);
    delete nodo;
}
