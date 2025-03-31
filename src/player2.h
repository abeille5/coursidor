#ifndef _CORS_PLAYER2_H_
#define _CORS_PLAYER2_H_

#include "graph.h"
#include "move.h"

int cmp_length(unsigned int d1, unsigned int d2);

unsigned int extractMin(unsigned int *nonNoir, unsigned int *d, int n);

void release(unsigned int x, unsigned int j, unsigned int length,
             unsigned int *d, unsigned int *parent, unsigned int *nonNoir);

unsigned int direction(vertex_t a, vertex_t b);

unsigned int max_lentgh_move(enum dir_t before, enum dir_t after);

void outgoing_edge_list(enum dir_t before, unsigned int v, vertex_t *tab,
                        unsigned int *dist);

unsigned int **dijkstra(unsigned int start, unsigned int *objectives,
                        unsigned int nb_objectives);

#endif // _CORS_PLAYER2_H_
