import tensorflow as tf
from tensorflow.keras.preprocessing.sequence import pad_sequences
import json
import subprocess
import numpy as np
import os
import re
import unicodedata
import time

# --- PYAUTOGUI / KEYBOARD (opcional — macro interactiva) ---
try:
    import pyautogui
    import keyboard
    import threading
    import pyperclip
    pyautogui.FAILSAFE = True   # Mover raton a esquina superior-izquierda DETIENE la escritura
    MACROS_OK = True
except ImportError:
    MACROS_OK = False

# --- CONFIGURACION DE RUTAS ---
MODEL_PATH    = 'modelo_ia_algoritmos.h5'
TOKENIZER_PATH = 'tokenizer.json'
EXE_PATH      = os.path.join('..', 'dsa_solver.exe')

# --- PALETA DE COLORES (ANSI) ---
CYAN    = '\033[96m'
MAGENTA = '\033[95m'
AZUL    = '\033[94m'
VERDE   = '\033[92m'
AMARILLO = '\033[93m'
ROJO    = '\033[91m'
BOLD    = '\033[1m'
RESET   = '\033[0m'

# ─────────────────────────────────────────────────────────────────────────────
# DETECCION DE CONTEXTO
# ─────────────────────────────────────────────────────────────────────────────

def detectar_contexto(texto):
    """
    Extrae el tamano del problema y el tipo de dato del texto del usuario.

    Reglas:
      - Tamano : primer numero encontrado con regex \\b\\d+\\b
                 Si no hay numero, devuelve "N".
      - Tipo   : "string" si el texto menciona nombres/letras/palabras.
                 "float"  si menciona precios/decimales/flotantes.
                 "int"    en cualquier otro caso (por defecto).

    Returns:
        (tamano: str, tipo_dato: str)
    """
    # 1. Extraer tamano
    numeros = re.findall(r'\b\d+\b', texto)
    tamano  = numeros[0] if numeros else "N"

    # 2. Detectar tipo de dato
    t = texto.lower()
    palabras_string = ['nombre', 'nombres', 'letra', 'letras',
                       'texto', 'cadena', 'cadenas', 'palabra', 'palabras',
                       'caracter', 'caracteres']
    palabras_float  = ['precio', 'precios', 'decimal', 'decimales',
                       'flotante', 'flotantes', 'float', 'temperatura',
                       'temperaturas', 'promedio', 'porcentaje']

    if any(p in t for p in palabras_string):
        tipo_dato = "string"
    elif any(p in t for p in palabras_float):
        tipo_dato = "float"
    else:
        tipo_dato = "int"

    return tamano, tipo_dato


def detectar_sujeto(texto):
    """
    Extrae la palabra principal del tema (sujeto) del texto del usuario.

    Estrategia:
      1. Busca palabras capitalizadas en el centro de la frase (sustantivos propios).
      2. Si no, toma la ultima palabra de contenido significativa.
      3. Fallback: devuelve cadena vacia (POO usara jerarquia Figura por defecto).

    Returns:
        str: sujeto capitalizado, ej. "Pokemon", "Animal"
    """
    STOP_WORDS = {
        'quiero', 'necesito', 'ordena', 'ordenar', 'buscar', 'insertar',
        'implementar', 'hacer', 'crear', 'generar', 'codigo', 'clase',
        'de', 'la', 'el', 'los', 'las', 'un', 'una', 'para', 'con',
        'mis', 'sus', 'que', 'se', 'y', 'en', 'a', 'por', 'como',
        'sobre', 'entre', 'algo', 'tipo', 'poo', 'una', 'herencia',
    }

    palabras = texto.strip().split()

    # 1. Prioridad: sustantivo propio en el INTERIOR de la frase
    for p in palabras[1:]:          # omite la primera (puede estar capitalizada por ser inicio)
        limpia = p.strip('.,!?()"')
        if limpia and limpia[0].isupper() and limpia.lower() not in STOP_WORDS:
            return limpia.capitalize()

    # 2. Fallback: ultima palabra de contenido significativa
    for p in reversed(palabras):
        limpia = p.strip('.,!?()"')
        if (limpia
                and not limpia.isdigit()
                and len(limpia) > 2
                and limpia.lower() not in STOP_WORDS):
            return limpia.capitalize()

    return ""


def normalizar_texto(texto):
    """
    Convierte texto a minusculas y elimina tildes/acentos.
    Ejemplo: 'Arbol Jerarquico' -> 'arbol jerarquico'
    """
    nfkd = unicodedata.normalize('NFKD', texto)
    sin_tildes = ''.join(c for c in nfkd if not unicodedata.combining(c))
    return sin_tildes.lower()

# ─────────────────────────────────────────────────────────────────────────────
# CARGA DE IA
# ─────────────────────────────────────────────────────────────────────────────

def cargar_ia():
    print(f"{AMARILLO}>> Cargando nucleo de IA...{RESET}", end="\r")
    try:
        model = tf.keras.models.load_model(MODEL_PATH)
        with open(TOKENIZER_PATH) as f:
            word_index = json.load(f)
        print(f"{VERDE}>> Inteligencia Artificial: ONLINE   {RESET}")
        return model, word_index
    except Exception as e:
        print(f"{ROJO}>> ERROR FATAL: No se encontraron los modelos.{RESET}")
        print(f"{ROJO}   Detalle: {e}{RESET}")
        exit()

classes = ['BST', 'HANOI', 'LINKED_LIST', 'MERGE_SORT', 'POO',
           'QUEUE', 'QUICK_SORT', 'RECURSION', 'SIMPLE_SORT', 'STACK']

def predecir_algoritmo(texto, model, word_index):
    tokens  = [word_index.get(w.lower(), 0) for w in texto.split()]
    padded  = pad_sequences([tokens], maxlen=20)
    pred    = model.predict(padded, verbose=0)
    indice  = np.argmax(pred)
    return classes[indice], pred[0][indice] * 100

# ─────────────────────────────────────────────────────────────────────────────
# BANNER
# ─────────────────────────────────────────────────────────────────────────────

def banner():
    os.system('cls' if os.name == 'nt' else 'clear')
    print(f"{CYAN}{BOLD}  DSA IA Solver  -  Code Generator v1.0{RESET}")
    print(f"{MAGENTA}---------------------------------------------------------------{RESET}")

# ─────────────────────────────────────────────────────────────────────────────
# ANIMACION Y EFECTOS
# ─────────────────────────────────────────────────────────────────────────────

def maquina_escribir(texto, delay=0.008):
    """
    Imprime texto caracter por caracter simulando una maquina de escribir.
    delay=0.008s es rapido pero visible — ideal para bloques de codigo largo.
    """
    for char in texto:
        print(char, end='', flush=True)
        time.sleep(delay)
    # Garantiza salto de linea al final si el texto no lo tiene
    if texto and texto[-1] != '\n':
        print()


def barra_progreso(mensaje="Compilando motor C++", pasos=20, delay=0.04):
    """Muestra una barra de carga animada de izquierda a derecha."""
    print(f"\n{AMARILLO}{mensaje}:{RESET}")
    print(f"{CYAN}  [", end='', flush=True)
    for _ in range(pasos):
        time.sleep(delay)
        print("█", end='', flush=True)
    print(f"]{RESET} {VERDE}Listo.{RESET}")


# ─────────────────────────────────────────────────────────────────────────────
# ESCRITURA EN EDITOR EXTERNO (PYAUTOGUI MACRO)
# ─────────────────────────────────────────────────────────────────────────────

ANSI_ESCAPE = re.compile(r'\x1b\[[0-9;]*m')

def _limpiar_ansi(texto):
    """Elimina secuencias de escape ANSI del texto."""
    return ANSI_ESCAPE.sub('', texto)


def _extraer_bloque_codigo(texto_raw):
    """
    Del output completo del motor C++ (que incluye cabeceras y separadores),
    extrae unicamente el bloque de codigo fuente puro.

    El bloque empieza en la primera linea que comienza con '//' o '#include'
    y termina antes de la seccion 'Complejidad'.
    """
    lineas = _limpiar_ansi(texto_raw).splitlines(keepends=True)
    bloque = []
    dentro = False
    for linea in lineas:
        limpia = linea.lstrip()
        # Detectar inicio del bloque de codigo
        if not dentro and (limpia.startswith('//') or limpia.startswith('#include')):
            dentro = True
        # Detectar fin del bloque (seccion de informacion posterior)
        if dentro and 'Complejidad' in linea:
            break
        if dentro:
            bloque.append(linea)
    return ''.join(bloque).rstrip() + '\n'


def escritura_interactiva(codigo_raw):
    """
    Modo Hacker Simulado (Pure Hacker Mode):
    Intercepta todás las teclas a nivel de S.O. (suppress=True).
    Por cada tecla, inyecta un caracter del codigo C++ a maxima velocidad.
    """
    if not MACROS_OK:
        print(f"{ROJO}[!] No tienes instaladas las librerias necesarias.{RESET}")
        print(f"{AMARILLO}    Ejecuta:  pip install pyautogui keyboard{RESET}")
        return

    codigo_limpio = _extraer_bloque_codigo(codigo_raw)
    
    # Limpiar metadata usando el delimitador estricto del motor C++
    if '###END_OF_DSA_CODE_XYZZY###' in codigo_limpio:
        codigo_limpio = codigo_limpio.split('###END_OF_DSA_CODE_XYZZY###')[0].rstrip() + '\n'
    else:
        # Fallback por si el motor no se re-compilo todavia
        codigo_limpio = codigo_limpio.split('[[FIN_DEL_BLOQUE_DSA]]')[0].rstrip() + '\n'
    
    # Normalizar tabulaciones a 4 espacios para evitar duplicaciones severas en el IDE
    codigo_limpio = codigo_limpio.replace('\t', '    ')
    longitud = len(codigo_limpio)
    
    print(f"\n{AMARILLO}{BOLD}[!] MODO SIMULACION ACTIVO ('Pure Hacker Mode'){RESET}")
    print(f"{CYAN}    Ve a tu IDE (VS Code, etc.) y manten presionada cualquier tecla.{RESET}")
    print(f"{ROJO}    Presiona 'Esc' en cualquier momento para abortar.{RESET}")

    # Variables de estado mutables dentro del callback
    estado = {
        'indice': 0,
        'inyectando': False  # Bandera anti-recursion para pyautogui
    }
    terminado = threading.Event()
    
    # Guardamos el PAUSE original para restaurarlo al final
    old_pause = pyautogui.PAUSE
    pyautogui.PAUSE = 0

    def hook_callback(evento):
        # Si fuimos nosotros mismos (pyautogui) quienes generamos el evento, ignorar bloqueo
        if estado['inyectando']:
            return True

        if evento.name == 'esc':
            print(f"\n{ROJO}[!] Simulacion abortada por el usuario (Esc).{RESET}")
            keyboard.unhook_all()
            terminado.set()
            return False
            
        if evento.event_type == 'down':
            if estado['indice'] < longitud:
                estado['inyectando'] = True
                char = codigo_limpio[estado['indice']]
                try:
                    if char == '\n':
                        # Salto de linea con doble Home para doblegar a VS Code
                        pyautogui.press('enter')
                        time.sleep(0.02)
                        pyautogui.press('home')
                        pyautogui.press('home')
                        time.sleep(0.01)
                    elif char.isalnum() or char in (' ', '\t'):
                        # Escritura directa pura para letras, numeros y espacios
                        pyautogui.write(char)
                        time.sleep(0.01)
                    else:
                        # Clipboard STRICT para simbolos (<, >, {, }, #, *, etc.)
                        pyperclip.copy(char)
                        time.sleep(0.015) # Tiempo extra para sincronizar el portapapeles
                        pyautogui.hotkey('ctrl', 'v')
                        time.sleep(0.015)
                finally:
                    estado['inyectando'] = False
                
                estado['indice'] += 1

                # Si terminamos de escribir el bloque
                if estado['indice'] >= longitud:
                    print(f"\n{VERDE}{BOLD}[OK] Codigo completo inyectado exitosamente.{RESET}")
                    
                    # Sonido de Alerta
                    try:
                        import winsound
                        winsound.Beep(1000, 500) # Frecuencia 1000Hz, Duracion 500ms
                    except ImportError:
                        print('\a', end='') # Fallback a Beep de consola unix-like
                        
                    print(f"{AMARILLO}{BOLD}>>> YA PUEDES SOLTAR LA TECLA <<<{RESET}\n")
                    
                    # Buffer de seguridad: 2 segundos COMPLETOS para reaccionar antes de devolver el teclado
                    time.sleep(2.0)
                    keyboard.unhook_all()
                    terminado.set()
            
            # Bloquear la tecla original del usuario para que no llegue al editor
            return False
        
        # Bloquear los 'up' events tambien
        return False

    try:
        # hook global que intercepta (suppress=True) cualquier tecla
        keyboard.hook(hook_callback, suppress=True)
        # Bloquear el hilo principal hasta que termine o se aborte
        terminado.wait()
    except Exception as e:
        print(f"\n{ROJO}[!] Error inesperado durante la simulacion: {e}{RESET}")
        keyboard.unhook_all()
    finally:
        pyautogui.PAUSE = old_pause

# ─────────────────────────────────────────────────────────────────────────────
# FLUJO PRINCIPAL
# ─────────────────────────────────────────────────────────────────────────────

model, word_index = cargar_ia()
time.sleep(0.8)
banner()

while True:
    print(f"\n{BOLD}Describe el problema que deseas resolver:{RESET}")
    user_input = input(f"{AZUL}user@dsa_solver ~> {RESET}")

    if user_input.lower() in ['salir', 'exit', 'quit']:
        print(f"\n{AMARILLO}>> Cerrando sistemas... Hasta luego, Zaid!{RESET}")
        break

    if not user_input.strip():
        continue

    # 1. Extraer contexto con Regex
    tamano, tipo_dato = detectar_contexto(user_input)
    sujeto = detectar_sujeto(user_input)

    print(f"{MAGENTA}>> Contexto detectado: "
          f"tamano={BOLD}{tamano}{RESET}{MAGENTA}, "
          f"tipo={BOLD}{tipo_dato}{RESET}{MAGENTA}, "
          f"sujeto={BOLD}{sujeto if sujeto else '(auto)'}{RESET}")

    # 2. Clasificar con la IA
    print(f"{AMARILLO}>> Analizando intencion...{RESET}", end="\r")
    etiqueta, prob = predecir_algoritmo(user_input, model, word_index)
    time.sleep(0.4)

    # 2b. Heuristica de desempate: palabras clave de estructura jerarquica
    KEYWORDS_ARBOL = [
        'arbol', 'tree', 'jerarquia',
        'ramas', 'hijos', 'raiz', 'evolutiva', 'bst',
        'nodo', 'padres', 'hojas', 'profundidad', 'nivel'
    ]
    texto_norm = normalizar_texto(user_input)
    if etiqueta == 'LINKED_LIST' and any(kw in texto_norm for kw in KEYWORDS_ARBOL):
        etiqueta = 'BST'
        prob     = 100.0
        print(f"{AMARILLO}[!] Refuerzo de logica aplicado: Estructura jerarquica detectada.{RESET}")


    print(f"{MAGENTA}>> IA DETECTO:{RESET} {BOLD}{etiqueta}{RESET} "
          f"({prob:.1f}% confianza)")
    print(f"{VERDE}>> GENERANDO CODIGO C++...{RESET}")
    print(f"{MAGENTA}---------------------------------------------------------------{RESET}")

    # 3. Barra de progreso visual mientras el motor trabaja
    barra_progreso()

    # 4. Invocar motor C++ capturando stdout
    try:
        resultado = subprocess.run(
            [EXE_PATH, etiqueta, tamano, tipo_dato, sujeto],
            capture_output=True,
            text=True,
            check=True
        )
        codigo_generado = resultado.stdout

        # 5. Animar el codigo generado caracter a caracter
        print()  # linea en blanco antes del codigo
        maquina_escribir(codigo_generado, delay=0.008)

        # 6. Mensaje de exito
        print(f"\n{VERDE}{BOLD}[!] Codigo generado con exito.{RESET}")
        time.sleep(1.0) # Buffer visual extra para codigos muy largos como Hanoi

        # 7. Ofrecer escritura manual interactiva en editor externo
        print(f"{CYAN}\n    ¿Deseas activar el Modo Simulacion ('Hacker Mode') en tu IDE? {BOLD}[s/n]{RESET}",
              end=' ')
        respuesta = input().strip().lower()
        if respuesta in ('s', 'si', 'sí', 'y', 'yes'):
            escritura_interactiva(codigo_generado)

    except FileNotFoundError:
        print(f"{ROJO}>> Error: No se encontro dsa_solver.exe en '{EXE_PATH}'{RESET}")
    except subprocess.CalledProcessError as e:
        # El motor devolvio un codigo de error — muestra stderr si hay info
        salida_err = e.stderr.strip() if e.stderr else f"codigo {e.returncode}"
        print(f"{ROJO}>> Error de ejecucion: {salida_err}{RESET}")

    print(f"\n{MAGENTA}---------------------------------------------------------------{RESET}")