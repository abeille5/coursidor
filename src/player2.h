#ifndef _CORS_PLAYER2_H_
#define _CORS_PLAYER2_H_

#include "graph.h"
#include "move.h"


typedef struct hexa_pos{
  int q;
  int r;
} hexa_pos;

void build_index_to_hex_table(hexa_pos *table, int m);

int hexagonal_distance(int i, int j, hexa_pos *index_to_hex);

void fill_heuristique(unsigned int * heuristique, unsigned int n, hexa_pos *index_to_hex);

int cmp_length(unsigned int d1, unsigned int d2);

unsigned int extractMin(unsigned int *noir, unsigned int *d, unsigned int * heuristique, int n) 

void release(unsigned int x, unsigned int j, unsigned int length,
             unsigned int *d, unsigned int *parent, unsigned int *nonNoir);

unsigned int direction(vertex_t a, vertex_t b);

unsigned int max_lentgh_move(enum dir_t before, enum dir_t after);

void outgoing_edge_list(enum dir_t before, unsigned int v, vertex_t *tab,
                        unsigned int *dist);

unsigned int **dijkstra(unsigned int start, unsigned int *objectives,
                        unsigned int nb_objectives);

#endif // _CORS_PLAYER2_H_
