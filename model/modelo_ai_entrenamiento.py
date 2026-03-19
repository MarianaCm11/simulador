import pandas as pd
import numpy as np
import tensorflow as tf
from tensorflow.keras.preprocessing.text import Tokenizer
from tensorflow.keras.preprocessing.sequence import pad_sequences
from sklearn.preprocessing import LabelEncoder

# 1. Cargar el dataset que creamos
df = pd.read_csv('dataset.csv') # Asegurate de que el nombre coincida

# 2. Preprocesamiento de texto
# Convertimos las palabras en numeros (Tokenizacion)
max_words = 1000  # Tamaño del vocabulario
max_len = 20     # Maximo de palabras por frase
tokenizer = Tokenizer(num_words=max_words, lower=True)
tokenizer.fit_on_texts(df['texto'])
sequences = tokenizer.texts_to_sequences(df['texto'])
X = pad_sequences(sequences, maxlen=max_len)

# 3. Codificar las etiquetas (Convertir "QUICK_SORT" en un numero 0-9)
encoder = LabelEncoder()
y = encoder.fit_transform(df['clase'])
num_classes = len(encoder.classes_)

# 4. Arquitectura de la Red Neuronal
model = tf.keras.Sequential([
    # Capa de entrada que entiende el significado de las palabras
    tf.keras.layers.Embedding(max_words, 16, input_length=max_len),
    # Capa que resume la informacion de la frase
    tf.keras.layers.GlobalAveragePooling1D(),
    # Capas densas (neuronas) para aprender patrones
    tf.keras.layers.Dense(24, activation='relu'),
    tf.keras.layers.Dense(16, activation='relu'),
    # Capa de salida (una neurona por cada algoritmo posible)
    tf.keras.layers.Dense(num_classes, activation='softmax')
])

model.compile(loss='sparse_categorical_crossentropy', optimizer='adam', metrics=['accuracy'])

# 5. Entrenamiento
print("Entrenando la mente de la IA...")
model.fit(X, y, epochs=100, verbose=1)

# 6. Guardar el modelo para usarlo en C++
model.save('modelo_ia_algoritmos.h5')
# Tambien guardamos el diccionario de palabras para usarlo en C++
import json
with open('tokenizer.json', 'w') as f:
    json.dump(tokenizer.word_index, f)

print("\n¡Red neuronal lista y guardada!")