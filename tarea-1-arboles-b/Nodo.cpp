#include "Nodo.h"
#include <iostream>
#include <algorithm>
#include <string>

Nodo::Nodo() {
    es_interno = 0;
    k = 0;
    for (int i = 0; i < B; ++i) {
            llaves_valores[i] = {0, 0};
    }
    for (int i = 0; i < B + 1; ++i) {
            hijos[i] = -1;
    }        
    siguiente = -1;
}

bool Nodo::isFull() {
    return k == B;
}

void Nodo::insertarPar(const KVPair& par) {
    // Retornar si el nodo está lleno
    if (isFull()) {
        return;
    }

    if (k == 0) {
        llaves_valores[0] = par;
    }
    else {
        int i = k - 1;
        // Encontrar la posición correcto para el par nuevo
        while (i >= 0 && llaves_valores[i].key > par.key) {
            llaves_valores[i+1] = llaves_valores[i];
            i--;
        }
        // Insertar el par nuevo en la posición libre
        llaves_valores[i+1] = par;
    }
    k++;
}

void Nodo::splitB(Nodo& nuevoNodoDerecho, KVPair& mediano) {
    int i_mediano = (B/2) - 1;
    mediano = llaves_valores[i_mediano];

    for (int i = 0; i < (B/2); ++i) {
        nuevoNodoDerecho.llaves_valores[i] = llaves_valores[(B/2) + i];
        llaves_valores[(B/2) + i] = KVPair{};
    }
    llaves_valores[i_mediano] = KVPair{};
    k = (B/2) - 1;

    nuevoNodoDerecho.k = B/2;

    if (es_interno) {
        int hijos_derecha = (B/2) + 1;
        for (int i = 0; i < hijos_derecha; ++i) {
            nuevoNodoDerecho.hijos[i] = hijos[(B/2) + i];
            hijos[(B/2) + i] = -1;
        } 
    }
}

void Nodo::splitBPlus(Nodo& nuevoNodoDerecho, KVPair& mediano) {
    int i_mediano = (B/2) - 1;
    mediano = llaves_valores[i_mediano];

    for (int i = 0; i < (B/2); ++i) {
        nuevoNodoDerecho.llaves_valores[i] = llaves_valores[B/2 + i];
    }
    nuevoNodoDerecho.k = B/2;

    if (!es_interno) { // Si es una hoja, manejar el puntero 'siguiente'
        nuevoNodoDerecho.siguiente = siguiente;
        siguiente = -1; // Esto se actualiza en el ArbolBPlus::insertar
        k = B/2;
    } else { // Si es un nodo interno, se guardan los hijos
        int hijos_derecha = (B/2) + 1;
        for (int i = 0; i < hijos_derecha; ++i) {
            nuevoNodoDerecho.hijos[i] = hijos[(B/2) + i];
        }
        k = (B/2) - 1;
    }
}