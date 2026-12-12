#include "Trie.h"
#include "TrieNode.h"
#include <iostream> // Para debugging o impresión de errores
#include <algorithm> // Para std::max, si es necesario

// Constructor
Trie::Trie(bool frequency_mode)
    : num_nodes(0), global_timestamp(0), use_frequency_variant(frequency_mode) {
    // Inicializa el nodo raíz. 
    // La raíz no tiene padre (nullptr) y su creación cuenta como 1 nodo.
    root = new TrieNode();
    num_nodes = 1;
}

// Función auxiliar privada para liberar la memoria (recorrido post-orden)
void Trie::delete_trie(TrieNode* node) {
    if (!node) {
        return;
    }

    // Recorre y elimina recursivamente a los hijos
    for (int i = 0; i < TrieNode::ALPHABET_SIZE; ++i) {
        if (node->next[i] != nullptr) {
            delete_trie(node->next[i]);
        }
    }
    
    // Elimina el nodo actual (el destructor de TrieNode se encarga de 'str')
    delete node;
}

// Destructor
Trie::~Trie() {
    delete_trie(root);
}

// 1. insert(w): Inserta la palabra
void Trie::insert(const std::string& w) {
    TrieNode* curr = root;

    for (char c : w) {
        int index;
        try {
            index = TrieNode::char_to_index(c);
        } catch (const std::out_of_range& e) {
            // Ignorar caracteres inválidos o manejar el error
            continue; 
        }

        if (curr->next[index] == nullptr) {
            // Crea un nuevo nodo si no existe
            curr->next[index] = new TrieNode(curr);
            num_nodes++;
        }
        curr = curr->next[index];
    }

    // 1. Marca el final de la palabra con el carácter '$'
    int terminal_index = TrieNode::char_to_index('$');
    if (curr->next[terminal_index] == nullptr) {
        // Crear el nodo terminal si no existe
        curr->next[terminal_index] = new TrieNode(curr);
        num_nodes++;
    }
    
    TrieNode* terminal_node = curr->next[terminal_index];
    
    // Marca como terminal y almacena el string
    terminal_node->is_terminal = true;
    
    // 2. Almacenar el string (si es la primera inserción del nodo terminal)
    if (terminal_node->str == nullptr) {
        // Asignar memoria para el string y copiar la palabra
        terminal_node->str = new std::string(w); 
    }
}


// 2. descend(v, c): Desciende un nodo
TrieNode* Trie::descend(TrieNode* v, char c) {
    if (v == nullptr) {
        return nullptr;
    }
    
    int index;
    try {
        index = TrieNode::char_to_index(c);
    } catch (const std::out_of_range& e) {
        return nullptr;
    }
    
    return v->next[index];
}


// 3. autocomplete(v): Retorna el mejor autocompletado
TrieNode* Trie::autocomplete(TrieNode* v) {
    if (v == nullptr) {
        return nullptr;
    }
    return v->best_terminal;
}


// 4. update_priority(v): Actualiza la prioridad y propaga el cambio
void Trie::update_priority(TrieNode* v) {
    if (v == nullptr || !v->is_terminal) {
        return; // Solo se actualiza en nodos terminales
    }
    
    long long new_priority = 0;

    // A. Actualizar la prioridad del nodo terminal 'v'
    if (use_frequency_variant) {
        // Variante Frecuencia: Sumarle uno al priority
        v->priority += 1;
    } else {
        // Variante Reciente: Asignar un nuevo timestamp
        global_timestamp++;
        v->priority = global_timestamp;
    }
    
    new_priority = v->priority;

    // B. Propagar el cambio hacia la raíz
    TrieNode* current = v;

    // El nodo terminal 'v' siempre es el 'best_terminal' de sí mismo, con su propia prioridad.
    current->best_terminal = v;
    current->best_priority = new_priority;

    // Itera hacia el padre para actualizar los mejores de cada subárbol
    while (current->parent != nullptr) {
        TrieNode* parent = current->parent;

        // Comprueba si el hijo recién actualizado tiene una mejor prioridad que la actual del padre
        if (new_priority > parent->best_priority) {
            // Actualizar best_priority y best_terminal para el padre
            parent->best_priority = new_priority;
            parent->best_terminal = v; // El mejor sigue siendo 'v'
            current = parent;
        } else {
            // La best_priority del padre es mayor o igual, se detiene la propagación
            break; 
        }
    }
}


// Función para obtener el numero de nodos del trie
long long Trie::get_num_nodes() const {
    return num_nodes;
}

// Función para obtener la raiz del trie
TrieNode* Trie::get_root() const {
    return root;
}

// Función para obtener el booleano que indica si el trie utiliza la variante Frecuencia
bool Trie::get_use_frequency_variant() const {
    return use_frequency_variant;
}