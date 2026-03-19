/**
 * @file ClaseMergeSort.cpp
 * @brief Code generator — complete, compilable Merge Sort program.
 */

#include "../include/ClaseMergeSort.h"
#include "../include/Colores.h"
#include "../include/Utils.h"
#include <iostream>
#include <algorithm>
#include <cctype>

ClaseMergeSort::ClaseMergeSort(std::vector<int> datos)
    : m_datos(std::move(datos)) {}

std::string ClaseMergeSort::nombre()      const { return "MERGE SORT"; }
std::string ClaseMergeSort::complejidad() const {
    return "O(n log n) todos los casos  |  O(n) espacio auxiliar";
}

void ClaseMergeSort::ejecutar() {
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
              << "  Contexto : " << N << " elemento(s) de tipo " << T << "\n" << UI::RESET;
    UI::separador();

    std::cout << UI::VERDE;

    // ---- Build generated code block then print with typing effect ------------
    std::string codigo;
    codigo += "// Estructura: Merge Sort (Arreglo Dinamico)\n";

    codigo +=
        "#include <iostream>\n"
        "#include <vector>\n"
        + inclStr +
        "using namespace std;\n"
        "\n"
        "void merge(vector<" + T + ">& arr, int izq, int mid, int der) {\n"
        "    vector<" + T + "> L(arr.begin() + izq, arr.begin() + mid + 1);\n"
        "    vector<" + T + "> R(arr.begin() + mid + 1, arr.begin() + der + 1);\n"
        "    int i = 0, j = 0, k = izq;\n"
        "    while (i < (int)L.size() && j < (int)R.size())\n"
        "        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];\n"
        "    while (i < (int)L.size()) arr[k++] = L[i++];\n"
        "    while (j < (int)R.size()) arr[k++] = R[j++];\n"
        "}\n"
        "\n"
        "void mergeSort(vector<" + T + ">& arr, int izq, int der) {\n"
        "    if (izq >= der) return;                // Caso base\n"
        "    int mid = izq + (der - izq) / 2;\n"
        "    mergeSort(arr, izq, mid);\n"
        "    mergeSort(arr, mid + 1, der);\n"
        "    merge(arr, izq, mid, der);\n"
        "}\n"
        "\n"
        "void mostrar(const vector<" + T + ">& arr) {\n"
        "    cout << \"[ \";\n"
        "    for (const auto& v : arr) cout << v << \" \";\n"
        "    cout << \"]\\n\";\n"
        "}\n"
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
        "    vector<" + T + "> lista;\n"
        "    " + T + " val;\n"
        "    cout << \"--- Llenando Arreglo Inicial ---\\n\";\n"
        "    for (int i = 1; i <= " + tamVal + "; i++) {\n"
        "        cout << \"Ingrese dato [\" << i << \"]: \";\n"
        "        cin >> val;\n"
        "        lista.push_back(val);\n"
        "    }\n"
        "\n"
        "    while (true) {\n"
        "        cout << \"\\nPresione ENTER para continuar...\";\n"
        "        cin.clear(); cin.ignore(10000, '\\n'); cin.get();\n"
        "        system(\"cls\");\n"
        "        cout << \"\\n=== MENU INTERACTIVO: MERGE SORT ===\\n\";\n"
        "        cout << \"1. Mostrar Arreglo y Reporte\\n\";\n"
        "        cout << \"2. Buscar Valor (Lineal)\\n\";\n"
        "        cout << \"3. Agregar Valor Al Final\\n\";\n"
        "        cout << \"4. Eliminar Valor\\n\";\n"
        "        cout << \"5. EJECUTAR MERGE SORT (O(n log n))\\n\";\n"
        "        cout << \"6. Salir\\n\";\n"
        "        cout << \"Elige una opcion: \";\n"
        "        int op;\n"
        "        if (!(cin >> op)) { cin.clear(); cin.ignore(10000, '\\n'); continue; }\n"
        "\n"
        "        if (op == 6) break;\n"
        "\n"
        "        switch (op) {\n"
        "            case 1: {\n"
        "                cout << \"\\nEstado del Arreglo:\\n\";\n"
        "                mostrar(lista);\n"
        "                cout << \"\\n--- REPORTE TECNICO ---\\n\";\n"
        "                cout << \"[+] Elementos: \" << lista.size() << \"\\n\";\n"
        "                cout << \"[+] Memoria Heap: \" << (lista.capacity() * sizeof(" + T + ")) << \" bytes\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 2: {\n"
        "                cout << \"\\nValor a buscar: \";\n"
        "                string entrada; cin >> entrada;\n"
        + convStr +
        "                int pasos = 0; bool enc = false;\n"
        "                for(size_t i = 0; i < lista.size(); i++) {\n"
        "                    pasos++;\n"
        "                    if(lista[i] == " + argBuscado + ") { cout << \"[✔] Encontrado en el indice \" << i << \" (saltos: \" << pasos << \")\\n\"; enc = true; break; }\n"
        "                }\n"
        "                if(!enc) cout << \"[X] No existe (explorados \" << pasos << \" elementos).\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 3: {\n"
        "                cout << \"\\nNuevo valor: \";\n"
        "                cin >> val; lista.push_back(val);\n"
        "                cout << \"[+] Agregado.\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 4: {\n"
        "                cout << \"\\nValor a eliminar: \";\n"
        "                cin >> val;\n"
        "                bool borrado = false;\n"
        "                for(auto it = lista.begin(); it != lista.end(); ++it) {\n"
        "                    if(*it == val) { lista.erase(it); borrado = true; break; }\n"
        "                }\n"
        "                if(borrado) cout << \"[-] Elemento eliminado.\\n\";\n"
        "                else cout << \"[X] El elemento no existia.\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 5: {\n"
        "                if(lista.empty()) { cout << \"[!] Arreglo vacio.\\n\"; break; }\n"
        "                cout << \"\\n[+] Ordenando por Division y Conquista...\\n\";\n"
        "                mergeSort(lista, 0, lista.size() - 1);\n"
        "                cout << \"[✔] Arreglo ordenado exitosamente:\\n\";\n"
        "                mostrar(lista);\n"
        "                break;\n"
        "            }\n"
        "            default: cout << \"[!] Opcion invalida.\\n\";\n"
        "        }\n"
        "    }\n"
        "    \n"
        "    lista.clear();\n"
        "    cout << \"\\n[+] Memoria liberada via std::vector. Saliendo...\\n\";\n"
        "    return 0;\n"
        "}\n";
        
    codigo += "\n[[FIN_DEL_BLOQUE_DSA]]\n";

    imprimirLento(codigo);

    std::cout << UI::RESET;
    UI::separador();
    std::cout << UI::AMARILLO << UI::BOLD << "  Complejidad : " << UI::RESET
              << UI::AMARILLO << complejidad() << "\n";
    std::cout << "  Ventaja    : estable — no altera valores iguales.\n";
    std::cout << "  Tipo elegido: " << T
              << (T == "string" ? "  -> ordenar listas de texto\n"
                : T == "float"  ? "  -> ordenar precios/medidas\n"
                                : "  -> ordenar enteros\n");
    std::cout << UI::RESET;
    UI::separador();
}

void ClaseMergeSort::merge(std::vector<int>&, int, int, int) {}
void ClaseMergeSort::mergeSort(std::vector<int>&, int, int) {}
