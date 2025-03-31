#include "gen_graph.h"
#include <string.h>

// Création d'un graphe vide
graph_t *graph_create(size_t num_vertices) {
  graph_t *graph = malloc(sizeof(graph_t));
  if (!graph)
    return NULL;

  graph->matrix = gsl_spmatrix_uint_alloc(num_vertices, num_vertices);
  if (!graph->matrix) {
    free(graph);
    return NULL;
  }

  graph->num_vertices = num_vertices;
  graph->num_edges = 0;

  return graph;
}

// Libération des ressources d'un graphe
void graph_destroy(graph_t *graph) {
  if (graph) {
    if (graph->matrix) {
      gsl_spmatrix_uint_free(graph->matrix);
    }
    free(graph);
  }
}

// Ajout d'une arête au graphe
bool graph_add_edge(graph_t *graph, size_t from, size_t to, enum dir_t dir) {
  if (!graph || from >= graph->num_vertices || to >= graph->num_vertices ||
      dir == NO_EDGE) {
    return false;
  }

  // On vérifie si l'arête existe déjà
  if (gsl_spmatrix_uint_get(graph->matrix, from, to) != NO_EDGE) {
    return false;
  }

  // On ajoute l'arête dans les deux sens (graphe non dirigé)
  gsl_spmatrix_uint_set(graph->matrix, from, to, dir);
  gsl_spmatrix_uint_set(graph->matrix, to, from, opposite_dir(dir));

  graph->num_edges++;
  return true;
}

// Suppression d'une arête du graphe
bool graph_remove_edge(graph_t *graph, size_t from, size_t to) {
  if (!graph || from >= graph->num_vertices || to >= graph->num_vertices) {
    return false;
  }

  // On vérifie si l'arête existe
  if (gsl_spmatrix_uint_get(graph->matrix, from, to) == NO_EDGE) {
    return false;
  }

  // On supprime l'arête dans les deux sens
  gsl_spmatrix_uint_set(graph->matrix, from, to, NO_EDGE);
  gsl_spmatrix_uint_set(graph->matrix, to, from, NO_EDGE);

  graph->num_edges--;
  return true;
}

// Obtenir la direction d'une arête
enum dir_t graph_get_edge_direction(graph_t *graph, size_t from, size_t to) {
  if (!graph || from >= graph->num_vertices || to >= graph->num_vertices) {
    return NO_EDGE;
  }
  return gsl_spmatrix_uint_get(graph->matrix, from, to);
}

// Vérifier si une arête existe
bool graph_has_edge(graph_t *graph, size_t from, size_t to) {
  if (!graph || from >= graph->num_vertices || to >= graph->num_vertices) {
    return false;
  }
  return gsl_spmatrix_uint_get(graph->matrix, from, to) != NO_EDGE;
}

// Conversion de la matrice au format CSR
void graph_ensure_csr_format(graph_t *graph) {
  if (strcmp(gsl_spmatrix_uint_type(graph->matrix), "CSR") != 0) {
    gsl_spmatrix_uint *csr =
        gsl_spmatrix_uint_compress(graph->matrix, GSL_SPMATRIX_CSR);
    gsl_spmatrix_uint_free(graph->matrix);
    graph->matrix = csr;
  }
}

// Création d'un pavage hexagonal de largeur m
graph_t *graph_create_hexagonal(size_t m) {
  size_t num_vertices = 3 * m * m - 3 * m + 1;
  size_t num_edges = 9 * m * m - 15 * m + 6;
  size_t num_row = 2 * m - 1;

  graph_t *graph = graph_create(num_vertices);
  if (!graph)
    return NULL;

  // Ajout des arêtes pour la moitié du haut du pavage
  size_t vertex = 0;
  for (size_t row = 0; row < m - 1; row++) {
    for (size_t col = 0; col < m + row; col++) {
      size_t current = vertex++;

      // Arête horizontale (vers l'est)
      if (col < m + row - 1) {
        graph_add_edge(graph, current, current + 1, E);
      }

      // Arête diagonale (vers le sud-est)
      graph_add_edge(graph, current, current + m + 1, SE);

      // Arête diagonale (vers le sud-ouest)
      graph_add_edge(graph, current, current + m, SW);
    }
  }

  // Ajout des arêtes pour la ligne du milieu du pavage
  for (size_t col = 0; col < num_row; col++) {
    size_t current = vertex++;

    // Arête horizontale (vers l'est)
    if (col < num_row - 1) {
      graph_add_edge(graph, current, current + 1, E);
    }
  }

  // Ajout des arêtes pour la moitié du bas du pavage
  for (size_t row = m - 1; row < num_row; row++) {
    for (size_t col = 0; col < m + num_row - row; col++) {
      size_t current = vertex++;

      // Arête horizontale (vers l'est)
      if (col < 3 * m - 2 - row - 1) {
        graph_add_edge(graph, current, current + 1, E);
      }

      // Arête diagonale (vers le nord-est)
      graph_add_edge(graph, current, current - m, NE);

      // Arête diagonale (vers le nord-ouest)
      graph_add_edge(graph, current, current - m - 1, NW);
    }
  }

  // Vérification du nombre d'arêtes ajoutées
  if (graph->num_edges != num_edges) {
    printf("Erreur: Nombre d'arêtes ajoutées (%zu) différent du nombre attendu "
           "(%zu)\n",
           graph->num_edges, num_edges);
  }

  graph_ensure_csr_format(graph);
  return graph;
}

// Obtenir les voisins d'un sommet
size_t *graph_get_neighbors(graph_t *graph, size_t vertex, size_t *count) {
  if (!graph || vertex >= graph->num_vertices || !count) {
    *count = 0;
    return NULL;
  }

  // On s'assure que la matrice est au format CSR pour une itération efficace
  graph_ensure_csr_format(graph);

  // Comptage du nombre de voisins
  *count = 0;
  size_t max_k = graph->matrix->p[vertex + 1];
  for (size_t k = graph->matrix->p[vertex]; k < max_k; k++) {
    if (graph->matrix->data[k] != NO_EDGE) {
      (*count)++;
    }
  }

  if (*count == 0)
    return NULL;

  // Allocation du tableau de voisins
  size_t *neighbors = malloc(*count * sizeof(size_t));
  if (!neighbors) {
    *count = 0;
    return NULL;
  }

  // Remplissage du tableau
  size_t idx = 0;
  for (size_t k = graph->matrix->p[vertex]; k < max_k; k++) {
    if (graph->matrix->data[k] != NO_EDGE) {
      neighbors[idx++] = graph->matrix->i[k];
    }
  }

  return neighbors;
}

// Implémentation d'un algorithme de parcours en largeur pour vérifier si un
// chemin existe
bool graph_has_path(graph_t *graph, size_t from, size_t to) {
  if (!graph || from >= graph->num_vertices || to >= graph->num_vertices) {
    return false;
  }

  // Cas trivial
  if (from == to)
    return true;

  // Tableau pour marquer les sommets visités
  bool *visited = calloc(graph->num_vertices, sizeof(bool));
  if (!visited)
    return false;

  // File pour le parcours en largeur
  size_t *queue = malloc(graph->num_vertices * sizeof(size_t));
  if (!queue) {
    free(visited);
    return false;
  }

  size_t front = 0, rear = 0;

  // On ajoute le sommet de départ à la file
  queue[rear++] = from;
  visited[from] = true;

  bool path_found = false;

  // Parcours en largeur
  while (front < rear && !path_found) {
    size_t current = queue[front++];

    // Récupération des voisins
    size_t neighbor_count;
    size_t *neighbors = graph_get_neighbors(graph, current, &neighbor_count);

    if (neighbors) {
      for (size_t i = 0; i < neighbor_count; i++) {
        size_t neighbor = neighbors[i];

        if (neighbor == to) {
          path_found = true;
          break;
        }

        if (!visited[neighbor]) {
          visited[neighbor] = true;
          queue[rear++] = neighbor;
        }
      }

      free(neighbors);
    }
  }

  free(visited);
  free(queue);

  return path_found;
}

// Fonction pour afficher la matrice d'adjacence complète
void print_adjacency_matrix(graph_t *graph) {
  if (!graph) {
    printf("Graphe invalide!\n");
    return;
  }

  printf("Matrice d'adjacence (%zu x %zu):\n", graph->num_vertices,
         graph->num_vertices);

  // Afficher les indices des colonnes
  printf("   ");
  for (size_t j = 0; j < graph->num_vertices; j++) {
    printf("%2zu ", j);
  }
  printf("\n");

  // Ligne de séparation
  printf("   ");
  for (size_t j = 0; j < graph->num_vertices; j++) {
    printf("---");
  }
  printf("\n");

  // Afficher chaque ligne de la matrice
  for (size_t i = 0; i < graph->num_vertices; i++) {
    printf("%2zu |", i); // Indice de ligne

    for (size_t j = 0; j < graph->num_vertices; j++) {
      // Récupérer la valeur de la matrice au format CSR
      unsigned int val = NO_EDGE;

      // Parcourir les éléments non nuls de la ligne i
      size_t max_k = graph->matrix->p[i + 1];
      for (size_t k = graph->matrix->p[i]; k < max_k; k++) {
        size_t col = graph->matrix->i[k];
        if (col == j) {
          val = graph->matrix->data[k];
          break;
        }
      }

      printf("%2u ", val);
    }
    printf("\n");
  }
}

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

#ifdef EXE
int main() { return 0; }
#endif