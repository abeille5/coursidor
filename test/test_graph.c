#include "../src/gen_graph.h"
#include <stdio.h>



void export_graph_to_dot(struct graph_t* graph, const char* filename) {
  FILE* f = fopen(filename, "w");
  if (!f) return;

  // Header du fichier DOT
  fprintf(f, "digraph G {\n");
  fprintf(f, "  node [shape=circle];\n");
  
  // Pour chaque sommet
  for (size_t i = 0; i < graph->num_vertices; i++) {
      // Parcours des arêtes sortantes
      for (size_t j = 0; j < graph->num_vertices; j++) {
          unsigned int val = gsl_spmatrix_uint_get(graph->t, i, j);
          if (val > 0) {
              // Définir la couleur selon la direction
              const char* color;
              switch(val) {
                  case E:  color = "blue";    break; // Est
                  case SE: color = "green";   break; // Sud-Est
                  case SW: color = "red";     break; // Sud-Ouest
                  case W:  color = "orange";  break; // Ouest
                  case NW: color = "purple";  break; // Nord-Ouest
                  case NE: color = "brown";   break; // Nord-Est
                  default: color = "black";   break;
              }
              fprintf(f, "  %zu -> %zu [color=\"%s\",label=\"%u\"];\n", 
                      i, j, color, val);
          }
      }
  }
  fprintf(f, "}\n");
  fclose(f);
}


// Création d'un graphe correspondant exactement à l'exemple du sujet
struct graph_t *create_example_graph() {
  struct graph_t *graph = graph_create(4);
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
  struct graph_t *example = create_example_graph();
  print_graph_info(example);

  printf("\n=== Matrice d'adjacence du graphe de l'exemple ===\n");
  print_adjacency_matrix(example);

  graph_destroy(example);
}

void create_graph_test() {
  // Test de création d'un graphe triangular
  printf("\n=== Test du graphe triangular ===\n");
  struct graph_t *triangular = graph_create_triangular(2);
  print_graph_info(triangular);

  // Afficher la matrice d'adjacence complète
  printf("\n=== Matrice d'adjacence du graphe triangular ===\n");
  print_adjacency_matrix(triangular);

  export_graph_to_dot(triangular, "graph.dot");

  system("dot -Tpng graph.dot -o graph.png");
  graph_destroy(triangular);
}


/**
#ifdef TEST_GRAPH_MAIN
int main() {
  // Test avec le graphe de l'exemple
  printf("=== Test du graphe de l'exemple ===\n");
  struct graph_t *example = create_example_graph();
  print_graph_info(example);

  printf("\n=== Matrice d'adjacence du graphe de l'exemple ===\n");
  print_adjacency_matrix(example);

  graph_destroy(example);

  // Test de création d'un graphe triangular
  printf("\n=== Test du graphe triangular ===\n");
  struct graph_t *triangular = graph_create_triangular(2);
  print_graph_info(triangular);

  // Afficher la matrice d'adjacence complète
  printf("\n=== Matrice d'adjacence du graphe triangulaire ===\n");
  print_adjacency_matrix(triangular);

  graph_destroy(triangular);

  // Test de création d'un graphe cyclique
  printf("\n=== Test du graphe cyclique ===\n");
  struct graph_t *cyclic = graph_create_cyclic(5);
  print_graph_info(cyclic);
  graph_destroy(cyclic);

  // Test de création d'un graphe troué
  printf("\n=== Test du graphe troué ===\n");
  struct graph_t *holed = graph_create_holed(6);
  print_graph_info(holed);
  graph_destroy(holed);

  return 0;
}
#endif
*/