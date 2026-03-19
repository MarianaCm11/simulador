# 🧠 DSA AI Solver: Cerebro de IA + Motor C++

DSA AI Solver es un sistema híbrido que combina la potencia de procesamiento de lenguaje natural (NLP) con la eficiencia de ejecución de C++. El objetivo es permitir que un usuario describa un problema de programación en lenguaje común y que una red neuronal identifique y ejecute automáticamente la estructura de datos o el algoritmo óptimo.

---

## 🚀 Características Principales

- **Interfaz Inteligente:** Implementada en Python 3.12 utilizando TensorFlow para la clasificación de problemas mediante una red neuronal densa.
- **Motor de Alto Rendimiento:** Un núcleo en C++17 que utiliza el patrón de diseño Factory y polimorfismo para ejecutar algoritmos con gestión eficiente de memoria.
- **Estética Cyber-Terminal:** Interfaz de usuario enriquecida con códigos de colores ANSI, arte ASCII y efectos de máquina de escribir para una experiencia inmersiva.

### 🌟 Nuevas Funcionalidades (v1.0)
- **Pure Hacker Mode:** Simulación de tecleo interactivo con inyección de código en tiempo real dentro del IDE del usuario.
- **Suite de Apps CRUD:** Todos los algoritmos estructurales (BST, Listas Enlazadas, Sorts, Hanoi, Recursión) generan automáticamente un menú interactivo robusto que permite realizar operaciones dinámicas (*Mostrar, Buscar, Agregar, Eliminar, Ejecutar*).
- **Reportes Técnicos:** Cada estructura incluye autodiagnóstico. Visualización 2D de árboles, reportes automáticos de altura y tamaño global dinámico, y contadores interactivos de pasos de búsqueda (comparativa empírica de $O(n)$ vs $O(\log n)$).

---

## 🛠️ Requisitos Técnicos y del Sistema

El desarrollo, las pruebas de rendimiento y la ejecución del "Hacker Mode" se realizaron en un entorno optimizado para hardware de alto rendimiento, como la arquitectura **AMD Ryzen 5**.

| Componente     | Detalle                                                                  |
| -------------- | ------------------------------------------------------------------------ |
| **Compilador** | MinGW-w64 (GCC 13.2+)                                                    |
| **Python**     | Versión 3.12 (requerida para TensorFlow y librerías del Hacker Mode)     |
| **Librerías**  | `tensorflow`, `numpy`, `pandas`, `scikit-learn`                          |
| **Hacker Mode**| `pyautogui`, `keyboard`, `pyperclip` (Requeridos para macro interactiva) |

---

## 📂 Estructura del Proyecto

```
DSA_IA_Solver/
├── include/           # Cabeceras C++ (.h)
├── src/               # Implementación de algoritmos (.cpp)
├── model/             # Inteligencia Artificial
│   ├── modelo_ia_algoritmos.h5
│   ├── tokenizer.json
│   └── interfaz_ia.py # Puente Python-C++
├── dataset.csv    # Datos de entrenamiento
└── dsa_solver.exe     # Motor compilado
```

---

## 🧠 Algoritmos Implementados

El sistema es capaz de resolver y demostrar los siguientes módulos:

| Categoría       | Algoritmo               | Concepto Clave           |
|-----------------|-------------------------|--------------------------|
| Recursión       | Torres de Hanoi         | Divide y vencerás        |
| Ordenamiento    | Quick Sort / Merge Sort | Eficiencia $O(n \log n)$ |
| Estructuras     | BST / Linked List       | Manejo de punteros       |
| Lógica Lineal   | Stack / Queue           | Comportamiento LIFO/FIFO |
| POO             | Pilares de POO          | Herencia y Polimorfismo  |

---

## 🛠️ Guía de Instalación Paso a Paso

Si estás configurando este proyecto en una computadora nueva, sigue este orden **estrictamente** para garantizar la compatibilidad entre el motor de C++ y la IA.

---

### 1. Instalación de C++ (MinGW-w64)

Para compilar el motor de alto rendimiento en Windows, utilizamos **MSYS2**.

1. **Descarga:** Ve a [msys2.org](https://www.msys2.org) y descarga el instalador.
2. **Instalación:** Ejecuta el instalador y mantén la ruta por defecto (`C:\msys64`).
3. **Configuración del compilador:** Abre la terminal **MSYS2 UCRT64** y ejecuta:

```bash
pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain
```

> Presiona **Enter** para instalar todo cuando te lo pida.

4. **Variables de Entorno (PATH):**
   - Busca **"Variables de entorno"** en el inicio de Windows.
   - En *Variables del sistema*, edita la variable `Path`.
   - Agrega una nueva línea con la ruta: `C:\msys64\ucrt64\bin`

---

### 2. Instalación de Python (Versión Específica)

> [!IMPORTANT]
> Para que TensorFlow funcione correctamente, se requiere **Python 3.12**. Versiones más nuevas como la 3.14 aún no son compatibles con todas las librerías de IA.

1. **Descarga:** Ve a [python.org](https://www.python.org/downloads/) y busca el instalador de **Python 3.12.x**.
2. **Instalación crucial:** Al ejecutar el instalador, **DEBES marcar** la casilla que dice `"Add Python to PATH"` antes de dar clic en *"Install Now"*.

---

### 3. Instalación de Librerías de Inteligencia Artificial

Una vez instalado Python, abre una terminal de **PowerShell** y ejecuta:

```powershell
py -3.12 -m pip install pandas numpy tensorflow scikit-learn
```

---

### 4. Compilación del Proyecto

Con las herramientas listas, sitúate en la carpeta raíz del proyecto y genera el ejecutable:

```powershell
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o dsa_solver
```

---

## 🚀 Cómo Ejecutar el Sistema

1. Asegúrate de que los archivos `modelo_ia_algoritmos.h5` y `tokenizer.json` estén dentro de la carpeta `model/`.
2. Desde la terminal, entra a la carpeta del modelo:

```powershell
cd model
```

3. Inicia la interfaz inteligente:

```powershell
py -3.12 interfaz_ia.py
```

---

## 🏗️ Arquitectura y Flujo de Datos

El sistema opera bajo un modelo de **Inferencia y Ejecución Separada**, donde cada lenguaje cumple un rol especializado:

```
Entrada del Usuario (texto)
        │
        ▼
┌──────────────────────────────┐
│   Capa de Inteligencia       │  ← Python 3.12 + TensorFlow
│  Tokenización → Inferencia   │
│  Salida: etiqueta + confianza│
└───────────┬──────────────────┘
            │  subprocess(etiqueta)
            ▼
┌──────────────────────────────┐
│  Puente de Comunicación      │  ← argv[1] como argumento CLI
│  Python → dsa_solver.exe     │
└───────────┬──────────────────┘
            │
            ▼
┌───────────────────────────┐
│   Capa de Ejecución       │  ← C++17
│  Factory Pattern          │
│  + Polimorfismo           │
└───────────────────────────┘
```

| Capa             | Tecnología            | Responsabilidad                                                                 |
|------------------|-----------------------|---------------------------------------------------------------------------------|
| **Inteligencia** | Python + TensorFlow   | Tokenización, inferencia y clasificación del problema                           |
| **Puente**       | `subprocess` / `argv` | Pasar la etiqueta detectada como argumento de línea de comandos                 |
| **Ejecución**    | C++17                 | Factory Pattern para despachar el algoritmo vía polimorfismo                    |

---

## 🔍 Solución de Errores Comunes

| Error                 | Causa Probable                                          | Solución                                                          |
|-----------------------|---------------------------------------------------------|-------------------------------------------------------------------|
| `ModuleNotFoundError` | Faltan librerías en Python                              | Ejecutar `pip install` con las librerías mencionadas en el paso 3 |
| `g++ no se reconoce`  | MinGW no está en las variables de entorno               | Revisar el **paso 1** de la guía de instalación (PATH)            |
| `TensorFlow Error`    | Versión de Python incompatible (ej. 3.14)               | Reinstalar **Python 3.12**                                        |
| `Permission Denied`   | El terminal no tiene permisos para ejecutar el `.exe`   | Ejecutar el terminal como **Administrador**                       |

---

## 💡 Lecciones Aprendidas

Durante el desarrollo se superaron varios retos técnicos clave:

- **Compatibilidad de Versiones:** Se identificó que TensorFlow requiere una versión de Python madura (3.12), lo que obligó a gestionar múltiples entornos de ejecución en el sistema.
- **Enlace de Compilación:** Se optimizó el uso de archivos de cabecera (`.h`) y fuentes (`.cpp`) para permitir una compilación modular y escalable con MinGW-w64.
- **Sesgo del Dataset:** Se refinó el dataset de entrenamiento para evitar confusiones entre estructuras similares como Pilas y Colas, mejorando la precisión de la red neuronal del **60% al 95%**.

### 📓 Bitácora de Troubleshooting (v1.0 Hacker Mode)
- **Conflicto de Layout:** Error de inyección con caracteres especiales al simular pulsaciones en teclados ISO en español. 
  - *Solución:* Inyección híbrida delegando los símbolos estrictos de C++ a `pyperclip`.
- **El Efecto Escalera:** El auto-indent inteligente de VS Code rompía el formato del código al inyectar llaves. 
  - *Solución:* Implementación de comando *Doble Home* intercalado de manera asíncrona post-Enter.
- **Pérdida de Paquetes (Letras Comidas):** Desincronización y colisión del portapapeles de Windows al intentar copiar y pegar demasiados tokens simultáneamente. 
  - *Solución:* Modulación del Input con un delay de sincronización de 15ms en hooks y re-estructuración para escritura directa exclusiva de caracteres alfanuméricos.
- **Corte Prematuro (Slicing Error):** El parser de Python mutilaba los programas complejos debido a interpretaciones erróneas de los guiones (`-`) o comentarios del generador C++. 
  - *Solución:* Diseño de un marcador hermético a nivel de backend `[[FIN_DEL_BLOQUE_DSA]]` que instruye a PyAutoGUI cuándo se ha transferido eficientemente toda la carga.

---

## 📄 Licencia

Este proyecto está bajo la **Licencia MIT**.

Copyright (c) 2026
San Juan del Río, Querétaro, México

Por la presente se otorga permiso, sin cargo, a cualquier persona que obtenga una copia de este software y los archivos de documentación asociados (el "Software"), para tratar el Software sin restricción, incluidos, entre otros, los derechos de uso, copia, modificación, fusión, publicación, distribución, sublicencia y/o venta de copias del Software, sujeto a las siguientes condiciones:

1. El aviso de copyright anterior y este aviso de permiso se incluirán en todas las copias o partes sustanciales del Software.

2. **EL SOFTWARE SE PROPORCIONA "TAL CUAL", SIN GARANTÍA DE NINGÚN TIPO**, EXPRESA O IMPLÍCITA, INCLUYENDO PERO NO LIMITADO A GARANTÍAS DE COMERCIALIZACIÓN, IDONEIDAD PARA UN PROPÓSITO PARTICULAR Y NO INFRACCIÓN. EN NINGÚN CASO LOS AUTORES O TITULARES DEL COPYRIGHT SERÁN RESPONSABLES DE NINGUNA RECLAMACIÓN, DAÑOS U OTRA RESPONSABILIDAD, YA SEA EN UNA ACCIÓN DE CONTRATO, AGRAVIO O DE OTRO MODO, QUE SURJA DE, FUERA DE O EN CONEXIÓN CON EL SOFTWARE O EL USO U OTROS TRATOS EN EL SOFTWARE.