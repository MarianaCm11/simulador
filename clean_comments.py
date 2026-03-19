import os
import re

dsa_dir = r"c:\Personal\Proyectos\Proyectos\DSA_IA_Solver V2\src"

def clean_cpp_generator(filepath, title):
    with open(filepath, 'r', encoding='utf-8') as f:
        content = f.read()

    # Find the section where 'std::string codigo;' is defined and initialized
    # We want to remove all strings that look like "// whatever\n" being appended to codigo.
    # A generated comment is typically: "    // whatever\n" or "// === whatever ===\n"
    # We can use regex to remove any line inside the C++ string literal that starts with // and ends with \n
    # Example: "    // --- Estructura ---\n" -> remove
    # Example: "        // Insertar en arbol\n" -> remove

    # But wait, it's safer to just replace lines matching:  ^\s*"[ \t]*//[^\n]*\\n"\s*\+?\s*$
    # Or replace inside the string literals.
    # Let's just do a regex replace on the entire file content for lines that are just C++ string literal comments.
    
    # Matches:
    # "    // some comment\n"
    # " // another comment\n" 
    # Optional trailing + or <<
    
    # We need to correctly identify generated comments.
    # In these files, they look like this:
    # "    // --- Nodo ---\n"
    # "    // Muestra la lista\n"
    # We can replace: \s*"\s*//[^\n]*\\n"\s*(?:\+)?
    # Wait, the string might be part of a larger concatenation.
    
    # Better approach: parse line by line. If a line contains ONLY a string literal with a comment, drop it.
    lines = content.split('\n')
    new_lines = []
    
    in_codigo_block = False
    
    for line in lines:
        if 'std::string codigo;' in line or 'std::string codigo =' in line:
            in_codigo_block = True
            new_lines.append(line)
            # Add the requested header right after
            new_lines.append(f'    codigo += "// Estructura: {title}\\n";')
            continue
            
        if in_codigo_block and 'imprimirLento(codigo);' in line:
            in_codigo_block = False
            
        if in_codigo_block:
            # Check if line is a C++ string literal containing only a comment
            # e.g.:  "    // Nodo de la lista\n"
            stripped = line.strip()
            if stripped.startswith('"') and '\\n"' in stripped:
                # Extract the inner string
                inner = stripped[1:stripped.rfind('\\n"')]
                if inner.lstrip().startswith('//'):
                    # It's a comment string, skip it
                    # Wait, if it ends with '+', the previous line might need it or the next line.
                    # Usually it's:
                    # codigo += 
                    #    "line1\n"
                    #    "// comment\n"
                    #    "line2\n";
                    # So skipping a line just works.
                    continue
        
        new_lines.append(line)

    with open(filepath, 'w', encoding='utf-8') as f:
        f.write('\n'.join(new_lines))

classes = [
    ("ClaseBST.cpp", "Arbol Binario de Busqueda"),
    ("ClaseHanoi.cpp", "Torres de Hanoi"),
    ("ClaseListaEnlazada.cpp", "Lista Enlazada"),
    ("ClaseMergeSort.cpp", "Merge Sort"),
    ("ClaseOrdenSimple.cpp", "Bubble Sort"),
    ("ClasePOO.cpp", "Programacion Orientada a Objetos"),
    ("ClasePilayCola.cpp", "Pila y Cola"), # Has both, but header can be generic
    ("ClaseQuickSort.cpp", "Quick Sort"),
    ("ClaseRecursion.cpp", "Recursion")
]

for filename, title in classes:
    clean_cpp_generator(os.path.join(dsa_dir, filename), title)

print("C++ generators cleaned.")
