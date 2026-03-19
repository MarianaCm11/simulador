/**
 * @file ClasePilayCola.cpp
 * @brief Code generator — complete, compilable Stack and Queue programs.
 */

#include "../include/ClasePilayCola.h"
#include "../include/Colores.h"
#include "../include/Utils.h"
#include <iostream>
#include <algorithm>
#include <cctype>

// ─── ClasePila ────────────────────────────────────────────────────────────────

std::string ClasePila::nombre()      const { return "PILA (STACK  LIFO)"; }
std::string ClasePila::complejidad() const { return "O(1) push/pop  |  O(n) espacio"; }

void ClasePila::ejecutar() {
    const std::string& T = tipo_dato;
    const std::string& N = tamanio;

    bool numerico = !N.empty() &&
        std::all_of(N.begin(), N.end(), [](unsigned char c){ return std::isdigit(c); });
    const std::string tamVal  = numerico ? N : "10";
    const std::string tamComt = numerico ? "" : "  // Ajusta este valor al tamano real\n";
    const std::string inclStr = (T == "string") ? "#include <string>\n" : "";

    UI::separador();
    std::cout << UI::CYAN << UI::BOLD
              << "[ CODIGO GENERADO: " << nombre() << " ]\n" << UI::RESET;
    std::cout << UI::MAGENTA
              << "  Contexto : capacidad " << N << "  |  tipo: " << T << "\n" << UI::RESET;
    UI::separador();

    std::cout << UI::VERDE;

    // ---- Build generated code block then print with typing effect ------------
    std::string codigo;
    codigo += "// Estructura: Pila (Memoria Dinamica)\n";

    codigo +=
        "#include <iostream>\n"
        + inclStr +
        "using namespace std;\n"
        "\n"
        "struct Nodo {\n"
        "    " + T + " dato;\n"
        "    Nodo* siguiente;\n"
        "    Nodo(" + T + " d) : dato(d), siguiente(nullptr) {}\n"
        "};\n"
        "\n"
        "class Pila {\n"
        "    Nodo* tope_nodo = nullptr;\n"
        "    int tam = 0;\n"
        "public:\n"
        "    bool vacia() const { return tope_nodo == nullptr; }\n"
        "    int size() const { return tam; }\n"
        "\n"
        "    void push(const " + T + "& val) {\n"
        "        Nodo* nuevo = new Nodo(val);\n"
        "        nuevo->siguiente = tope_nodo;\n"
        "        tope_nodo = nuevo;\n"
        "        tam++;\n"
        "    }\n"
        "\n"
        "    " + T + " pop() {\n"
        "        if (vacia()) { cout << \"[!] Pila vacia.\\n\"; return " + T + "{}; }\n"
        "        Nodo* tmp = tope_nodo;\n"
        "        " + T + " v = tmp->dato;\n"
        "        tope_nodo = tope_nodo->siguiente;\n"
        "        delete tmp;\n"
        "        tam--;\n"
        "        return v;\n"
        "    }\n"
        "\n"
        "    " + T + " peek() const {\n"
        "        if (vacia()) return " + T + "{};\n"
        "        return tope_nodo->dato;\n"
        "    }\n"
        "\n"
        "    void mostrar() const {\n"
        "        Nodo* act = tope_nodo;\n"
        "        cout << \"[TOPE] -> \";\n"
        "        while (act) {\n"
        "            cout << \"(\" << act->dato << \") -> \";\n"
        "            act = act->siguiente;\n"
        "        }\n"
        "        cout << \"[NULL]\\n\";\n"
        "    }\n"
        "\n"
        "    int buscar(const " + T + "& val) const {\n"
        "        Nodo* act = tope_nodo;\n"
        "        int pasos = 0;\n"
        "        while (act) {\n"
        "            pasos++;\n"
        "            if (act->dato == val) return pasos;\n"
        "            act = act->siguiente;\n"
        "        }\n"
        "        return -1;\n"
        "    }\n"
        "\n"
        "    void liberarMemoria() {\n"
        "        while (!vacia()) pop();\n"
        "    }\n"
        "};\n"
        "\n";
        
    std::string convStr = "";
    std::string argBuscado = "entrada";
    if (T == "int") {
        convStr = "        int valBuscado; try { valBuscado = stoi(entrada); } catch(...) { cout << \"[X] Entrada no valida.\\n\"; continue; }\n";
        argBuscado = "valBuscado";
    } else if (T == "float") {
        convStr = "        float valBuscado; try { valBuscado = stof(entrada); } catch(...) { cout << \"[X] Entrada no valida.\\n\"; continue; }\n";
        argBuscado = "valBuscado";
    }

    codigo +=
        "int main() {\n"
        "    Pila p;\n"
        "    " + T + " val;\n"
        "    cout << \"--- Apilando datos iniciales ---\\n\";\n"
        "    for (int i = 1; i <= " + tamVal + "; i++) {\n"
        "        cout << \"Ingrese valor [\" << i << \"] para apilar: \";\n"
        "        cin >> val;\n"
        "        p.push(val);\n"
        "    }\n"
        "\n"
        "    while (true) {\n"
        "        cout << \"\\nPresione ENTER para continuar...\";\n"
        "        cin.clear(); cin.ignore(10000, '\\n'); cin.get();\n"
        "        system(\"cls\");\n"
        "        cout << \"\\n=== MENU INTERACTIVO: PILA (STACK LIFO) ===\\n\";\n"
        "        cout << \"1. Mostrar Pila y Reporte\\n\";\n"
        "        cout << \"2. Buscar Valor\\n\";\n"
        "        cout << \"3. Agregar Valor (Push)\\n\";\n"
        "        cout << \"4. Eliminar Valor (Pop)\\n\";\n"
        "        cout << \"5. Mover de Posicion\\n\";\n"
        "        cout << \"6. Salir\\n\";\n"
        "        cout << \"Elige una opcion: \";\n"
        "        int op;\n"
        "        if (!(cin >> op)) { cin.clear(); cin.ignore(10000, '\\n'); continue; }\n"
        "\n"
        "        if (op == 6) break;\n"
        "\n"
        "        switch (op) {\n"
        "            case 1: {\n"
        "                cout << \"\\nEstado Actual de la Pila:\\n\";\n"
        "                p.mostrar();\n"
        "                cout << \"\\n--- REPORTE TECNICO ---\\n\";\n"
        "                cout << \"[+] Tamano: \" << p.size() << \" elementos\\n\";\n"
        "                cout << \"[+] Elemento Tope: \" << (p.vacia() ? \"(Vacia)\" : to_string(p.peek())) << \"\\n\";\n"
        "                cout << \"[+] Memoria Heap: \" << (p.size() * sizeof(Nodo)) << \" bytes\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 2: {\n"
        "                cout << \"\\nObjeto a buscar (exploracion LIFO descendente): \";\n"
        "                string entrada; cin >> entrada;\n"
        + convStr +
        "                int res = p.buscar(" + argBuscado + ");\n"
        "                if (res != -1) cout << \"[✔] Encontrado a \" << res << \" nodos de profundidad.\\n\";\n"
        "                else cout << \"[X] Valor no encontrado en la Pila.\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 3: {\n"
        "                cout << \"\\nIngresa el dato a Apilar: \";\n"
        "                cin >> val; p.push(val);\n"
        "                cout << \"[+] Apilado con exito en el TOPE.\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 4: {\n"
        "                if(!p.vacia()) {\n"
        "                    cout << \"[-] Desapilando elemento TOPE: \" << p.pop() << \"\\n\";\n"
        "                } else cout << \"[!] La pila ya esta vacia.\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 5: {\n"
        "                cout << \"\\n[!] ERROR DE FISICA LIFO: No puedes mover un elemento del medio de una pila.\\n\";\n"
        "                cout << \"    Si quieres acceder abajo, debes desapilar todo lo de arriba primero.\\n\";\n"
        "                break;\n"
        "            }\n"
        "            default: cout << \"[!] Opcion invalida.\\n\";\n"
        "        }\n"
        "    }\n"
        "    \n"
        "    p.liberarMemoria();\n"
        "    cout << \"\\n[+] RAM Purificada. Saliendo...\\n\";\n"
        "    return 0;\n"
        "}\n";

    codigo += "\n[[FIN_DEL_BLOQUE_DSA]]\n";

    imprimirLento(codigo);

    std::cout << UI::RESET;
    UI::separador();
    std::cout << UI::AMARILLO << UI::BOLD << "  Complejidad : " << UI::RESET
              << UI::AMARILLO << complejidad() << "\n"
              << "  LIFO: el ultimo en entrar es el primero en salir.\n" << UI::RESET;
    UI::separador();
}

// ─── ClaseCola ────────────────────────────────────────────────────────────────

std::string ClaseCola::nombre()      const { return "COLA  (QUEUE FIFO)"; }
std::string ClaseCola::complejidad() const { return "O(1) encolar/desencolar  |  O(n) espacio"; }

void ClaseCola::ejecutar() {
    const std::string& T = tipo_dato;
    const std::string& N = tamanio;

    bool numerico = !N.empty() &&
        std::all_of(N.begin(), N.end(), [](unsigned char c){ return std::isdigit(c); });
    const std::string tamVal  = numerico ? N : "10";
    const std::string tamComt = numerico ? "" : "  // Ajusta este valor al tamano real\n";
    const std::string inclStr = (T == "string") ? "#include <string>\n" : "";

    UI::separador();
    std::cout << UI::CYAN << UI::BOLD
              << "[ CODIGO GENERADO: " << nombre() << " ]\n" << UI::RESET;
    std::cout << UI::MAGENTA
              << "  Contexto : capacidad " << N << "  |  tipo: " << T << "\n" << UI::RESET;
    UI::separador();

    std::cout << UI::VERDE;

    // ---- Build generated code block then print with typing effect ------------
    std::string codigo;
    codigo += "// Estructura: Cola (Memoria Dinamica)\n";

    codigo +=
        "\n"
        "#include <iostream>\n"
        + inclStr +
        "using namespace std;\n"
        "\n"
        "struct Nodo {\n"
        "    " + T + " dato;\n"
        "    Nodo* siguiente;\n"
        "    Nodo(" + T + " d) : dato(d), siguiente(nullptr) {}\n"
        "};\n"
        "\n"
        "class Cola {\n"
        "    Nodo* frente = nullptr;\n"
        "    Nodo* final = nullptr;\n"
        "    int tam = 0;\n"
        "public:\n"
        "    bool vacia() const { return frente == nullptr; }\n"
        "    int size() const { return tam; }\n"
        "\n"
        "    void encolar(const " + T + "& val) {\n"
        "        Nodo* nuevo = new Nodo(val);\n"
        "        if (vacia()) {\n"
        "            frente = final = nuevo;\n"
        "        } else {\n"
        "            final->siguiente = nuevo;\n"
        "            final = nuevo;\n"
        "        }\n"
        "        tam++;\n"
        "    }\n"
        "\n"
        "    " + T + " desencolar() {\n"
        "        if (vacia()) { cout << \"[!] Cola vacia\\n\"; return " + T + "{}; }\n"
        "        Nodo* tmp = frente;\n"
        "        " + T + " v = tmp->dato;\n"
        "        frente = frente->siguiente;\n"
        "        if (!frente) final = nullptr;\n"
        "        delete tmp;\n"
        "        tam--;\n"
        "        return v;\n"
        "    }\n"
        "    \n"
        "    void mostrar() const {\n"
        "        Nodo* act = frente;\n"
        "        cout << \"[FRENTE] -> \";\n"
        "        while (act) {\n"
        "            cout << \"(\" << act->dato << \") -> \";\n"
        "            act = act->siguiente;\n"
        "        }\n"
        "        cout << \"[FINAL/NULL]\\n\";\n"
        "    }\n"
        "    \n"
        "    " + T + " peekFrente() const {\n"
        "        return vacia() ? " + T + "{} : frente->dato;\n"
        "    }\n"
        "    " + T + " peekFinal() const {\n"
        "        return vacia() ? " + T + "{} : final->dato;\n"
        "    }\n"
        "    \n"
        "    int buscar(const " + T + "& val) const {\n"
        "        Nodo* act = frente;\n"
        "        int pasos = 0;\n"
        "        while (act) {\n"
        "            pasos++;\n"
        "            if (act->dato == val) return pasos;\n"
        "            act = act->siguiente;\n"
        "        }\n"
        "        return -1;\n"
        "    }\n"
        "\n"
        "    void liberarMemoria() {\n"
        "        while (!vacia()) desencolar();\n"
        "    }\n"
        "};\n"
        "\n";
        
    std::string convStr = "";
    std::string argBuscado = "entrada";
    if (T == "int") {
        convStr = "        int valBuscado; try { valBuscado = stoi(entrada); } catch(...) { cout << \"[X] Entrada no valida.\\n\"; continue; }\n";
        argBuscado = "valBuscado";
    } else if (T == "float") {
        convStr = "        float valBuscado; try { valBuscado = stof(entrada); } catch(...) { cout << \"[X] Entrada no valida.\\n\"; continue; }\n";
        argBuscado = "valBuscado";
    }

    codigo +=
        "int main() {\n"
        "    Cola c;\n"
        "    " + T + " val;\n"
        "    cout << \"--- Encolando datos iniciales ---\\n\";\n"
        "    for (int i = 1; i <= " + tamVal + "; i++) {\n"
        "        cout << \"Ingrese dato [\" << i << \"] para encolar: \";\n"
        "        cin >> val;\n"
        "        c.encolar(val);\n"
        "    }\n"
        "\n"
        "    while (true) {\n"
        "        cout << \"\\nPresione ENTER para continuar...\";\n"
        "        cin.clear(); cin.ignore(10000, '\\n'); cin.get();\n"
        "        system(\"cls\");\n"
        "        cout << \"\\n=== MENU INTERACTIVO: COLA (QUEUE FIFO) ===\\n\";\n"
        "        cout << \"1. Mostrar Cola y Reporte\\n\";\n"
        "        cout << \"2. Buscar Valor\\n\";\n"
        "        cout << \"3. Agregar Valor (Encolar)\\n\";\n"
        "        cout << \"4. Eliminar Valor (Desencolar)\\n\";\n"
        "        cout << \"5. Mover de Posicion\\n\";\n"
        "        cout << \"6. Salir\\n\";\n"
        "        cout << \"Elige una opcion: \";\n"
        "        int op;\n"
        "        if (!(cin >> op)) { cin.clear(); cin.ignore(10000, '\\n'); continue; }\n"
        "\n"
        "        if (op == 6) break;\n"
        "\n"
        "        switch (op) {\n"
        "            case 1: {\n"
        "                cout << \"\\nEstado Actual de la Cola:\\n\";\n"
        "                c.mostrar();\n"
        "                cout << \"\\n--- REPORTE TECNICO ---\\n\";\n"
        "                cout << \"[+] Tamano: \" << c.size() << \" elementos\\n\";\n"
        "                cout << \"[+] Elemento Frente: \" << (c.vacia() ? \"(Vacia)\" : to_string(c.peekFrente())) << \"\\n\";\n"
        "                cout << \"[+] Elemento Final: \" << (c.vacia() ? \"(Vacia)\" : to_string(c.peekFinal())) << \"\\n\";\n"
        "                cout << \"[+] Memoria Heap: \" << (c.size() * sizeof(Nodo)) << \" bytes\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 2: {\n"
        "                cout << \"\\nObjeto a buscar (exploracion FIFO lineal): \";\n"
        "                string entrada; cin >> entrada;\n"
        + convStr +
        "                int res = c.buscar(" + argBuscado + ");\n"
        "                if (res != -1) cout << \"[✔] Encontrado a \" << res << \" espacios detras del FRENTE.\\n\";\n"
        "                else cout << \"[X] Valor no encontrado en la Cola.\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 3: {\n"
        "                cout << \"\\nIngresa el dato a Encolar: \";\n"
        "                cin >> val; c.encolar(val);\n"
        "                cout << \"[+] Ingresado al FINAL de la cola con exito.\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 4: {\n"
        "                if(!c.vacia()) {\n"
        "                    cout << \"[-] Desencolando elemento desde el FRENTE: \" << c.desencolar() << \"\\n\";\n"
        "                } else cout << \"[!] La cola ya esta vacia.\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 5: {\n"
        "                cout << \"\\n[!] ERROR ESTRUCTURAL FIFO: No se pueden alterar los turnos.\";\n"
        "                cout << \"\\n    (¡Por favor respeta la cola como en el banco!)\\n\";\n"
        "                break;\n"
        "            }\n"
        "            default: cout << \"[!] Opcion invalida.\\n\";\n"
        "        }\n"
        "    }\n"
        "    \n"
        "    c.liberarMemoria();\n"
        "    cout << \"\\n[+] RAM Purificada. Saliendo...\\n\";\n"
        "    return 0;\n"
        "}\n";

    codigo += "\n[[FIN_DEL_BLOQUE_DSA]]\n";

    imprimirLento(codigo);

    std::cout << UI::RESET;
    UI::separador();
    std::cout << UI::AMARILLO << UI::BOLD << "  Complejidad : " << UI::RESET
              << UI::AMARILLO << complejidad() << "\n"
              << "  FIFO: el primero en entrar es el primero en salir.\n" << UI::RESET;
    UI::separador();
}
