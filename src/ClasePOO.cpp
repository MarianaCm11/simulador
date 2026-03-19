/**
 * @file ClasePOO.cpp
 * @brief Code generator — OOP hierarchy dynamically themed by `sujeto`.
 *
 * sujeto=""           -> classic Figura/Circulo/Rectangulo
 * sujeto="Pokemon"    -> Pokemon/Ralts/Lucario with atacar()/habilidad()
 * sujeto="Animal"     -> Animal/Perro/Aguila with moverse()/comer()
 * sujeto="Vehiculo"   -> Vehiculo/Auto/Moto with acelerar()/frenar()
 * sujeto="Persona"    -> Persona/Estudiante/Profesor with hablar()/aprender()
 * sujeto=<other>      -> Sujeto/SujetoTipo1/SujetoTipo2 with mostrarInfo()/ejecutarAccion()
 */

#include "../include/ClasePOO.h"
#include "../include/Colores.h"
#include "../include/Utils.h"
#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>

std::string ClasePOO::nombre()      const { return "PRINCIPIOS DE POO"; }
std::string ClasePOO::complejidad() const { return "No aplica — patron estructural de diseno"; }

// ─── Theme resolution ─────────────────────────────────────────────────────────

struct Tema {
    std::string base;       ///< Base class name
    std::string der1;       ///< First derived class
    std::string der2;       ///< Second derived class
    std::string metodo1;    ///< First virtual method name
    std::string metodo2;    ///< Second virtual method name
};

static std::string minusculas(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return s;
}

static std::string capitalizar(std::string s) {
    if (!s.empty()) s[0] = std::toupper(static_cast<unsigned char>(s[0]));
    return s;
}

static Tema resolverTema(const std::string& sujeto) {
    const std::string key = minusculas(sujeto);

    if (key == "pokemon" || key == "pokmon" || key == "pokémon")
        return {"Pokemon",  "Ralts",      "Lucario",   "atacar",    "habilidad"};
    if (key == "animal"  || key == "animales")
        return {"Animal",   "Perro",      "Aguila",    "moverse",   "comer"};
    if (key == "vehiculo"|| key == "vehiculos" || key == "vehículo")
        return {"Vehiculo", "Auto",       "Moto",      "acelerar",  "frenar"};
    if (key == "persona" || key == "personas")
        return {"Persona",  "Estudiante", "Profesor",  "hablar",    "aprender"};
    if (key == "figura"  || key == "figuras" || key.empty())
        return {"Figura",   "Circulo",    "Rectangulo","area",      "perimetro"};

    // Generic fallback: use the sujeto word itself for all names
    const std::string cap = capitalizar(sujeto);
    return {cap, cap + "Tipo1", cap + "Tipo2", "mostrarInfo", "ejecutarAccion"};
}

// ─── Code generation ─────────────────────────────────────────────────────────

void ClasePOO::ejecutar() {
    const Tema t = resolverTema(sujeto);
    const std::string& T = tipo_dato;
    const std::string& N = tamanio;

    UI::separador();
    std::cout << UI::CYAN << UI::BOLD
              << "[ CODIGO GENERADO: " << nombre() << " ]\n" << UI::RESET;
    std::cout << UI::MAGENTA
              << "  Tema     : " << (sujeto.empty() ? "Figura (default)" : sujeto) << "\n"
              << "  Jerarquia: " << t.base << " -> " << t.der1 << " / " << t.der2 << "\n"
              << "  Contexto : " << N << " objeto(s)  |  dimensiones de tipo " << T << "\n"
              << UI::RESET;
    UI::separador();

    std::cout << UI::VERDE;

    // ---- Build generated code block then print with typing effect ------------
    std::string codigo;
    codigo += "// Estructura: Programacion Orientada a Objetos\n";

    codigo +=
        "#include <iostream>\n"
        "#include <vector>\n"
        "#include <memory>\n"
        "\n"
        "class " + t.base + " {\n"
        "public:\n"
        "    virtual " + T + " " + t.metodo1 + "() const = 0;\n"
        "    virtual " + T + " " + t.metodo2 + "() const = 0;\n"
        "    virtual void mostrar() const {\n"
        "        std::cout << \"  " + t.metodo1 + " = \" << " + t.metodo1 + "()\n"
        "                  << \"  " + t.metodo2 + " = \" << " + t.metodo2 + "() << \"\\n\";\n"
        "    }\n"
        "    virtual ~" + t.base + "() = default;\n"
        "};\n"
        "\n"
        "class " + t.der1 + " : public " + t.base + " {\n"
        "    " + T + " m_val1;\n"
        "public:\n"
        "    explicit " + t.der1 + "(" + T + " v) : m_val1(v) {}\n"
        "    " + T + " " + t.metodo1 + "() const override { return m_val1 * 2; }\n"
        "    " + T + " " + t.metodo2 + "() const override { return m_val1 + 10; }\n"
        "    void mostrar() const override {\n"
        "        std::cout << \"  [" + t.der1 + "]\";\n"
        "        " + t.base + "::mostrar();\n"
        "    }\n"
        "};\n"
        "\n"
        "class " + t.der2 + " : public " + t.base + " {\n"
        "    " + T + " m_val1;\n"
        "    " + T + " m_val2;\n"
        "public:\n"
        "    " + t.der2 + "(" + T + " a, " + T + " b) : m_val1(a), m_val2(b) {}\n"
        "    " + T + " " + t.metodo1 + "() const override { return m_val1 * m_val2; }\n"
        "    " + T + " " + t.metodo2 + "() const override { return 2 * (m_val1 + m_val2); }\n"
        "    void mostrar() const override {\n"
        "        std::cout << \"  [" + t.der2 + "]\";\n"
        "        " + t.base + "::mostrar();\n"
        "    }\n"
        "};\n"
        "\n"
        "int main() {\n"
        "    std::vector<std::unique_ptr<" + t.base + ">> objetos;\n"
        "    " + T + " v1, v2;\n"
        "    \n"
        "    while (true) {\n"
        "        cout << \"\\nPresione ENTER para continuar...\";\n"
        "        cin.clear(); cin.ignore(10000, '\\n'); cin.get();\n"
        "        system(\"cls\");\n"
        "        cout << \"\\n=== MENU INTERACTIVO: POO POLIMORFICA ===\\n\";\n"
        "        cout << \"1. Mostrar Taller de Objetos (" + t.base + " genericos)\\n\";\n"
        "        cout << \"2. Instanciar un [" + t.der1 + "]\\n\";\n"
        "        cout << \"3. Instanciar un [" + t.der2 + "]\\n\";\n"
        "        cout << \"4. Destruir ultimo objeto\\n\";\n"
        "        cout << \"5. Salir\\n\";\n"
        "        cout << \"Elige una opcion: \";\n"
        "        int op;\n"
        "        if (!(cin >> op)) { cin.clear(); cin.ignore(10000, '\\n'); continue; }\n"
        "\n"
        "        if (op == 5) break;\n"
        "\n"
        "        switch(op) {\n"
        "            case 1: {\n"
        "                cout << \"\\n--- ESTADO GLOBAL (--Polimorfismo en Accion--) ---\\n\";\n"
        "                if (objetos.empty()) cout << \"[!] Taller vacio. Instancia algo primero.\\n\";\n"
        "                for (const auto& obj : objetos) obj->mostrar();\n"
        "                break;\n"
        "            }\n"
        "            case 2: {\n"
        "                cout << \"\\nDame el atributo principal para [" + t.der1 + "]: \";\n"
        "                cin >> v1;\n"
        "                objetos.push_back(std::make_unique<" + t.der1 + ">(v1));\n"
        "                cout << \"[+] Instanciado correctamente.\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 3: {\n"
        "                cout << \"\\nDame los DOS atributos base para [" + t.der2 + "]: \\nValor 1: \";\n"
        "                cin >> v1;\n"
        "                cout << \"Valor 2: \";\n"
        "                cin >> v2;\n"
        "                objetos.push_back(std::make_unique<" + t.der2 + ">(v1, v2));\n"
        "                cout << \"[+] Instanciado correctamente.\\n\";\n"
        "                break;\n"
        "            }\n"
        "            case 4: {\n"
        "                if (!objetos.empty()) {\n"
        "                    objetos.pop_back();\n"
        "                    cout << \"[-] Ultimo objeto destruido.\\n\";\n"
        "                } else cout << \"[!] No hay objetos que destruir.\\n\";\n"
        "                break;\n"
        "            }\n"
        "            default: cout << \"[!] Opcion invalida.\\n\";\n"
        "        }\n"
        "    }\n"
        "    cout << \"\\n[+] Memoria Heap administrada por Smart Pointers (C++14). Saliendo...\\n\";\n"
        "    return 0;\n"
        "}\n";

    codigo += "\n[[FIN_DEL_BLOQUE_DSA]]\n";

    imprimirLento(codigo);

    std::cout << UI::RESET;
    UI::separador();
    std::cout << UI::AMARILLO << UI::BOLD << "  Pilares demostrados:\n" << UI::RESET;
    std::cout << UI::AMARILLO
              << "  [1] Abstraccion   -> " << t.base << " define " << t.metodo1 << "()/"
              << t.metodo2 << "() como pure virtual.\n"
              << "  [2] Encapsulacion -> m_val1/m_val2 de tipo " << T << " son private.\n"
              << "  [3] Herencia      -> " << t.der1 << "/" << t.der2 << " IS-A " << t.base << ".\n"
              << "  [4] Polimorfismo  -> vector<" << t.base << "*> llama al metodo correcto.\n"
              << UI::RESET;
    UI::separador();
}
