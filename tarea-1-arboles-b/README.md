# Implementación de Árbol B y Árbol B+

Implementación en C++ de un **Árbol B** y un **Árbol B+**, orientada a simular el acceso a disco mediante operaciones de entrada y salida (I/O) paginadas.

El objetivo es comparar el rendimiento de ambas estructuras en operaciones de inserción y búsqueda por rango, considerando distintos tamaños de entrada (`N` creciente).

## Requisitos

Para compilar y ejecutar el programa se necesita:

- **Compilador C++11 o superior:** se recomienda GCC (g++) o Clang.
- **Terminal:** entorno capaz de ejecutar comandos de compilación y programas.

# Implementación de Árbol B y Árbol B+

Implementación en C++ de un **Árbol B** y un **Árbol B+**, orientada a simular el acceso a disco mediante operaciones de entrada y salida (I/O) paginadas.

El objetivo es comparar el rendimiento de ambas estructuras en operaciones de inserción y búsqueda por rango, considerando distintos tamaños de entrada (`N` creciente).

## Requisitos

Para compilar y ejecutar el programa se necesita:

- **Compilador C++11 o superior:** se recomienda GCC (g++) o Clang.
- **Terminal:** entorno capaz de ejecutar comandos de compilación y programas.

### Generación de gráficos (opcional)

Si se utiliza Python para generar gráficos a partir de los resultados, se requiere:

- Python 3.x.
- Librerías `matplotlib` y `numpy`.

Se pueden instalar mediante:

```bash
pip install matplotlib numpy
```

## Compilación

Desde este directorio, ejecuta el siguiente comando:

```bash
g++ -std=c++11 main.cpp Nodo.cpp ArbolB.cpp ArbolBPlus.cpp -o programa
```

Esto generará el ejecutable `programa`.

## Ejecución

Para ejecutar el programa:

```bash
./programa
```

Los resultados de los experimentos se mostrarán en la salida estándar (`stdout`).

Si se desea guardar la salida en un archivo de texto:

```bash
./programa > resultados_experimento.txt
```

## Archivos

| Archivo | Descripción |
|---|---|
| `main.cpp` | Lógica de los experimentos y control principal del programa. |
| `Nodo.h` / `Nodo.cpp` | Definición e implementación de la clase `Nodo` base. |
| `ArbolB.h` / `ArbolB.cpp` | Definición e implementación del Árbol B. |
| `ArbolBPlus.h` / `ArbolBPlus.cpp` | Definición e implementación del Árbol B+. |

