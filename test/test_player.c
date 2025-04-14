#include "../src/gen_graph.h"
#include "../src/graph.h"
#include "../src/our_player.h"
#include "../src/player.h"
#include <assert.h>

#ifndef INF
#define INF 1000000
#endif

void get_player_name_test() {
    printf("Test %s ", __func__);

    const char *c = get_player_name();
    assert(c != NULL);

    printf("OK\n");
};

void initialize_test() {

};

void finalize_test() {

};

void cmp_length_test() {
    printf("Test %s ", __func__);
    unsigned int a = 3;
    unsigned int b = 4;
    unsigned int c = INF; // inf
    assert(cmp_length(a, b) != 0);
    assert(cmp_length(a, a) == 0);
    assert(cmp_length(b, a) == 0);
    assert(cmp_length(a, c) != 0);
    assert(cmp_length(c, a) == 0);
    printf("OK\n");
};

void extractMin_test() {
    printf("Test %s ", __func__);
    unsigned int *couleur = malloc(10 * sizeof(unsigned int));
    unsigned int *d = malloc(10 * sizeof(unsigned int));
    unsigned int *h = malloc(10 * sizeof(unsigned int));
    int n = 10;

    for (int i = 0; i < n; i++) {
        couleur[i] = 1;
        h[i] = 0;
    }
    d[0] = 6;
    d[1] = 5;
    d[2] = 3;
    d[3] = 1;
    d[4] = 2;
    d[5] = 2;
    d[6] = 12;
    d[7] = 7;
    d[8] = INF; // inf
    d[9] = 5;

    unsigned int r;

    r = extractMin(couleur, d, h, n);
    couleur[r] = 2;
    assert(r == 3 && couleur[3] == 2);
    r = extractMin(couleur, d, h, n);
    couleur[r] = 2;
    assert(r == 4 && couleur[4] == 2);
    r = extractMin(couleur, d, h, n);
    couleur[r] = 2;
    assert(r == 5 && couleur[5] == 2);
    r = extractMin(couleur, d, h, n);
    couleur[r] = 2;
    assert(r == 2 && couleur[2] == 2);
    r = extractMin(couleur, d, h, n);
    couleur[r] = 2;
    assert(r == 1 && couleur[1] == 2);
    r = extractMin(couleur, d, h, n);
    couleur[r] = 2;
    assert(r == 9 && couleur[9] == 2);
    r = extractMin(couleur, d, h, n);
    couleur[r] = 2;
    assert(r == 0 && couleur[0] == 2);
    r = extractMin(couleur, d, h, n);
    couleur[r] = 2;
    assert(r == 7 && couleur[7] == 2);
    r = extractMin(couleur, d, h, n);
    couleur[r] = 2;
    assert(r == 6 && couleur[6] == 2);
    r = extractMin(couleur, d, h, n);
    couleur[r] = 2;
    assert(r == 8 && couleur[8] == 2);
    free(couleur);
    free(d);
    free(h);
    printf("OK\n");
};

void release_test() {
    printf("Test %s ", __func__);
    unsigned int *d = malloc(5 * sizeof(unsigned int));
    unsigned int *parent = malloc(5 * sizeof(unsigned int));
    unsigned int *couleur = malloc(5 * sizeof(unsigned int));

    d[0] = 1;
    d[1] = 2;
    d[2] = 1;
    d[3] = 4;
    d[4] = 1;

    parent[0] = 0;
    parent[1] = 2;
    parent[2] = 3;
    parent[3] = 1;
    parent[4] = 3;

    couleur[0] = 2;
    couleur[1] = 2;
    couleur[2] = 0;
    couleur[3] = 0;
    couleur[4] = 1;

    release(4, 3, 2, d, parent, couleur);

    assert(couleur[3] = 1);

    assert(parent[3] = 4);

    assert(d[4] = 1);
    assert(d[3] = 3);

    free(d);
    free(parent);
    free(couleur);
    printf("OK\n");
};

void is_in_dir_test() {
    printf("Test %s ", __func__);

    struct graph_t *g = graph_create(9);
    struct edge_t edge;

    for (int i = 1; i < 7; i++) {
        edge = (struct edge_t){0, i};
        graph_add_edge(g, edge, (unsigned int)i);
    }

    edge = (struct edge_t){1, 7};
    graph_add_edge(g, edge, 1);

    edge = (struct edge_t){7, 8};
    graph_add_edge(g, edge, 1);

    graph_ensure_csr_format(g);

    initialize(0, g);

    for (unsigned int d = 1; d < 7; d++) {
        assert(is_in_dir(0, d, d, 3) != 0);
        assert(is_in_dir(0, d, (d + 1) % NUM_DIRS, 3) == 0);
    }

    assert(is_in_dir(0, 7, 1, 3) != 0);
    assert(is_in_dir(0, 7, 2, 3) == 0);

    assert(is_in_dir(0, 8, 1, 3) != 0);
    assert(is_in_dir(0, 8, 2, 3) == 0);

    finalize();
    printf("OK\n");
}

void direction_test() {
    printf("Test %s", __func__);

    struct graph_t *g = graph_create(9);
    struct edge_t edge;

    for (int i = 1; i < 7; i++) {
        edge = (struct edge_t){0, i};
        graph_add_edge(g, edge, (unsigned int)i);
    }

    edge = (struct edge_t){1, 7};
    graph_add_edge(g, edge, 1);

    edge = (struct edge_t){7, 8};
    graph_add_edge(g, edge, 1);

    graph_ensure_csr_format(g);

    initialize(0, g);

    for (unsigned int d = 1; d < 7; d++) {
        assert(direction(0, d) == d);
    }

    assert(direction(0, 7) == 1);

    assert(direction(0, 8) == 1);

    finalize();

    printf("OK\n");
}

void A_star_test() {
    printf("Test %s ", __func__);

    struct graph_t *g = graph_create(6);
    struct edge_t edge;

    edge = (struct edge_t){0, 1};
    graph_add_edge(g, edge, 6);

    edge = (struct edge_t){0, 2};
    graph_add_edge(g, edge, 5);

    edge = (struct edge_t){1, 3};
    graph_add_edge(g, edge, 5);

    edge = (struct edge_t){2, 3};
    graph_add_edge(g, edge, 6);

    edge = (struct edge_t){1, 5};
    graph_add_edge(g, edge, 2);

    edge = (struct edge_t){3, 4};
    graph_add_edge(g, edge, 1);

    graph_ensure_csr_format(g);
    initialize(0, g);

    unsigned int *c = A_star(0, 4);

    assert(c[0] == 4);
    assert(c[1] == 4);
    assert(c[2] == 3);
    assert(c[3] == 1 || c[3] == 2);
    assert(c[4] == 0);

    free(c);
    finalize();
    printf("OK\n");
};

void max_length_move_test() {
    printf("Test %s ", __func__);
    enum dir_t d1 = 1;
    enum dir_t d2 = 2;
    enum dir_t d3 = 3;
    enum dir_t d4 = 4;
    enum dir_t d5 = 5;
    enum dir_t d6 = 6;
    assert(max_lentgh_move(d1, d1) == 3);
    assert(max_lentgh_move(d1, d2) == 2);
    assert(max_lentgh_move(d1, d6) == 2);
    assert(max_lentgh_move(d1, d3) == 1);
    assert(max_lentgh_move(d1, d4) == 1);
    assert(max_lentgh_move(d1, d5) == 1);
    printf("OK\n");
};

void is_empty_color_test() {
    printf("Test %s ", __func__);
    unsigned int *couleur = malloc(3 * sizeof(unsigned int));
    couleur[0] = 1;
    couleur[1] = 0;
    couleur[2] = 2;
    assert(is_empty_color(couleur, 0, 3) == 0);
    assert(is_empty_color(couleur, 1, 3) == 0);
    assert(is_empty_color(couleur, 2, 3) == 0);

    couleur[0] = 0;

    assert(is_empty_color(couleur, 1, 3) != 0);

    couleur[2] = 0;

    assert(is_empty_color(couleur, 2, 3) != 0);

    free(couleur);
    printf("OK\n");
}

void outgoing_edge_list_test() {

};