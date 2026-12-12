#ifndef ARBOLB_H
#define ARBOLB_H

#include <vector>
#include <iostream>
#include "Nodo.h"
#include <string>

struct AccesoNodo {
    int indice_nodo;     // ID del nodo (índice en el vector 'nodos')
    long long tiempo_ns; // Tiempo de "lectura" simulada del nodo (en nanosegundos)
};

class ArbolB {
private:
    // Métodos privados
    void insertarAux(int indice_nodo, const KVPair& par);
    void buscarRangoAux(int indice_nodo, int inicio, int fin, std::vector<KVPair>& resultados);

public:
    // La estructura principal que simula el disco.
    // Guardará todos los nodos del árbol.
    std::vector<Nodo> nodos;
    
    // El índice del nodo raíz en el vector.
    int raiz;

    // Contador para las I/O simuladas.
    int io_count;

    // Constructor de la clase
    ArbolB();

    // Métodos públicos
    void insertar(const KVPair& par);
    float buscarRango(int inicio, int fin);

    void reset_io_count();
    void escribir_a_disco(const std::string& nombre_archivo);
    void cargar_desde_disco(const std::string& nombre_archivo);
};

#endif