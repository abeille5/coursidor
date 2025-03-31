#include "test_graph.c"
#include "test_player.c"
#include <assert.h>
#include <stdio.h>

int main() {
  printf("TEST GRAPH\n");
  // Test avec le graphe de l'exemple
  printf("=== Test du graphe de l'exemple ===\n");
  graph_t *example = create_example_graph();
  print_graph_info(example);

  printf("\n=== Matrice d'adjacence du graphe de l'exemple ===\n");
  print_adjacency_matrix(example);

  graph_destroy(example);

  // Test de création d'un graphe triangulaire
  printf("\n=== Test du graphe hexagonal ===\n");
  graph_t *hexagonal = graph_create_hexagonal(2);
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
  printf("TEST PLAYER\n");
  get_player_name_test();
  initialize_test();
  finalize_test();
  cmp_length_test();
  extractMin_test();
  release_test();
  dijkstra_test();
  max_lentgh_move_test();
  outgoing_edge_list_test();
  return 0;
}
