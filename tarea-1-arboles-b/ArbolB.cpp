#include "ArbolB.h"
#include "Nodo.h"
#include <vector>
#include <iostream>
#include <fstream>
#include <string>

ArbolB::ArbolB() {
    Nodo raiz_inicial;
    raiz_inicial.es_interno = 0;
    raiz_inicial.k = 0;
    nodos.push_back(raiz_inicial);
    raiz = 0;
    io_count = 1;
}


void ArbolB::insertar(const KVPair& par) {

    if (!nodos[raiz].isFull()) {
        nodos[raiz].insertarPar(par);
        io_count++;
        return;
    }
    else {
        Nodo nuevo_nodo_der;
        KVPair mediano;

        Nodo nuevo_nodo_izq_temp = nodos[raiz];
        nuevo_nodo_izq_temp.splitB(nuevo_nodo_der, mediano);

        nodos.push_back(nuevo_nodo_izq_temp);
        int indice_nuevo_izq = nodos.size() - 1;
        nodos.push_back(nuevo_nodo_der);
        int indice_nuevo_der = nodos.size() - 1;
        io_count += 2;

        Nodo nueva_raiz;
        nueva_raiz.insertarPar(mediano);
        nueva_raiz.hijos[0] = indice_nuevo_izq;
        nueva_raiz.hijos[1] = indice_nuevo_der;
        nueva_raiz.es_interno = 1;

        nodos[0] = nueva_raiz;
        raiz = 0;
        io_count++;

        if (par.key <= mediano.key) {
            insertarAux(indice_nuevo_izq, par);
        } else {
            insertarAux(indice_nuevo_der, par);
        }
    }
}

void ArbolB::insertarAux(int indice_nodo, const KVPair& par) {
    // Leer nodo del "disco"
    Nodo nodo_actual = nodos[indice_nodo];
    io_count++;

    // Si el nodo es una hoja
    if (!nodo_actual.es_interno) {
        nodo_actual.insertarPar(par);
        nodos[indice_nodo] = nodo_actual;
        io_count++;
        return;
    }
    // Si es un nodo interno
    else {
        // Encontrar hijo correcto en el cual insertar
        int i_hijo_correcto = 0;
        while (i_hijo_correcto < nodo_actual.k && par.key > nodo_actual.llaves_valores[i_hijo_correcto].key) {
            i_hijo_correcto++;
        }
        
        int indice_hijo = nodo_actual.hijos[i_hijo_correcto];
        io_count++;

        // Si el hijo es una hoja que no está en el vector de nodos, se crea
        if (indice_hijo == -1) {
            Nodo nueva_hoja;

            nodos.push_back(nueva_hoja);
            int nuevo_indice_hoja = nodos.size() - 1;
            io_count++; // Contar la escritura de la nueva hoja

            // c. Actualizar el puntero del padre
            nodo_actual.hijos[i_hijo_correcto] = nuevo_indice_hoja;
            nodos[indice_nodo] = nodo_actual;
            io_count++; // Contar la escritura en el nodo padre

            // d. Ahora, el índice del hijo ya no es -1
            indice_hijo = nuevo_indice_hoja;

            nodos[indice_hijo].insertarPar(par);
            io_count++;
            return;
        }

        // Si el hijo está lleno
        if (nodos[indice_hijo].isFull()) {
            // Realizar el split del hijo
            Nodo nuevo_hijo_izq = nodos[indice_hijo];
            Nodo nuevo_hijo_der;
            KVPair mediano;

            nuevo_hijo_izq.splitB(nuevo_hijo_der, mediano);

            nodos[indice_hijo] = nuevo_hijo_izq;
            int indice_hijo_izq = i_hijo_correcto;

            nodos.push_back(nuevo_hijo_der);
            int indice_puntero_der = nodos.size() - 1;
            io_count += 2;

            nodo_actual.insertarPar(mediano);

            int indice_hijo_der = indice_hijo_izq + 1;

            for (int i = nodo_actual.k; i > indice_hijo_der; --i) {
                nodo_actual.hijos[i] = nodo_actual.hijos[i - 1];
            }
            nodo_actual.hijos[indice_hijo_der] = indice_puntero_der;

            // Escribir padre actualizado
            nodos[indice_nodo] = nodo_actual;
            io_count++;

            if (par.key <= mediano.key) {
                insertarAux(nodo_actual.hijos[indice_hijo_izq], par);
            } else {
                insertarAux(nodo_actual.hijos[indice_hijo_der], par);
            }
        }
        // Si el hijo no está lleno
        else {
            insertarAux(indice_hijo, par);
        }
    }
}

float ArbolB::buscarRango(int inicio, int fin) {
    std::vector<KVPair> resultados;

    buscarRangoAux(raiz, inicio, fin, resultados);

    float suma = 0.0;
    for (const auto& par : resultados) {
        suma += par.value;
    }
    return suma;
}

void ArbolB::buscarRangoAux(int indice_nodo, int inicio, int fin, std::vector<KVPair>& resultados) {
    // Leer nodo del "disco"
    Nodo& nodo_actual = nodos[indice_nodo];
    io_count++;

    for (int j = 0; j < nodo_actual.k; ++j) {
        if (nodo_actual.llaves_valores[j].key >= inicio && nodo_actual.llaves_valores[j].key <= fin) {
            resultados.push_back(nodo_actual.llaves_valores[j]);
        }
    }

    // Detenerse si el nodo actual es una hoja
    if (!nodo_actual.es_interno) {
        return;
    }

    // Si es un nodo interno
    int m = 0;
    while (m < nodo_actual.k && inicio > nodo_actual.llaves_valores[m].key) {
        m++;
    }

    while (m <= nodo_actual.k && fin >= nodo_actual.llaves_valores[m-1].key) {
        if (nodo_actual.hijos[m] != -1) {
            buscarRangoAux(nodo_actual.hijos[m], inicio, fin, resultados);
        }
        m++;
    }
}
    


void ArbolB::reset_io_count() {
    io_count = 0;
}

void ArbolB::escribir_a_disco(const std::string& nombre_archivo) {
    std::ofstream archivo_out(nombre_archivo, std::ios::binary);

    if (!archivo_out.is_open()) {
        std::cerr << "Error al abrir el archivo para escritura: " << nombre_archivo << std::endl;
        return;
    }

    archivo_out.write(reinterpret_cast<const char*>(nodos.data()), nodos.size() * sizeof(Nodo));
    archivo_out.close();
    std::cout << "Árbol guardado en: " << nombre_archivo << std::endl;
}

void ArbolB::cargar_desde_disco(const std::string& nombre_archivo) {
    std::ifstream archivo_in(nombre_archivo, std::ios::binary | std::ios::ate);

    if (!archivo_in.is_open()) {
        std::cerr << "Error al abrir el archivo para lectura: " << nombre_archivo << std::endl;
        return;
    }

    std::streamsize tamano_archivo = archivo_in.tellg();
    archivo_in.seekg(0, std::ios::beg); // Regresar al inicio

    size_t num_nodos = tamano_archivo / sizeof(Nodo);
    nodos.resize(num_nodos);

    archivo_in.read(reinterpret_cast<char*>(nodos.data()), tamano_archivo);
    archivo_in.close();
    
    // Asignar el nodo raíz, que es siempre el primero en el arreglo
    if (num_nodos > 0) {
        raiz = 0; 
    }
    std::cout << "Árbol cargado desde: " << nombre_archivo << std::endl;
}