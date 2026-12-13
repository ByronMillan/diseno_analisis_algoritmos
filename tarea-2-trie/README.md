# Análisis de eficiencia del Trie con autocompletado priorizado

Implementación en C++ de una estructura de datos **Trie** con dos estrategias de prioridad para el autocompletado: **Frecuencia** y **Reciente**.

El proyecto evalúa el rendimiento de ambas estrategias mediante cuatro experimentos que analizan el uso de memoria, los tiempos de inserción y el comportamiento del autocompletado bajo distintos conjuntos de datos. Los resultados se generan automáticamente en archivos CSV.

## Requisitos y dependencias

- Compilador compatible con C++11 o superior, como GCC (`g++`) o Clang.
- Terminal para compilar y ejecutar el programa.
- Librerías estándar de C++ (`iostream`, `fstream`, `string`, `vector`, `chrono`, entre otras).

No se requieren librerías externas adicionales.

## Datasets

Para ejecutar los experimentos se requieren cuatro archivos de datos proporcionados junto con el enunciado de la tarea:

- `words.txt`
- `wikipedia.txt`
- `random.txt`
- `random_with_distribution.txt`

Estos archivos deben ubicarse dentro de una carpeta llamada `datasets/`, en el directorio raíz del proyecto.

**Nota:** Los datasets no están incluidos en este repositorio. Deben obtenerse del material original de la tarea.

### Estructura de carpetas

La estructura esperada del proyecto es:

```text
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

## Compilación y ejecución

### 1. Compilación

Desde el directorio raíz del proyecto, ejecutar:

```bash
g++ main.cpp Trie.cpp TrieNode.cpp -o main.exe -std=c++11 -O3
```

La opción `-O3` habilita optimizaciones del compilador, recomendables para realizar mediciones de rendimiento.

### 2. Ejecución

Una vez compilado, ejecutar el programa desde el directorio raíz, donde también debe encontrarse la carpeta `datasets/`.

En Windows:

```bash
main.exe
```

En Linux o macOS:

```bash
./main.exe
```

El programa ejecutará automáticamente los cuatro experimentos:

1. **Memoria:** evalúa el uso de memoria de la estructura Trie.
2. **Tiempo de inserción:** mide los tiempos asociados a la inserción de palabras.
3. **Ahorro de autocompletado:** evalúa el ahorro obtenido mediante el autocompletado.
4. **Tiempos normalizados:** realiza una comparación final de los tiempos normalizados.

## Resultados generados

Al finalizar la ejecución, se generarán automáticamente los siguientes archivos CSV en el directorio raíz del proyecto:

| Archivo | Experimento | Descripción |
|---|---|---|
| `memory_results.csv` | 1 | Resultados de uso de memoria. |
| `time_results.csv` | 2 | Tiempos de inserción de palabras. |
| `autocomplete_savings.csv` | 3 | Resultados del ahorro obtenido con autocompletado. |
| `final_time_comparison.csv` | 4 | Comparación final de tiempos normalizados. |
