#include <iostream>
#include <vector>
#include <fstream>
#include <chrono>
#include <random> 
#include <string>

#include "Nodo.h"
#include "ArbolB.h"
#include "ArbolBPlus.h"

void leer_datos_binario(const std::string& nombre_archivo, int N, std::vector<KVPair>& datos) {
    std::ifstream archivo_in(nombre_archivo, std::ios::binary);

    if (!archivo_in.is_open()) {
        std::cerr << "Error al abrir el archivo binario." << std::endl;
        return;
    }

    datos.clear();
    datos.reserve(N); // Pre-reservar memoria para eficiencia

    for (int i = 0; i < N; ++i) {
        KVPair par;
        // Leer los 4 bytes del int
        archivo_in.read(reinterpret_cast<char*>(&par.key), sizeof(int));
        // Leer los 4 bytes del float
        archivo_in.read(reinterpret_cast<char*>(&par.value), sizeof(float));
        
        // Si no se pudo leer, sal del bucle
        if (!archivo_in) {
            break;
        }
        
        datos.push_back(par);
    }

    archivo_in.close();
    std::cout << "DEBUG: " << datos.size() << " pares KVPair leídos correctamente." << std::endl;
}

template <typename T>
void medir_y_ejecutar(const std::string& nombre_arbol, const std::vector<KVPair>& datos, 
                      std::mt19937& gen, std::uniform_int_distribution<>& distribucion_l) {

    std::cout << "--- Experimento con Árbol " << nombre_arbol << " (N=" << datos.size() << ") ---" << std::endl;

    // --- Parte 1: Inserción ---
    T arbol_original;
    auto start_insert = std::chrono::high_resolution_clock::now();
    for (const auto& par : datos) {
        arbol_original.insertar(par);
    }
    auto end_insert = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duracion_insert = end_insert - start_insert;
    
    std::cout << "  Inserción:" << std::endl;
    std::cout << "    Tiempo: " << duracion_insert.count() << " segundos" << std::endl;
    std::cout << "    Operaciones de E/S: " << arbol_original.io_count << std::endl;
    std::cout << "    Tamaño del árbol (nodos): " << arbol_original.nodos.size() << std::endl;

    // --- Parte 2: Guardar y Cargar el Árbol ---
    std::string nombre_archivo = nombre_arbol + "_" + std::to_string(datos.size()) + ".bin";
    arbol_original.escribir_a_disco(nombre_archivo);

    T arbol_cargado; // <-- NUEVA INSTANCIA para la búsqueda
    arbol_cargado.cargar_desde_disco(nombre_archivo);

    // --- Parte 3: Búsquedas por rango ---
    const int num_busquedas = 50;
    long long total_io = 0;
    double total_tiempo = 0.0;
    
    for (int i = 0; i < num_busquedas; ++i) {
        int l = distribucion_l(gen);
        int u = l + 604800;
        arbol_cargado.reset_io_count(); // <-- Resetear el contador en el árbol cargado
        auto start_search = std::chrono::high_resolution_clock::now();
        arbol_cargado.buscarRango(l, u);
        auto end_search = std::chrono::high_resolution_clock::now();
        total_tiempo += std::chrono::duration<double>(end_search - start_search).count();
        total_io += arbol_cargado.io_count;
    }
    
    std::cout << "  Búsqueda por rango (sobre árbol cargado):" << std::endl;
    std::cout << "    Tiempo promedio: " << total_tiempo / num_busquedas << " segundos" << std::endl;
    std::cout << "    E/S promedio: " << (double)total_io / num_busquedas << std::endl;
    std::cout << std::endl;
}



int main() {
    // --- Configuración de los parámetros ---
    const int N_valores[] = { 32768, 65536, 131072, 262144, 524288, 1048576, 2097152, 4194304, 8388608, 16777216, 33554432 };
    
    // --- Configuración para la generación de números aleatorios ---
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distribucion_l(1546300800, 1754006400);

    // --- Bucle principal para el experimento ---
    for (int N : N_valores) {
        std::vector<KVPair> datos;
        leer_datos_binario("datos.bin", N, datos);
        
        medir_y_ejecutar<ArbolB>("B", datos, gen, distribucion_l);

        medir_y_ejecutar<ArbolBPlus>("B+", datos, gen, distribucion_l);
    }

    return 0;
}