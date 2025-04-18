#include "gen_graph.h"
#include "move.h"
#include "player.h"
#include <dlfcn.h>
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

void initialize_player(void *handle, unsigned int player_id, struct graph_t *graph) {
    void (*initialize)(unsigned int, struct graph_t *);
    initialize = (void (*)(unsigned int, struct graph_t *))dlsym(handle, "initialize");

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

int is_game_over(int obj[][4]) {
    for (int i = 0; i < 2; i++) {
        int nb = 1;
        for (int j = 0; j < 4; j++) {
            if (obj[i][j] == 0) {
                nb = 0;
                break;
            }
        }
        if (nb == 1)
            return i;
    }
    return -1;
}

int random_player() {
    return rand() % 2;
}

void *switch_player(void *current, void *p1, void *p2) {
    if (current == p1)
        return p2;
    return p1;
}

int on_obj(struct graph_t *t, struct move_t move) {
    for (unsigned int i = 0; i < t->num_objectives; i++) {
        if (t->objectives[i] == move.m) {
            return i;
        }
    }
    return -1;
}

int main(int argc, char *argv[]) {
    srand(time(NULL));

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
                    "Usage: %s [-m width] [-t type] [-M max round] <player1.so> "
                    "<player2.so>\n",
                    argv[0]);
            exit(EXIT_FAILURE);
        }
    }

    // Check if we have enough arguments after options
    if (argc - optind < 2) {
        fprintf(stderr,
                "Usage: %s [-m width] [-t type] [-M max round] <player1.so> "
                "<player2.so>\n",
                argv[0]);
        return EXIT_FAILURE;
    }

    max_round++;
    type++;
    size++;

    // Load players - use optind to get the first non-option argument
    void *player1_handle = dlopen(argv[optind], RTLD_LAZY);
    void *player2_handle = dlopen(argv[optind + 1], RTLD_LAZY);
    if (!player1_handle || !player2_handle) {
        fprintf(stderr, "Error loading player shared libraries.\n");
        return EXIT_FAILURE;
    }

    int spot[2][4] = {{0, 0, 0, 0}, {0, 0, 0, 0}};

    // Initialize game graph here
    struct graph_t *graph = graph_create_triangular(5);
    struct graph_t *graph_p1 = graph_create_triangular(5);
    struct graph_t *graph_p2 = graph_create_triangular(5);

    int first_player = random_player();
    void *current_player;
    if (first_player == 0) {
        initialize_player(player1_handle, BLACK, graph_p1);
        initialize_player(player2_handle, WHITE, graph_p2);
        current_player = player1_handle;
    } else {
        initialize_player(player1_handle, WHITE, graph_p1);
        initialize_player(player2_handle, BLACK, graph_p2);
        current_player = player2_handle;
    }

    char const *(*name)() = (char const *(*)())dlsym(player1_handle, "get_player_name");
    printf("name : %s\n", name());

    struct edge_t edge1 = {.fr = 0, .to = 1};
    struct edge_t edge2 = {.fr = 1, .to = 2};

    struct move_t current_move = {.t = NO_TYPE, .c = NO_COLOR, .m = 0, .e = {edge1, edge2}};
    int i = 0;
    while (i < 5) {
        current_move = play_move(current_player, current_move);
        printf("move : %d, type : %d, player : %d\n", current_move.m, current_move.t,
               current_move.c);
        if (current_move.t == 1) {
            graph_remove_edge(graph, current_move.e[0]);
            graph_remove_edge(graph, current_move.e[1]);
        } else if ((current_move.t == 2) && (on_obj(graph, current_move) != -1)) {
            if (current_player == player1_handle) {
                spot[0][on_obj(graph, current_move)] = 1;
            } else {
                spot[1][on_obj(graph, current_move)] = 1;
            }
        }
        if (is_game_over(spot) != -1)
            break;
        current_player = switch_player(current_player, player1_handle, player2_handle);
        i++;
    }

    // Finalize players
    finalize_player(player1_handle);
    finalize_player(player2_handle);

    // Clean up
    graph_destroy(graph);
    dlclose(player1_handle);
    dlclose(player2_handle);

    return 0;
}
