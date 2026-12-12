#ifndef ARBOLBPLUS_H
#define ARBOLBPLUS_H

#include <vector>
#include <iostream>
#include <string>
#include "Nodo.h"

class ArbolBPlus {
private:
    // Métodos privados
    void insertarAux(int indice_nodo, const KVPair& par);
    int buscarNodoHoja(int llave);

public:
    // La estructura principal que simula el disco.
    std::vector<Nodo> nodos;
    
    // El índice del nodo raíz en el vector.
    int raiz;

    // Contador para las I/O simuladas.
    int io_count;

    // Constructor de la clase
    ArbolBPlus();

    // Métodos públicos
    void insertar(const KVPair& par);
    float buscarRango(int inicio, int fin);

    void reset_io_count();
    void escribir_a_disco(const std::string& nombre_archivo);
    void cargar_desde_disco(const std::string& nombre_archivo);
};

#endif