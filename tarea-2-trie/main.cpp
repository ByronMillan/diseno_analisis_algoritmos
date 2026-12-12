#include "Trie.h"
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <chrono>
#include <cmath>

/// Estructura para almacenar los puntos del gráfico de memoria
struct MemoryData {
    long long inserted_words;
    double normalized_nodes;
};

/// @brief Función para el experimento sobre consumo de memoria
/// @param trie Trie del experimento
/// @param filename Nombre del archivo donde se trabajará
/// @param results Resultados del experimento
void run_memory_experiment(Trie* trie, const std::string& filename, std::vector<MemoryData>& results) {
    std::ifstream file(filename);
    std::string word;
    
    long long current_word_count = 0;
    long long total_chars_inserted = 0;
    
    // El set de potencias de 2 a medir (hasta 2^17)
    std::vector<long long> measure_points;
    for (int i = 0; i <= 17; ++i) {
        measure_points.push_back(1LL << i); // 2^i
    }
    
    int measure_index = 0;
    
    while (std::getline(file, word)) {
        if (word.empty()) continue;

        // 1. Inserción
        trie->insert(word);
        
        // 2. Actualización de Contadores
        current_word_count++;
        total_chars_inserted += word.length() + 1; // +1 por el carácter especial '$'

        // 3. Medición Condicional
        if (measure_index < measure_points.size() && current_word_count == measure_points[measure_index]) {
            long long nodes = trie->get_num_nodes();
            double normalized = (double)nodes / total_chars_inserted;
            
            results.push_back({current_word_count, normalized});
            
            std::cout << "Midiendo en i=" << current_word_count << ": Nodos normalizados = " << normalized << "\n";
            measure_index++;
        }
    }
    
    // 4. Medición Final (en N = 2^18)
    // El dataset tiene 2^18 palabras. Si el bucle procesó 2^18 palabras:
    if (current_word_count == (1LL << 18)) { 
        long long nodes = trie->get_num_nodes();
        double normalized = (double)nodes / total_chars_inserted;
        
        results.push_back({current_word_count, normalized});
        std::cout << "Midiendo en N=" << current_word_count << ": Nodos normalizados = " << normalized << "\n";
    }
}

// Tamaño del dataset N = 2^18 = 262144
const long long N_TOTAL = 1LL << 18; 
// Número de grupos M = 16
const int M_GROUPS = 16;
// Tamaño de cada grupo N/M = 2^14 = 16384
const long long GROUP_SIZE = N_TOTAL / M_GROUPS;

// Estructura para almacenar los puntos del gráfico de tiempo
struct TimeData {
    long long initial_word_index; // Palabra inicial del bloque (0, 16384, 32768, ...)
    double normalized_time;       // Tiempo (ms) / Caracteres del bloque
};

/// @brief Función para el experimento sobre tiempo de inserción
/// @param trie Trie del experimento
/// @param filename Nombre del archivo donde se trabajará
/// @param results Resultados del experimento
void run_time_experiment(Trie* trie, const std::string& filename, std::vector<TimeData>& results) {
    std::ifstream file(filename);
    std::string word;

    long long current_word_count = 0;
    
    // Contadores para el bloque actual
    long long block_char_count = 0;
    long long block_start_index = 0;
    
    // Inicio de la medición del primer bloque
    auto block_start_time = std::chrono::high_resolution_clock::now();

    while (std::getline(file, word)) {
        if (word.empty()) continue;

        // 1. Inserción de la palabra
        trie->insert(word); 
        
        // 2. Actualización de contadores
        current_word_count++;
        block_char_count += word.length() + 1; // +1 por el carácter '$'

        // 3. Medición y reinicio del bloque
        // Se ejecuta si se ha llenado el tamaño del grupo (16384)
        if (current_word_count % GROUP_SIZE == 0) {
            
            // a. Finalizar cronometraje del bloque
            auto block_end_time = std::chrono::high_resolution_clock::now();
            auto duration_ms = std::chrono::duration_cast<std::chrono::microseconds>(block_end_time - block_start_time).count() / 1000.0;
            
            // b. Calcular la métrica normalizada
            double normalized_time = duration_ms / block_char_count; 

            // c. Almacenar resultados
            results.push_back({block_start_index, normalized_time});
            
            std::cout << "Bloque " << (current_word_count / GROUP_SIZE) 
                      << " (Índice " << block_start_index << "): Tiempo normalizado = " 
                      << normalized_time << " ms/char\n";

            // d. Reiniciar para el siguiente bloque
            if (current_word_count < N_TOTAL) {
                block_char_count = 0;
                block_start_index = current_word_count;
                block_start_time = std::chrono::high_resolution_clock::now(); // Reiniciar cronómetro
            }
        }
    }
}

/// @brief Función para cargar un archivo e insertar las palabras en el trie
/// @param trie Trie donde se insertarán las palabras
/// @param filename Nombre del archivo a cargar
void load_and_insert(Trie* trie, const std::string& filename) {
    std::ifstream file(filename);
    std::string word;

    while (std::getline(file, word)) {
        if (!word.empty()) {
            trie->insert(word);
        }
    }
}

// Estructura para almacenar los puntos de medición del gráfico de autocompletado
struct AutocompleteData {
    long long written_words;
    double percentage_written;
};

// Estructura para almacenar los resultados sobre la comparación de tiempos
struct FinalTimeResults {
    std::string dataset_name;
    std::string variant;
    double total_ms;
    double time_per_word_ms;
    double time_per_char_ms;
};

/// @brief Función para el experimento sobre análisis del autocompletado
/// @param trie Trie de la simulación
/// @param sim_file Nombre del archivo donde se realizará la simulación
/// @param results Resultados de los porcentajes escritos
/// @param final_time_comparison Resultados de los tiempos normalizados
void run_autocomplete_analysis(Trie* trie, const std::string& sim_file, std::vector<AutocompleteData>& results, std::vector<FinalTimeResults>& final_time_comparison) {
    // Variables para el bucle de simulación
    long long total_chars_written = 0;
    long long total_chars_possible = 0;
    long long current_word_index = 0;
    
    // Potencias de 2 a medir (hasta L=2^22)
    std::vector<long long> measure_points; // Similar a 4.1, pero hasta 2^21 y L
    for (int i = 0; i <= 22; ++i) {
        measure_points.push_back(1LL << i); // 2^i
    }

    int measure_index = 0;

    std::ifstream file(sim_file);
    std::string w;

    // --- CRONOMETRAJE ---
    auto start_time = std::chrono::high_resolution_clock::now();

    while (file >> w) {

        if (w.empty()) continue;

        std::string w_clean;
        try {
            for (char c : w) {
                // Usar la misma lógica try/catch que insert usa para validar caracteres
                TrieNode::char_to_index(c); // Esto lanza out_of_range si es inválido
                w_clean += c;
            }
        } catch (const std::out_of_range& e) {
            // Ignorar o registrar si se limpió algún caracter. No es un error crítico.
        }

        if (w_clean.empty()) continue; 

        long long word_len = w_clean.length();
        long long chars_to_write = word_len; // Asumimos que escribirá toda la palabra

        TrieNode* current_node = trie->get_root();
        
        // --- SIMULACIÓN LETRA POR LETRA ---
        for (int i = 0; i < word_len; ++i) {
            char c = w_clean[i];
            
            // 1. Descenso: simular el tecleo
            current_node = trie->descend(current_node, c);
            
            if (current_node == nullptr) {
                // Caso A: No existe el prefijo. chars_to_write sigue siendo word_len. Rompe.
                break; 
            }
            
            // 2. Autocompletado
            TrieNode* recommendation_node = trie->autocomplete(current_node);

            if (recommendation_node != nullptr && recommendation_node->str != nullptr) {
                // Verificar si la recomendación es la palabra actual 'w'
                if (*recommendation_node->str == w_clean) {
                    // Caso B: Éxito en autocompletado.
                    // El usuario solo escribió (i + 1) letras
                    chars_to_write = i + 1; 
                    goto end_of_word_simulation; // Salir de la simulación letra por letra
                }
            }
        }
        
        end_of_word_simulation: // Etiqueta para el 'goto'

        // --- ACTUALIZACIÓN Y MÉTRICAS ---
        
        // 1. Actualizar métricas totales
        total_chars_written += chars_to_write;
        total_chars_possible += word_len;
        current_word_index++;

        // 2. Actualizar Prioridad (solo si la palabra fue encontrada/completada con éxito)
        if (current_node != nullptr) {
            TrieNode* terminal_node = trie->descend(current_node, '$');
            if (terminal_node != nullptr) {
                trie->update_priority(terminal_node);
            }
        }

        // 3. Medición Condicional (para el gráfico de ahorro)
        if (measure_index < measure_points.size() && current_word_index == measure_points[measure_index]) {
            double percentage = ((double)total_chars_written / total_chars_possible) * 100.0;
            results.push_back({current_word_index, percentage});
            measure_index++;
        }
    }
    
    // --- MEDICIÓN FINAL DE TIEMPO ---
    auto end_time = std::chrono::high_resolution_clock::now();

    // 1. Tiempo Total
    auto total_microseconds = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time).count();
    double total_ms = total_microseconds / 1000.0;

    const long long num_words = current_word_index;
    const long long num_chars = total_chars_possible;

    // 2. Tiempo Normalizado por Palabra
    double time_per_word = (num_words > 0) ? (total_ms / num_words) : 0.0;

    // 3. Tiempo Normalizado por Carácter
    double time_per_char = (num_chars > 0) ? (total_ms / num_chars) : 0.0;

    FinalTimeResults current_run = {
        sim_file, 
        trie->get_use_frequency_variant() ? "Frecuencia" : "Reciente",
        total_ms, 
        time_per_word, 
        time_per_char
    };

    final_time_comparison.push_back(current_run);
}

/// @brief Función para los tests simples
void test_simple_cases() {
    std::cout << "--- VALIDACION DE CASOS SIMPLES ---\n\n";

    std::vector<std::string> words = {"casa", "casar", "casona", "cabra", "casamiento"};

    // =========================================================
    // 1. Variante por Frecuencia (frequency_mode = true)
    // =========================================================
    std::cout << "1. PRUEBA DE VARIANTE POR FRECUENCIA\n";
    Trie trie_freq(true); // Inicializa en modo Frecuencia

    // Inserción
    for (const auto& w : words) {
        trie_freq.insert(w);
    }

    // Simulaciones de Acceso
    trie_freq.insert("casar");        // Frecuencia: casar=2, otros=1
    trie_freq.update_priority(trie_freq.descend(trie_freq.get_root(), 'c')->next[TrieNode::char_to_index('a')]->next[TrieNode::char_to_index('s')]->next[TrieNode::char_to_index('a')]->next[TrieNode::char_to_index('r')]->next[TrieNode::char_to_index('$')]);

    trie_freq.insert("casona");       // Frecuencia: casona=2
    trie_freq.update_priority(trie_freq.descend(trie_freq.get_root(), 'c')->next[TrieNode::char_to_index('a')]->next[TrieNode::char_to_index('s')]->next[TrieNode::char_to_index('o')]->next[TrieNode::char_to_index('n')]->next[TrieNode::char_to_index('a')]->next[TrieNode::char_to_index('$')]);

    trie_freq.insert("casona");       // Frecuencia: casona=3 (GANADOR)
    trie_freq.update_priority(trie_freq.descend(trie_freq.get_root(), 'c')->next[TrieNode::char_to_index('a')]->next[TrieNode::char_to_index('s')]->next[TrieNode::char_to_index('o')]->next[TrieNode::char_to_index('n')]->next[TrieNode::char_to_index('a')]->next[TrieNode::char_to_index('$')]);

    // Prueba de autocompletado para prefijo "cas"
    TrieNode* prefix_node_cas = trie_freq.descend(trie_freq.get_root(), 'c');
    prefix_node_cas = trie_freq.descend(prefix_node_cas, 'a');
    prefix_node_cas = trie_freq.descend(prefix_node_cas, 's');

    TrieNode* recommendation_freq = trie_freq.autocomplete(prefix_node_cas);
    std::cout << "Recomendación para 'cas': " << (recommendation_freq && recommendation_freq->str ? *recommendation_freq->str : "N/A") << "\n";
    // Debería ser 'casona'

    // =========================================================
    // 2. Variante por Reciente (frequency_mode = false)
    // =========================================================
    std::cout << "\n2. PRUEBA DE VARIANTE POR RECIENTE\n";
    Trie trie_recent(false); // Inicializa en modo Reciente

    // Inserción
    for (const auto& w : words) {
        trie_recent.insert(w);
    }
    
    TrieNode* n_cabra = trie_recent.descend(trie_recent.get_root(), 'c')->next[TrieNode::char_to_index('a')]->next[TrieNode::char_to_index('b')]->next[TrieNode::char_to_index('r')]->next[TrieNode::char_to_index('a')]->next[TrieNode::char_to_index('$')];
    TrieNode* n_casamiento = trie_recent.descend(trie_recent.get_root(), 'c')->next[TrieNode::char_to_index('a')]->next[TrieNode::char_to_index('s')]->next[TrieNode::char_to_index('a')]->next[TrieNode::char_to_index('m')]->next[TrieNode::char_to_index('i')]->next[TrieNode::char_to_index('e')]->next[TrieNode::char_to_index('n')]->next[TrieNode::char_to_index('t')]->next[TrieNode::char_to_index('o')]->next[TrieNode::char_to_index('$')];
    TrieNode* n_casa = trie_recent.descend(trie_recent.get_root(), 'c')->next[TrieNode::char_to_index('a')]->next[TrieNode::char_to_index('s')]->next[TrieNode::char_to_index('a')]->next[TrieNode::char_to_index('$')];

    // 1. Acceder a 'cabra' (Timestamp = 1).
    trie_recent.update_priority(n_cabra); 

    // 2. Acceder a 'casamiento' (Timestamp = 2).
    trie_recent.update_priority(n_casamiento); 

    // 3. Acceder a 'casa' (Timestamp = 3) (GANADOR).
    trie_recent.update_priority(n_casa); 

    // Prueba de autocompletado para prefijo "ca"
    TrieNode* prefix_node_ca = trie_recent.descend(trie_recent.get_root(), 'c');
    prefix_node_ca = trie_recent.descend(prefix_node_ca, 'a');

    TrieNode* recommendation_recent = trie_recent.autocomplete(prefix_node_ca);
    std::cout << "Recomendación para 'ca': " << (recommendation_recent && recommendation_recent->str ? *recommendation_recent->str : "N/A") << "\n";
    // Debería ser 'casa'

    std::cout << "\n--- FIN DE VALIDACION ---\n";
}

// Estructura para los resultados del experimento de autocompletado
struct AutocompleteSeries {
    std::string dataset_name;
    std::string variant_name; // "Frecuencia" o "Reciente"
    std::vector<AutocompleteData> points;
};

/// @brief Función para guardar resultados del experimento de memoria
/// @param memory_results Resultados
void save_memory_results(const std::vector<MemoryData>& memory_results) {
    std::ofstream outfile("memory_results.csv");

    outfile << "Inserted_Words,Normalized_Nodes\n";

    for (const auto& points : memory_results) {
        outfile << points.inserted_words << ","
                << points.normalized_nodes << "\n";
    }

    outfile.close();
    std::cout << "Datos de consumo de memoria guardados en memory_results.csv";
}

/// @brief Función para guardar resultados del experimento de tiempo
/// @param time_results Resultados
void save_time_results(const std::vector<TimeData>& time_results) {
    std::ofstream outfile("time_results.csv");

    outfile << "Initial_Word_Index,Normalized_Time\n";

    for (const auto& points : time_results) {
        outfile << points.initial_word_index << ","
                << points.normalized_time << "\n";
    }

    outfile.close();
    std::cout << "Datos de tiempo de inserción guardados en time_results.csv";
}

/// @brief Función para guardar resultados del experimento de autocompletado
/// @param all_savings Resultados
void save_autocomplete_results(const std::vector<AutocompleteSeries>& all_savings) {
    std::ofstream outfile("autocomplete_savings.csv");

    // Escribir el encabezado del archivo
    outfile << "Dataset,Variant,Words_Written,Percentage_Written\n";

    for (const auto& series : all_savings) {
        for (const auto& point : series.points) {
            outfile << series.dataset_name << ","
                    << series.variant_name << ","
                    << point.written_words << ","
                    << point.percentage_written << "\n";
        }
    }
    
    outfile.close();
    std::cout << "Datos de ahorro de autocompletado guardados en autocomplete_savings.csv\n";
}

/// @brief Función para guardar resultados sobre la comparación de tiempos normalizados
/// @param final_time_comparison Resultados
void save_final_time_comparison(const std::vector<FinalTimeResults>& final_time_comparison) {
    std::ofstream outfile("final_time_comparison.csv");

    outfile << "Dataset_Name,Variant,Total,Time_Per_Word,Time_Per_Char\n";

    for (const auto& points : final_time_comparison) {
        outfile << points.dataset_name << ","
                << points.variant << ","
                << points.total_ms << ","
                << points.time_per_word_ms << ","
                << points.time_per_char_ms << "\n";
    }

    outfile.close();
    std::cout << "Datos de comparación final de tiempo guardados en final_time_comparison.csv";
}

/// @brief Función principal que inicia la experimentación y guarda los resultados en archivos CSV.
int main() {
    test_simple_cases();
    
    std::cout << "\n--- EXPERIMENTO 1: CONSUMO DE MEMORIA ---\n";
    std::vector<MemoryData> memory_results;
    Trie trie_mem(true);
    run_memory_experiment(&trie_mem, "datasets/words.txt", memory_results);
    save_memory_results(memory_results);
    
    std::cout << "\n--- EXPERIMENTO 2: TIEMPO DE INSERCIÓN ---\n";
    std::vector<TimeData> time_results;
    Trie trie_time(true);
    run_time_experiment(&trie_time, "datasets/words.txt", time_results);
    save_time_results(time_results);
    

    std::cout << "\n--- EXPERIMENTO 3: ANÁLISIS DE AUTOCOMPLETADO ---\n";
    std::vector<FinalTimeResults> final_time_comparison;
    const std::vector<std::string> datasets = {"datasets/wikipedia.txt", "datasets/random.txt", "datasets/random_with_distribution.txt"};
    const std::string initial_dataset = "datasets/words.txt";

    std::vector<AutocompleteSeries> all_autocomplete_savings;

    for (const auto& dataset : datasets) {
        std::cout << "-> Corriendo simulación para: " << dataset << "\n";
        
        std::cout << "   - Variante Frecuencia...\n";
        Trie trie_freq_sim(true);
        load_and_insert(&trie_freq_sim, initial_dataset);

        std::vector<AutocompleteData> freq_data; 
        run_autocomplete_analysis(&trie_freq_sim, dataset, freq_data, final_time_comparison);

        all_autocomplete_savings.push_back({dataset, "Frecuencia", freq_data});


        std::cout << "   - Variante Reciente...\n";
        Trie trie_recent_sim(false); 
        load_and_insert(&trie_recent_sim, initial_dataset);

        std::vector<AutocompleteData> recent_data; // Para el gráfico de ahorro
        run_autocomplete_analysis(&trie_recent_sim, dataset, recent_data, final_time_comparison);

        all_autocomplete_savings.push_back({dataset, "Reciente", recent_data});
    }

    save_autocomplete_results(all_autocomplete_savings);
    save_final_time_comparison(final_time_comparison);

    return 0;
}

