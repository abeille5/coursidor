#include "../src/gen_graph.h"
#include <stdio.h>

// Création d'un graphe correspondant exactement à l'exemple du sujet
graph_t *create_example_graph() {
  graph_t *graph = graph_create(4);
  if (!graph)
    return NULL;

  // Ajout des arêtes selon la matrice d'exemple
  // t = [[ 0 3 4 0 ]
  //      [ 6 0 0 4 ]
  //      [ 1 0 0 3 ]
  //      [ 0 1 6 0 ]]

  graph_add_edge(graph, 0, 1, E);  // t[0][1] = 3 (E)
  graph_add_edge(graph, 0, 2, SE); // t[0][2] = 4 (SE)
  graph_add_edge(graph, 1, 3, SE); // t[1][3] = 4 (SE)
  graph_add_edge(graph, 2, 3, E);  // t[2][3] = 3 (E)

  // Note: Les arêtes correspondantes dans l'autre sens sont automatiquement
  // ajoutées par graph_add_edge (par exemple, t[1][0] = 6 (W) est l'opposé de
  // t[0][1] = 3 (E))

  graph_ensure_csr_format(graph);

  return graph;
}

void create_example_graph_test() {
  // Test avec le graphe de l'exemple
  printf("=== Test du graphe de l'exemple ===\n");
  graph_t *example = create_example_graph();
  print_graph_info(example);

  printf("\n=== Matrice d'adjacence du graphe de l'exemple ===\n");
  print_adjacency_matrix(example);

  graph_destroy(example);
}

void create_graph_test() {
  // Test de création d'un graphe hexagonal
  printf("\n=== Test du graphe hexagonal ===\n");
  graph_t *hexagonal = graph_create_hexagonal(2);
  print_graph_info(hexagonal);

  // Afficher la matrice d'adjacence complète
  printf("\n=== Matrice d'adjacence du graphe hexagonal ===\n");
  print_adjacency_matrix(hexagonal);

  graph_destroy(hexagonal);
}

/**
#ifdef TEST_GRAPH_MAIN
int main() {
  // Test avec le graphe de l'exemple
  printf("=== Test du graphe de l'exemple ===\n");
  graph_t *example = create_example_graph();
  print_graph_info(example);

  printf("\n=== Matrice d'adjacence du graphe de l'exemple ===\n");
  print_adjacency_matrix(example);

  graph_destroy(example);

  // Test de création d'un graphe hexagonal
  printf("\n=== Test du graphe hexagonal ===\n");
  graph_t *hexagonal = graph_create_hexagonal(2);
  print_graph_info(hexagonal);

  // Afficher la matrice d'adjacence complète
  printf("\n=== Matrice d'adjacence du graphe triangulaire ===\n");
  print_adjacency_matrix(hexagonal);

  graph_destroy(hexagonal);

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

  return 0;
}
#endif
*/