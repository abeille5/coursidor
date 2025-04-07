#include "gen_graph.h"
#include "move.h"
#include "player.h"
#include <dlfcn.h>
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void initialize_player(void *handle, unsigned int player_id,
                       struct graph_t *graph) {
  void (*initialize)(unsigned int, struct graph_t *);
  initialize =
      (void (*)(unsigned int, struct graph_t *))dlsym(handle, "initialize");

  if (initialize) {
    initialize(player_id, graph);

  } else {
    fprintf(stderr, "Error: could not find initialize function.\n");
    exit(EXIT_FAILURE);
  }
}

struct move_t play_move(void *handle, struct move_t previous_move) {
  struct move_t (*play)(const struct move_t);
  play = (struct move_t (*)(const struct move_t))dlsym(handle, "play");

  if (play) {
    return play(previous_move);

  } else {
    fprintf(stderr, "Error: could not find play function.\n");
    exit(EXIT_FAILURE);
  }
}

void finalize_player(void *handle) {
  void (*finalize)();
  finalize = (void (*)())dlsym(handle, "finalize");

  if (finalize) {
    finalize();

  } else {
    fprintf(stderr, "Error: could not find finalize function.\n");
    exit(EXIT_FAILURE);
  }
}

int main(int argc, char *argv[]) {
  if (argc < 3) {
    fprintf(stderr, "Usage: %s <player1.so> <player2.so>\n", argv[0]);
    return EXIT_FAILURE;
  }

  int size = 0;
  enum graph_type_t type = TRIANGULAR;
  int max_round = 5;
  int opt;

  while ((opt = getopt(argc, argv, "m:t:M:")) != -1) {
    switch (opt) {
    case 'm':
      size = atoi(optarg);
      break;
    case 't':
      type = atoi(optarg);
      break;
    case 'M':
      max_round = atoi(optarg);
      break;
    default:
      fprintf(stderr,
              "Usage: %s [-s seed] [-p players] [-c game_mode] [-d 1 for "
              "display]\n",
              argv[0]);
      exit(EXIT_FAILURE);
    }
  }

  // Load players
  void *player1_handle = dlopen(argv[1], RTLD_LAZY);
  void *player2_handle = dlopen(argv[2], RTLD_LAZY);
  if (!player1_handle || !player2_handle) {
    fprintf(stderr, "Error loading player shared libraries.\n");
    return EXIT_FAILURE;
  }

  // Initialize game graph here
  struct graph_t *graph = graph_create_triangular(2);

  initialize_player(player1_handle, BLACK, graph);
  initialize_player(player2_handle, WHITE, graph);

  char const *(*name)() =
      (char const *(*)())dlsym(player1_handle, "get_player_name");
  printf("name : %s\n", name());

  struct move_t previous_move = {.t = NO_TYPE, .c = NO_COLOR, .m = 0};
  struct move_t movetu;
  int i = 0;
  while (i < 5) {
    movetu = play_move(player1_handle, previous_move);
    previous_move = movetu;
    printf("move : %d, type : %d, player : %d\n", movetu.m, movetu.t, movetu.c);
    i++;
  }

  // Finalize players
  finalize_player(player1_handle);
  // finalize_player(player2_handle);

  // Clean up
  gsl_spmatrix_uint_free(graph->t);
  dlclose(player1_handle);
  dlclose(player2_handle);

  return 0;
}