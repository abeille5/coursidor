#include "player.h"
#include <assert.h>
 
#define UNUSED(x) (void)(x)

static struct graph_t graph_player;
static unsigned int position_player;
static unsigned int position_opponent;
static const unsigned int color_player;
static const unsigned int color_opponent;

char const* get_player_name()
{
    return "Jean";
}

void initialize(unsigned int player_id, struct graph_t* graph)
{
    graph_player.type = graph->type;
    graph_player.num_vertices = graph->num_vertices;
    graph_player.num_edges = graph->num_edges;
    graph_player.num_objectives = graph->num_objectives;
    graph_player.t = gsl_spmatrix_uint_alloc((size_t)graph->num_vertices, (size_t)graph->num_vertices);

    int verif_copy_graphe = gsl_spmatrix_uint_memcpy(graph_player.t, graph->t); // TO FREE 1
    assert(verif_copy_graphe != 0);

    for (unsigned int i = 0; i<NUM_PLAYERS; i++) {
        graph_player.start[i] = graph->start[i];
    }

    graph_player.objectives = malloc(sizeof(vertex_t)); // TO FREE 2
    for (unsigned int j = 0; j<graph->num_objectives; j++) {
        graph_player.objectives[j] = graph->objectives[j];
    }

    UNUSED(player_id);
}

struct move_t play(const struct move_t previous_move)
{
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
}

void finalize()
{
    gsl_spmatrix_uint_free(graph_player.t); // FREED 1
    free(graph_player.objectives); // FREED 2
}

/*Dijkstra implementation*/

int cmp_length(unsigned int d1, unsigned int d2){
  //Retourne 1 si d1 < d2, 0 sinon
  if (d1==0) return 0;
  else if (d2==0) return 1;
  else return (d1<d2);
}

unsigned int extractMin(unsigned int* nonNoir, unsigned int* d){
  unsigned int min = graph_player.num_vertices;
  for (unsigned int i = 0;i<graph_player.num_vertices;i++)
    if (nonNoir[i]==0 && cmp_length(d[i], d[min]))
      min = i;
  return min;
}

void release(unsigned int x, unsigned int j, unsigned int length, unsigned int* d, unsigned int* parent, unsigned int* nonNoir){
  if (cmp_length(length, d[j])){
      d[j] = length;
      parent[j] = x;
    }
    nonNoir[x] = 1;
}

unsigned int ** dijkstra(unsigned int start, unsigned int* objectives, unsigned int nb_objectives){
  //Renvoie un tableau de la forme
  // [longueur d'un tableau, start, ..., end]
  
  unsigned int *d = calloc(graph_player.num_vertices, sizeof(unsigned int)); // 0 représente une distance infinie | TO BE FREE 3
  unsigned int *parent = calloc(graph_player.num_vertices, sizeof(unsigned int));
  for (unsigned int  i = 0; i<graph_player.num_vertices;i++){parent[i]=graph_player.num_vertices;} // le nombre de sommets représente l'absence de parent | TO BE FREE 4
  unsigned int *nonNoir = calloc(graph_player.num_vertices, sizeof(unsigned int)); // 0 signifie que le sommet est dans l'ensemble nonNoir | TO BE FREE 5
  for (unsigned int i = 0; i < graph_player.num_vertices; i++){
    unsigned int x = extractMin(nonNoir, d);
    unsigned int length = 0;
    for (unsigned int j = 0; j < graph_player.num_vertices;j++)
      release(x, j, length, d, parent, nonNoir);
  }
  unsigned int** ways = malloc(sizeof(unsigned int*)*nb_objectives); // TO BE FREE 6
  for (unsigned int k = 0; k < nb_objectives; k++){
    unsigned int *way = malloc(sizeof(unsigned int)*graph_player.num_vertices); // TO BE FREE 7
    way[0] = 0;
    way[1] = objectives[k];
    while (objectives[k]!=start){
      way[0] += 1;
      objectives[k] = parent[objectives[k]];
    }
    ways[k] = way;
    free(way);
  }
  free(d); //FREE 3
  free(parent); //FREE 4
  free(nonNoir); //FREE 5
  return ways;
}


/*---------*/

unsigned int max_lentgh_move(enum dir_t before, enum dir_t after)
{
    assert(before != 0 && after != 0)
    if (before == after) {
        return 3;
    }
    else if (abs((after-before)%6) == 1 || abs((after-before)%6) == 5) {
        return 2;
    }
    return 1;
}

"""
void outgoing_edge_list(enum dir_t before, unsigned int v, unsigned int *tab, unsigned int* dist) 
{
    int n = 0;
    for (int k = graph.t->p[v]; k<graph.t->p[v+1]; i++) { // p is an array that contains the starting indices of each column of i and data
        tab[n] = graph.t->i[k]; // i[k] est la destination après avoir fait le déplacement data[k]
        dist[n] = 1;
        n++;

        if (max_lentgh_move(before, (enum dir_t)graph.t->data[k]) == 2) {
            if (graph.t->data[graph.t->i[k]] == graph.t->data[k]) { // on cherche si depuis i[k] il est possible de refaire le déplacement data[k] : se déplacer colonne i[k] et regarder si data[k] est présent et à quel ligne
                tab[n] = //on ajoute le sommet qui résulte du déplacement data[k] depuis i[k]
            }
        }
        if (max_lentgh_move(before, (enum dir_t)graph.t->data[k]) == 3) {
            if (graph.t->data[i[k]] == before) { // il faut encore chercher si depuis la destination précédente il est possible de refaire le déplacement data[k]
                tab[n] = ... // à compléter
                dist[n] = 2;
            }
        }
    }
}
"""
