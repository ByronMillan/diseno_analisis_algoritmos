# Tarea 2: Análisis de Eficiencia del Trie con Autocompletado Priorizado (C++)

Este proyecto implementa y evalúa una estructura de datos **Trie** con dos estrategias de prioridad (**Frecuencia** y **Reciente**) para el autocompletado.  
La ejecución del programa principal realiza los **4 experimentos solicitados** y genera los resultados en archivos **CSV**.

---

## Requisitos y Dependencias

Para compilar y ejecutar el código, se requiere lo siguiente:

- **Compilador C++:** Compatible con **C++11** o superior (por ejemplo: `g++`, `clang`).
- **Librerías estándar:**  
  El código utiliza únicamente la **librería estándar de C++** (`<iostream>`, `<fstream>`, `<string>`, `<vector>`, `<chrono>`, etc.).  
  No se requieren librerías de terceros adicionales.

---

## Datasets Requeridos

El programa principal (`main.cpp`) espera encontrar los siguientes archivos dentro de una carpeta llamada `datasets/` (relativa al ejecutable). 

| Archivo | Uso en Experimento | Descripción |
|----------|-------------------|--------------|
| `words.txt` | Exp. 1 y 2 (Inserción) | Dataset de diccionario grande para medir el crecimiento del Trie. |
| `wikipedia.txt` | Exp. 3 y 4 (Simulación) | Texto natural con alta localidad temporal. |
| `random.txt` | Exp. 3 y 4 (Simulación) | Texto aleatorio, peor caso para el autocompletado. |
| `random_with_distribution.txt` | Exp. 3 y 4 (Simulación) | Texto aleatorio que imita la frecuencia de palabras del lenguaje natural. |

---

### Estructura de carpetas esperada

```bash
.
├── main.cpp
├── Trie.cpp
├── TrieNode.cpp
├── Trie.h          
├── TrieNode.h      
└── datasets/
    ├── words.txt
    ├── wikipedia.txt
    ├── random.txt
    └── random_with_distribution.txt
```

---

## Compilación y Ejecución

Siga los pasos a continuación para compilar el código fuente y ejecutar los experimentos.

### 1. Compilación (Generación del Ejecutable)

Para compilar el programa utilizando `g++` (o un compilador compatible), ejecute el siguiente comando en su terminal:

```bash
# Compila los archivos .cpp y genera el ejecutable 'main.exe'
g++ main.cpp Trie.cpp TrieNode.cpp -o main.exe -std=c++11 -O3
```

> 💡 **Nota:** Se recomienda usar la bandera de optimización `-O3` para obtener mediciones de tiempo de ejecución más estables y representativas.

---

### 2. Ejecución de los Experimentos

Una vez creado el ejecutable `main.exe`, ejecútelo desde la misma carpeta donde se encuentran los archivos fuente y la carpeta `datasets/`:

```bash
# Ejecución en Windows o Linux/macOS
./main.exe
```

El programa ejecutará automáticamente los **4 experimentos** en secuencia:

1. **Memoria**  
2. **Tiempo de Inserción**  
3. **Ahorro de Autocompletado**  
4. **Tiempos Normalizados**

---

### 3. Resultados Generados

Al finalizar la ejecución, el programa generará automáticamente los siguientes archivos CSV en el **directorio raíz**:

| Archivo CSV | Experimento | Descripción |
|--------------|-------------|--------------|
| `memory_results.csv` | Exp. 1 | Resultados de uso de memoria. |
| `time_results.csv` | Exp. 2 | Tiempos de inserción de palabras. |
| `autocomplete_savings.csv` | Exp. 3 | Ahorro obtenido con autocompletado. |
| `final_time_comparison.csv` | Exp. 4 | Comparación final de tiempos normalizados. |
