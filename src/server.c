#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>
#include "graph.h"
#include "move.h"
#include "player.h"

void initialize_player(void *handle, unsigned int player_id, struct graph_t *graph) {
    void (*initialize)(unsigned int, struct graph_t*);
    initialize = (void (*)(unsigned int, struct graph_t*)) dlsym(handle, "initialize");


    if (initialize) {
        initialize(player_id, graph);


    } else {
        fprintf(stderr, "Error: could not find initialize function.\n");
        exit(EXIT_FAILURE);
    }
}

struct move_t play_move(void *handle, struct move_t previous_move) {
    struct move_t (*play)(const struct move_t);
    play = (struct move_t (*)(const struct move_t)) dlsym(handle, "play");


    if (play) {
        return play(previous_move);


    } else {
        fprintf(stderr, "Error: could not find play function.\n");
        exit(EXIT_FAILURE);
    }
}

void finalize_player(void *handle) {
    void (*finalize)();
    finalize = (void (*)()) dlsym(handle, "finalize");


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

    // Load players
    void *player1_handle = dlopen(argv[1], RTLD_LAZY);
    void *player2_handle = dlopen(argv[2], RTLD_LAZY);
    if (!player1_handle || !player2_handle) {
        fprintf(stderr, "Error loading player shared libraries.\n");
        return EXIT_FAILURE;
    }

    // Initialize game graph here
    struct graph_t graph;
    graph.num_vertices = 10; // Example value
    graph.num_edges = 20;    // Example value
    graph.t = gsl_spmatrix_uint_alloc(graph.num_vertices, graph.num_vertices);
    // Fill graph with example edges...

    // Initialize players
    initialize_player(player1_handle, BLACK, &graph);
    initialize_player(player2_handle, WHITE, &graph);

    //struct move_t current_move = { .t = NO_TYPE, .c = NO_COLOR, .m = 0 };

    /* Game loop
    int i=0;
    while (i < 5) {
        current_move = play_move(player1_handle, current_move);
        if (is_invalid(current_move) || is_game_over()) break;
        current_move = play_move(player2_handle, current_move);
        if (is_invalid(current_move) || is_game_over()) break;
    }*/

    // Finalize players
    finalize_player(player1_handle);
    finalize_player(player2_handle);

    // Clean up
    gsl_spmatrix_uint_free(graph.t);
    dlclose(player1_handle);
    dlclose(player2_handle);

    return 0;
}