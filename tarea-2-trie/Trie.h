#ifndef TRIE_H
#define TRIE_H

#include "TrieNode.h" // Necesitas la definición de TrieNode
#include <string>

class Trie {
private:
    // 1. Estructura principal
    TrieNode* root; // Puntero a la raíz del Trie.

    // 2. Variables para la Experimentación (Sección 3 y 4)
    long long num_nodes;         // Contador del número total de nodos (para medir memoria).
    long long global_timestamp;  // Contador global para la variante 'Reciente' (tiempo de acceso).

    // 3. Variables de Configuración
    bool use_frequency_variant; // true para Frecuencia, false para Reciente.

    // 4. Funciones Auxiliares Privadas
    // Función recursiva para liberar la memoria del trie.
    void delete_trie(TrieNode* node);

public:
    // --- Constructor y Destructor ---
    // Recibe el modo de autocompletado al inicializar la estructura.
    Trie(bool frequency_mode = true);
    
    // El destructor debe liberar la memoria de todos los nodos.
    ~Trie();

    // --- Operaciones del Trie (Sección 3) ---
    
    /**
     * Inserta la palabra w en el trie.
     * Crea nodos si es necesario y marca el nodo final con el carácter '$'.
     * @param w La palabra a insertar.
     */
    void insert(const std::string& w); //

    /**
     * Dado un puntero a un nodo v, retorna el nodo asociado al carácter c o nulo.
     * @param v El nodo actual.
     * @param c El carácter por el que descender.
     * @return Puntero al siguiente nodo o nullptr si no existe.
     */
    TrieNode* descend(TrieNode* v, char c); //

    /**
     * Retorna un puntero al nodo terminal que representa el mejor autocompletado.
     * El criterio es determinado por la variable 'use_frequency_variant'.
     * @param v El nodo actual (prefijo).
     * @return Puntero al nodo terminal del mejor autocompletado (v->best_terminal).
     */
    TrieNode* autocomplete(TrieNode* v); //

    /**
     * Actualiza la prioridad del nodo terminal v y propaga los cambios a la raíz.
     * Usa 'global_timestamp' para Reciente o incrementa 'priority' para Frecuencia.
     * @param v El nodo terminal a actualizar.
     */
    void update_priority(TrieNode* v); //

    // --- Funciones para la Experimentación (Sección 4) ---

    /**
     * Retorna el número de nodos, que es la métrica de consumo de memoria.
     * @return El número de nodos actual en el trie.
     */
    long long get_num_nodes() const; //

    /**
     * Retorna el nodo raíz del trie.
     * @return Puntero al nodo raíz.
     */
    TrieNode* get_root() const;

    /**
     * Retorna el booleano que indica si el trie usa la variante de frecuencia (true) o reciente (false)
     * @return El booleano sobre el uso de la variante
     */
    bool get_use_frequency_variant() const;
};

#endif // TRIE_H