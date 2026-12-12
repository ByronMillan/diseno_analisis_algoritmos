#include "ArbolBPlus.h"
#include "Nodo.h"
#include <vector>
#include <iostream>
#include <fstream>
#include <string>

ArbolBPlus::ArbolBPlus() {
    Nodo raiz_inicial;
    raiz_inicial.es_interno = 0;
    raiz_inicial.k = 0;
    nodos.push_back(raiz_inicial);
    raiz = 0;
    io_count = 1;
}


void ArbolBPlus::insertar(const KVPair& par) {    

    if (!nodos[raiz].isFull()) {
        nodos[raiz].insertarPar(par);
        io_count++;
        return;
    }
    else {
        Nodo nuevo_nodo_der;
        KVPair mediano;

        Nodo nuevo_nodo_izq_temp = nodos[raiz];
        nuevo_nodo_izq_temp.splitBPlus(nuevo_nodo_der, mediano);

        nodos.push_back(nuevo_nodo_der);
        int indice_nuevo_der = nodos.size() - 1;
        io_count++;

        if (!nuevo_nodo_izq_temp.es_interno) {
            nuevo_nodo_izq_temp.siguiente = indice_nuevo_der;
        }

        nodos.push_back(nuevo_nodo_izq_temp);
        int indice_nuevo_izq = nodos.size() - 1;
        io_count++;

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

void ArbolBPlus::insertarAux(int indice_nodo, const KVPair& par) {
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

            nuevo_hijo_izq.splitBPlus(nuevo_hijo_der, mediano);

            nodos.push_back(nuevo_hijo_der);
            int indice_puntero_der = nodos.size() - 1;
            io_count++;

            // Si el nodo hijo es una hoja, actualizar puntero siguiente
            if (!nuevo_hijo_izq.es_interno) {
                nuevo_hijo_izq.siguiente = indice_puntero_der;
            }

            nodos[indice_hijo] = nuevo_hijo_izq;
            int indice_hijo_izq = i_hijo_correcto;
            io_count++;

            Nodo padre = nodos[indice_nodo];
            padre.insertarPar(mediano);

            int indice_hijo_der = indice_hijo_izq + 1;

            for (int i = padre.k; i > indice_hijo_der; --i) {
                padre.hijos[i] = padre.hijos[i - 1];
            }
            padre.hijos[indice_hijo_der] = indice_puntero_der;

            nodos[indice_nodo] = padre;
            io_count++;

            if (par.key <= mediano.key) {
                insertarAux(nodos[indice_nodo].hijos[indice_hijo_izq], par);
            } else {
                insertarAux(nodos[indice_nodo].hijos[indice_hijo_der], par);
            }
        }
        // Si el hijo no está lleno
        else {
            insertarAux(indice_hijo, par);
        }
    }
}

float ArbolBPlus::buscarRango(int inicio, int fin) {
    int indice_hoja_actual = buscarNodoHoja(inicio);
    
    float suma = 0.0;
    
    while (indice_hoja_actual != -1) {
        const Nodo& hoja_actual = nodos[indice_hoja_actual];
        io_count++;

        bool continuar_busqueda = true;

        int i = 0;
        while (i < hoja_actual.k && hoja_actual.llaves_valores[i].key < inicio) {
            i++;
        }

        while (i < hoja_actual.k) {
            const KVPair& par = hoja_actual.llaves_valores[i];
            
            if (par.key >= inicio && par.key <= fin) {
                suma += par.value;
            }

            else if (par.key > fin) { 
                continuar_busqueda = false;
                break;
            }
    
            i++;
        }

        if (!continuar_busqueda) {
            break;
        }

        indice_hoja_actual = hoja_actual.siguiente;
    }

    return suma;
}

int ArbolBPlus::buscarNodoHoja(int llave) {
    int indice_nodo_actual = raiz;

    while (true) {
        const Nodo& nodo_actual = nodos[indice_nodo_actual];
        io_count++;

        if (!nodo_actual.es_interno) {
            return indice_nodo_actual;
        }

        int i_hijo_correcto = 0;
        while (i_hijo_correcto < nodo_actual.k && llave > nodo_actual.llaves_valores[i_hijo_correcto].key) {
            i_hijo_correcto++;
        }

        indice_nodo_actual = nodo_actual.hijos[i_hijo_correcto];
        if (indice_nodo_actual == -1) {
            return indice_nodo_actual;
        }
    }
}


void ArbolBPlus::reset_io_count() {
    io_count = 0;
}

void ArbolBPlus::escribir_a_disco(const std::string& nombre_archivo) {
    std::ofstream archivo_out(nombre_archivo, std::ios::binary);

    if (!archivo_out.is_open()) {
        std::cerr << "Error al abrir el archivo para escritura: " << nombre_archivo << std::endl;
        return;
    }

    archivo_out.write(reinterpret_cast<const char*>(nodos.data()), nodos.size() * sizeof(Nodo));
    archivo_out.close();
    std::cout << "Árbol guardado en: " << nombre_archivo << std::endl;
}

void ArbolBPlus::cargar_desde_disco(const std::string& nombre_archivo) {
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