#ifndef NODO_H
#define NODO_H

#include <vector>
#include <iostream>
#include <string>

struct KVPair {
    int key;
    float value;
};

const int B = 340;

class Nodo {
public:
    int es_interno;
    int k;
    KVPair llaves_valores[B];
    int hijos[B+1];
    int siguiente;
    
    Nodo ();

    void insertarPar(const KVPair& par);
    bool isFull();

    void splitB(Nodo& nuevoNodoDerecho, KVPair& mediano);
    void splitBPlus(Nodo& nuevoNodoDerecho, KVPair& mediano);
};

#endif