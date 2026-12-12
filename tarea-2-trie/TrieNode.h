#ifndef TRIENODE_H
#define TRIENODE_H

#include <string>
#include <array>
#include <memory>

// Definición de la clase TrieNode
class TrieNode {
public:
    // --- Estructura para los Hijos (next) ---
    // El alfabeto es de 27 caracteres: 26 letras y el caracter especial '$'.
    static constexpr int ALPHABET_SIZE = 27;

    // Estructura que mapea caracteres a hijos. Usaremos un arreglo de punteros.
    // Los punteros deben ser al mismo tipo, TrieNode.
    std::array<TrieNode*, ALPHABET_SIZE> next;

    // --- Información Requerida para la Estructura ---
    // 1. Referencia a su nodo padre (nulo si el nodo es la raíz).
    // Debe ser un puntero al mismo tipo.
    TrieNode* parent;

    // 4. String asociado: Contiene un puntero al string si el nodo es terminal.
    std::string* str; 
    
    // Indica si este nodo fue accedido mediante el carácter especial '$', marcando el fin de palabra.
    bool is_terminal; 

    // --- Información Requerida para Autocompletado (Prioridad) ---
    // 3. Prioridad: Tiempo de acceso o cantidad de accesos a este nodo terminal.
    long long priority;

    // 5. Puntero al nodo terminal del subárbol con mayor prioridad.
    TrieNode* best_terminal;

    // 6. La prioridad del nodo con mayor prioridad del subárbol.
    long long best_priority;


    // --- Constructor ---
    // Inicializa el nodo con valores por defecto.
    TrieNode(TrieNode* parent = nullptr) 
        : parent(parent), str(nullptr), is_terminal(false), 
          priority(0), best_terminal(nullptr), best_priority(0) 
    {
        // Inicializa todos los punteros de 'next' a nulo.
        next.fill(nullptr);
    }

    // --- Destructor ---
    // Esencial para liberar la memoria de los hijos si usas punteros crudos (TrieNode*)
    // o para liberar la memoria del string 'str'.
    ~TrieNode() {
        // Liberar el string (si existe)
        delete str;
        // La liberación de los hijos se manejará usualmente por el destructor de la clase Trie
        // o por el sistema de smart pointers, pero si se usa 'TrieNode*' crudo, 
        // podrías necesitar un recorrido post-orden para eliminar (más seguro desde la clase Trie).
    }

    // --- Funciones Auxiliares  ---
    // Función estática para mapear un carácter (a-z, $) a un índice (0-26).
    static int char_to_index(char c);
};

#endif // TRIENODE_H