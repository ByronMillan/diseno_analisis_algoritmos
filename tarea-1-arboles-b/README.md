# 📂 README: Implementación de Árbol B y Árbol B+

Este proyecto contiene la implementación en C++ de un **Árbol B** y un **Árbol B+** optimizados para simular el acceso a disco (I/O paginado). El objetivo es comparar el rendimiento en operaciones de inserción y búsqueda por rango bajo condiciones de alta carga ($N$ creciente).

---

## Requisitos del Sistema

Para compilar y ejecutar el código, necesitarás:

1.  **Compilador C++11 o superior:** Se recomienda g++ (GCC) o Clang.
2.  **Herramienta de Construcción:** Un entorno de terminal capaz de ejecutar comandos de compilación (Make, Bash o PowerShell).

### Herramienta Adicional (Opcional: Generación de Gráficos)

Si utilizas el método de Python para generar los gráficos, el sistema debe tener instalado:

* **Python 3.x**
* **Librerías Python:** Instala con `pip install matplotlib numpy`.

---

## Instrucciones de Compilación y Ejecución

Sigue los siguientes pasos para construir y ejecutar los experimentos.

### 1. Compilación del Código

Navega hasta el directorio raíz del proyecto y utiliza el siguiente comando para compilar todos los archivos fuente y generar el ejecutable **`programa`**:

```bash
g++ -std=c++11 main.cpp Nodo.cpp ArbolB.cpp ArbolBPlus.cpp -o programa
```

### 2. Ejecución del Programa

Ejecuta el programa desde la terminal:

```bash
./programa
```

### 3. Salida de resultados

El programa imprimirá los resultados en la consola (stdout).

Para generar el archivo de resultados directamente, usa:

```bash
./programa > resultados_experimento.txt
```

## Archivos Entregados

1. **main.cpp:** Lógica de experimentos y control principal.

2. **Nodo.h / Nodo.cpp:** Definición e implementación de la clase **Nodo** base.

3. **ArbolB.h / ArbolB.cpp:** Definición e implementación del **Árbol B**.

4. **ArbolBPlus.h / ArbolBPlus.cpp:** Definición e implementación del **Árbol B+**.