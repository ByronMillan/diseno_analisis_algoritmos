#include "TrieNode.h"
#include <stdexcept> 
#include <cctype>    

// Implementación de la función estática para mapear un carácter a un índice
// El alfabeto es de 27 caracteres: a-z (0-25) y '$' (26).
int TrieNode::char_to_index(char c) {
    // 1. Manejo del carácter especial de fin de palabra
    if (c == '$') {
        return ALPHABET_SIZE - 1; // Retorna 26 (ya que ALPHABET_SIZE = 27)
    }
    
    char lower_c = c; // Asumiendo que el dataset está en minúsculas

    // 2. Manejo de las letras 'a' a 'z'
    if (lower_c >= 'a' && lower_c <= 'z') {
        // Mapeo: 'a' -> 0, 'b' -> 1, ..., 'z' -> 25
        return lower_c - 'a';
    }

    // 3. Manejo de caracteres inesperados
    // Si encuentra un carácter que no es ni letra ni '$'
    throw std::out_of_range("Caracter invalido para el alfabeto del Trie.");
}