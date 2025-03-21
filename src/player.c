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

struct tree{
  unsigned int value;
  struct tree *next;
};

struct tree* make_tree(struct graph_t* graph){
  struct tree* start = {0, NULL};
  for (unsigned int i = 1; i < graph->num_vertices; i++){
    continue;
  }
  return NULL;
}

unsigned int * dijkstra(unsigned int start, unsigned int end){
  //Renvoie un tableau de la forme
  // [longueur d'une tableau, start, ..., end]
  
  unsigned int *d = malloc(sizeof(unsigned int)*graph_player.num_vertices);
  unsigned int *parent = malloc(sizeof(unsigned int)*graph_player.num_vertices);
  struct tree *nonNoir = make_tree(&graph_player);
  for (unsigned int i = 0; i < graph_player.num_vertices; i++){
    unsigned int x = 0;//extractMin(nonNoir);
    for (unsigned int j = 0; j < graph_player.num_vertices;j++)
      //release(x, j, d, parent, graph_player.t, nonNoir);
      continue;
  }
  unsigned int *way = malloc(sizeof(unsigned int)*graph_player.num_vertices);
  way[1] = start;
  while (start!=end){
    way[0] += 1;
    end = parent[end];
  }
  return way;
}

/*---------*/


