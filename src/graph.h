#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "graph.h"

#include <gsl/gsl_spmatrix.h>

// Les directions des arêtes
enum direction { NO_EDGE = 0, NW = 1, NE = 2, E = 3, SE = 4, SW = 5, W = 6 };

// Structure pour représenter un graphe
typedef struct {
  gsl_spmatrix_uint *matrix; // Matrice d'adjacence (toujours au format CSR)
  size_t num_vertices;       // Nombre de sommets
  size_t num_edges;          // Nombre d'arêtes
                             // Autres attributs selon les besoins
} graph_t;

// Fonctions pour manipuler le graphe
graph_t *graph_create(size_t num_vertices);
void graph_destroy(graph_t *graph);
bool graph_add_edge(graph_t *graph, size_t from, size_t to, enum direction dir);
bool graph_remove_edge(graph_t *graph, size_t from, size_t to);
enum direction graph_get_edge_direction(graph_t *graph, size_t from, size_t to);
bool graph_has_edge(graph_t *graph, size_t from, size_t to);

// Fonction pour s'assurer que la matrice est au format CSR
void graph_ensure_csr_format(graph_t *graph);

// Fonctions pour créer différents types de graphes
graph_t *graph_create_hexagonal(size_t m);
// graph_t *graph_create_cyclic(size_t m);
// graph_t *graph_create_holed(size_t m);

// Fonctions pour parcourir le graphe
size_t *graph_get_neighbors(graph_t *graph, size_t vertex, size_t *count);
bool graph_has_path(graph_t *graph, size_t from, size_t to);

// Fonction pour afficher la matrice d'adjacence complète
void print_adjacency_matrix(graph_t *graph);

#endif // GRAPH_H