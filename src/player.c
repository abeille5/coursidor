#include "player.h"
#include "player2.h"
#include <assert.h>
#include <stdlib.h>
#include "gen_graph.h"

#define UNUSED(x) (void)(x)

typedef struct {
  int q;
  int r;
} hexa_pos;

static struct graph_t graph_player;
static hexa_pos position_player;
static hexa_pos position_opponent;
static const unsigned int color_player;
static const unsigned int color_opponent;


void build_index_to_hex_table(hexa_pos *table, int m) {
  unsigned int idx = 0;
  // On part du centre et on ajoute les sommets avec les coordonnées en faisant des spirales autour du centre
  for (int radius = 0; radius < m; radius++) {
    int q = 0, r = -radius;
    const int dq[6] = {1, 1, 0, -1, -1, 0};
    const int dr[6] = {0, 1, 1, 0, -1, -1};

    for (int dir = 0; dir < 6; dir++) {
      for (int step = 0; step < radius; step++) {
        if (idx >= graph_player.num_vertices) return;
        table[idx].q = q;
        table[idx].r = r;
        q += dq[dir];
        r += dr[dir];
        idx++;
      }
    }
  }
  // On ajoute le centre
  if (idx < graph_player.num_vertices) {
    table[idx].q = 0;
    table[idx].r = 0;
  }
}


// Pour utiliser : 
// hexa_pos *index_to_hex = malloc(num_vertices * sizeof(hexa_pos));
// build_index_to_hex_table(table, m) {
// hex_pos pos_i = index_to_hex[i] pour récupérer les coordonnées du sommet i

int hexagonal_distance(int i, int j, hexa_pos *index_to_hex)
{
  int qi = index_to_hex[i].q;
  int ri = index_to_hex[i].r;
  int qj = index_to_hex[j].q;
  int rj = index_to_hex[j].r;
  if (abs(qi-qj) > abs(ri-rj) && abs(qi-qj) > abs((qi+ri)-(qj+rj))) {
    return abs(qi-qj);
  }
  else if (abs(ri-rj) > abs(qi-qj) && abs(ri-rj) > abs((qi+ri)-(qj+rj))) {
    return abs(ri-rj);
  }
  else {
    return abs((qi+ri)-(qj+rj));
  }
}

void fill_heuristique(int ** heuristique, hexa_pos *index_to_hex) {
  int m = graph_player.num_vertices;
  for (int i = 0; i<m; i++) {
    for (int j = 0; j<m; j++) {
      heuristique[i][j] = hexagonal_distance(i,j, index_to_hex);
    }
  }
}



char const *get_player_name() { return "Jean"; }

void initialize(unsigned int player_id, struct graph_t *graph) {
  graph_player.type = graph->type;
  graph_player.num_vertices = graph->num_vertices;
  graph_player.num_edges = graph->num_edges;
  graph_player.num_objectives = graph->num_objectives;
  graph_player.t = gsl_spmatrix_uint_alloc((size_t)graph->num_vertices,(size_t)graph->num_vertices);
  
  graph_ensure_csr_format(&graph_player);

  int verif_copy_graphe =
      gsl_spmatrix_uint_memcpy(graph_player.t, graph->t);
  assert(verif_copy_graphe == 0);



  for (unsigned int i = 0; i < NUM_PLAYERS; i++) {
    graph_player.start[i] = graph->start[i];
  }

  graph_player.objectives = malloc(sizeof(vertex_t) * graph->num_objectives);
  for (unsigned int j = 0; j < graph->num_objectives; j++) {
    graph_player.objectives[j] = graph->objectives[j];
  }

  UNUSED(player_id);
  UNUSED(color_player);
  UNUSED(color_opponent);
  UNUSED(position_player);
  UNUSED(position_opponent);
}

struct move_t play(const struct move_t previous_move) {
  /*
  assert(previous_move.player_color_t == color_opponent);
  if (previous_move.t == 1) {
      //place the wall in the graph player
  }
  else if (previous_move.t == 2) {
      //change the position_opponent
  }
  unsigned int * path_player_to_obj =  dijkstra(position_player, )
  unsigned int * path_opponent_to_obj = dijkstra(position_opponent, )

  return previous_move;
  */
  struct move_t m = {.m = previous_move.m + 1, .t = previous_move.t};
  if (previous_move.c == 0)
    m.c = 1;
  else
    m.c = 0;
  return m;
}

void finalize() {
  gsl_spmatrix_uint_free(graph_player.t); // FREED 1
  free(graph_player.objectives);          // FREED 2
}

/*Dijkstra implementation*/

int cmp_length(unsigned int d1, unsigned int d2) {
  // Retourne 1 si d1 < d2, 0 sinon (rappelons que 0 équivaut dans notre cadre à
  // l'infini)
  if (d1 == 0)
    return 0;
  else if (d2 == 0)
    return 1;
  else
    return (d1 < d2);
}

unsigned int extractMin(unsigned int *noir, unsigned int *d, int n) {
  // Retourne l'indice du minimum dans le tableau d et l'indique comme noir dans le tableau noir
  unsigned int min = 0;
  while (noir[min] != 0)
    min += 1;
  for (unsigned int i = min; (int)i < n; i++) {
    if (noir[i] == 0 && cmp_length(d[i], d[min]))
      min = i;
  }
  noir[min] = 1;
  return min;
}

void release(unsigned int x, unsigned int j, unsigned int length,
             unsigned int *d, unsigned int *parent, unsigned int *noir) {
  if (cmp_length(length, d[j])) {
    d[j] = length;
    parent[j] = x;
  }
  noir[x] = 1;
}

unsigned int direction(vertex_t a, vertex_t b) {
  int b_cpy = b;
  unsigned int ind_deb = graph_player.t->i[graph_player.t->p[a]];
  unsigned int ind_fin = graph_player.t->i[graph_player.t->p[a + 1]];
  for (unsigned int k = ind_deb; k < ind_fin; k++) {
    if (graph_player.t->i[k] == b_cpy)
      return graph_player.t->data[graph_player.t->i[k]];
  }
  return 0;
}

/*---------*/

unsigned int max_lentgh_move(enum dir_t before, enum dir_t after) {
  assert(before != 0 && after != 0);
  if (before == after) {
    return 3;
  } else if (abs(((int)after - (int)before) % 6) == 1 ||
             abs(((int)after - (int)before) % 6) == 5) {
    return 2;
  }
  return 1;
}

void outgoing_edge_list(enum dir_t before, unsigned int v, vertex_t *tab,
                        unsigned int *dist) {
  int n = 0;
  for (int k = graph_player.t->p[v]; k < graph_player.t->p[v + 1];
       k++) { // Parcours les sommet accessibles depuis v
    tab[n] =
        graph_player.t->i[k]; // Tableau représentant les sommets accessibles
    dist[n] = 1; // Tableau représentant la distance aux sommets acessibles
    n++;

    // On regarde si le mouvement d'avant permet de continuer d'avancer à un
    // sommet suivant s1
    if (max_lentgh_move(before, (enum dir_t)graph_player.t->data[k]) == 2) {
      // On parcours les sommets accessibles de s1
      unsigned int next_v = graph_player.t->i[k];
      for (int j = graph_player.t->p[next_v]; j < graph_player.t->p[next_v + 1];
           j++) {
        // Si le mouvement pour atteindre ce sommet est le même que le mouvement
        // utilisé pour atteindre v,
        //  on rajoute le sommet s1 à la liste des sommets accessible
        if (graph_player.t->data[j] == graph_player.t->data[k]) {
          tab[n] = graph_player.t->i[j];
          dist[n] = 2;
          n++;
        }
      }
    }

    // De même pour les sommets acessibles avec 3 mouvements successifs
    if (max_lentgh_move(before, (enum dir_t)graph_player.t->data[k]) == 3) {
      unsigned int next_v = graph_player.t->i[k];
      for (int j = graph_player.t->p[next_v]; j < graph_player.t->p[next_v + 1];
           j++) {
        if (graph_player.t->data[j] == before) {
          tab[n] = graph_player.t->i[j];
          dist[n] = 3;
          n++;
        }
      }
    }
  }
  // On rempli l'information dans des pointeurs
}

/*
unsigned int **dijkstra(unsigned int start, unsigned int *objectives,
                        unsigned int nb_objectives) {
  // Renvoie un tableau de la forme
  //  [longueur d'un tableau, start, ..., end]

  unsigned int *d = calloc(
      graph_player.num_vertices,
      sizeof(unsigned int)); // 0 représente une distance infinie | TO BE FREE 3
  vertex_t *parent =
      calloc(graph_player.num_vertices,
             sizeof(vertex_t)); // le nombre de sommets représente l'absence de
                                // parent | TO BE FREE 4
  vertex_t *noir =
      calloc(graph_player.num_vertices,
             sizeof(vertex_t)); // 0 signifie que le sommet est dans l'ensemble
                                // nonNoir | TO BE FREE 5
  for (unsigned int i = 0; i < graph_player.num_vertices; i++) {
    unsigned int x = extractMin(noir, d, graph_player.num_vertices);
    unsigned int *dist =
        malloc(sizeof(unsigned int) *
               10); // tableau des distances des sommets | TO BE FREE 6
    vertex_t *vertices = malloc(sizeof(vertex_t) * 10); // TO BE FREE 7
    outgoing_edge_list(
        direction(position_player, x), x, vertices,
        dist); // Récupération des arcs allant vers les sommets possibles
    for (unsigned int j = 0; j < 10; j++)
      release(x, vertices[j], dist[j], d, parent, noir);
    free(dist);     // FREE 6
    free(vertices); // FREE 7
  }
  unsigned int **ways =
      malloc(sizeof(unsigned int *) * nb_objectives); // TO BE FREE 8
  for (vertex_t k = 0; k < nb_objectives; k++) {
    vertex_t *way =
        malloc(sizeof(vertex_t) * graph_player.num_vertices); // TO BE FREE 9
    way[0] = 0;
    way[1] = objectives[k];
    while (objectives[k] != start) {
      way[0] += 1;
      objectives[k] = parent[objectives[k]];
    }
    ways[k] = way;
    free(way);
  }
  free(d);      // FREE 3
  free(parent); // FREE 4
  free(noir);   // FREE 5
  return ways;
}*/
