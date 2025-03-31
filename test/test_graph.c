#include "../src/gen_graph.h"
#include "test_graph.h"

// Fonction pour afficher les informations du graphe
void print_graph_info(graph_t *graph) {
  if (!graph) {
    printf("Graphe invalide!\n");
    return;
  }

  printf("Graphe avec %zu sommets et %zu arêtes\n", graph->num_vertices,
         graph->num_edges);
  printf("Format de la matrice: %s\n", gsl_spmatrix_uint_type(graph->matrix));

  // Affichage des arêtes
  printf("Liste des arêtes:\n");
  for (size_t i = 0; i < graph->num_vertices; i++) {
    size_t max_k = graph->matrix->p[i + 1];
    for (size_t k = graph->matrix->p[i]; k < max_k; k++) {
      size_t j = graph->matrix->i[k];
      enum dir_t dir = graph->matrix->data[k];
      if (dir != NO_EDGE &&
          i < j) { // Pour éviter d'afficher chaque arête deux fois
        printf("  (%zu, %zu) - Direction: %d\n", i, j, dir);
      }
    }
  }
}

// Création d'un graphe correspondant exactement à l'exemple du cahier des
// charges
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
