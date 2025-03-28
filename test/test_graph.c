#include "../src/graph.h"
#include <stdio.h>

// Fonction pour afficher les informations du graphe
void print_graph_info(graph_t *graph) {
    if (!graph) {
        printf("Graphe invalide!\n");
        return;
    }
    
    printf("Graphe avec %zu sommets et %zu arêtes\n", graph->num_vertices, graph->num_edges);
    printf("Format de la matrice: %s\n", gsl_spmatrix_uint_type(graph->matrix));
    
    // Affichage des arêtes
    printf("Liste des arêtes:\n");
    for (size_t i = 0; i < graph->num_vertices; i++) {
        size_t max_k = graph->matrix->p[i+1];
        for (size_t k = graph->matrix->p[i]; k < max_k; k++) {
            size_t j = graph->matrix->i[k];
            enum direction dir = graph->matrix->data[k];
            if (dir != NO_EDGE && i < j) { // Pour éviter d'afficher chaque arête deux fois
                printf("  (%zu, %zu) - Direction: %d\n", i, j, dir);
            }
        }
    }
}

// Création d'un graphe correspondant exactement à l'exemple du cahier des charges
graph_t *create_example_graph() {
    graph_t *graph = graph_create(4);
    if (!graph) return NULL;
    
    // Ajout des arêtes selon la matrice d'exemple
    // t = [[ 0 3 4 0 ]
    //      [ 6 0 0 4 ]
    //      [ 1 0 0 3 ]
    //      [ 0 1 6 0 ]]
    
    graph_add_edge(graph, 0, 1, E);   // t[0][1] = 3 (E)
    graph_add_edge(graph, 0, 2, SE);  // t[0][2] = 4 (SE)
    graph_add_edge(graph, 1, 3, SE);  // t[1][3] = 4 (SE)
    graph_add_edge(graph, 2, 3, E);   // t[2][3] = 3 (E)
    
    // Note: Les arêtes correspondantes dans l'autre sens sont automatiquement ajoutées
    // par graph_add_edge (par exemple, t[1][0] = 6 (W) est l'opposé de t[0][1] = 3 (E))
    
    graph_ensure_csr_format(graph);
    
    return graph;
}

int main() {

    // Test avec le graphe de l'exemple
    printf("=== Test du graphe de l'exemple ===\n");
    graph_t *example = create_example_graph();
    print_graph_info(example);
    
    printf("\n=== Matrice d'adjacence du graphe de l'exemple ===\n");
    print_adjacency_matrix(example);
    
    graph_destroy(example);

    // Test de création d'un graphe triangulaire
    printf("\n=== Test du graphe hexagonal ===\n");
    graph_t *hexagonal = graph_create_hexagonal(3);
    print_graph_info(hexagonal);

    // Afficher la matrice d'adjacence complète
    printf("\n=== Matrice d'adjacence du graphe triangulaire ===\n");
    print_adjacency_matrix(hexagonal);

    graph_destroy(hexagonal);
    
    /*
    // Test de création d'un graphe cyclique
    printf("\n=== Test du graphe cyclique ===\n");
    graph_t *cyclic = graph_create_cyclic(5);
    print_graph_info(cyclic);
    graph_destroy(cyclic);
    
    // Test de création d'un graphe troué
    printf("\n=== Test du graphe troué ===\n");
    graph_t *holed = graph_create_holed(6);
    print_graph_info(holed);
    graph_destroy(holed);
    */
    
    return 0;
}