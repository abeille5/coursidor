#include "player.h"
#include "gen_graph.h"
#include "our_player.h"
#include <assert.h>
#include <stdlib.h>

#define UNUSED(x) (void)(x)

#ifndef INF
#define INF 10000000
#endif // INF

enum couleur_t {
    EMPTY = 0,
    GRIS = 1,
    NOIR = 2,
};

static struct graph_t *graph_player;
static unsigned int origin_position_player;
static unsigned int origin_position_opponent;
static unsigned int position_player;
static unsigned int position_opponent;
static unsigned int color_player;
static unsigned int color_opponent;
static unsigned int *visited_objective_player;
static unsigned int *visited_objective_opponent;


// PLAYING

int min(int a, int b) {
    return a < b ? a : b;
}
int max(int a, int b) {
    return a > b ? a : b;
}

void build_index_to_hex_table(struct hexa_pos *table, int m) {
    unsigned int idx = 0;

    // Parcours ligne par ligne selon q (axe horizontal)
    for (int r = -m + 1; r <= m - 1; r++) {
        int q_min = max(-m + 1, -r - m + 1);
        int q_max = min(m - 1, -r + m - 1);

        for (int q = q_min; q <= q_max; q++) {
            if (idx >= graph_player->num_vertices) {
                return;
            }
            table[idx].q = q;
            table[idx].r = r;
            idx++;
        }
    }
}

// Pour utiliser :
// struct hexa_pos *index_to_hex = malloc(num_vertices * sizeof(struct
// hexa_pos)); build_index_to_hex_table(table, m) { hex_pos pos_i =
// index_to_hex[i] pour récupérer les coordonnées du sommet i

int hexagonal_distance(int i, int j, struct hexa_pos *index_to_hex) {
    int qi = index_to_hex[i].q;
    int ri = index_to_hex[i].r;
    int qj = index_to_hex[j].q;
    int rj = index_to_hex[j].r;
    if (abs(qi - qj) >= abs(ri - rj) && abs(qi - qj) >= abs((qi + ri) - (qj + rj))) {
        return abs(qi - qj);
    } else if (abs(ri - rj) >= abs(qi - qj) && abs(ri - rj) >= abs((qi + ri) - (qj + rj))) {
        return abs(ri - rj);
    } else {
        return abs((qi + ri) - (qj + rj));
    }
}

void fill_heuristique(unsigned int *heuristique, unsigned int n, struct hexa_pos *index_to_hex) {
    int m = graph_player->num_vertices;
    for (int i = 0; i < m; i++) {
        heuristique[i] = hexagonal_distance(i, n, index_to_hex);
    }
}

char const *get_player_name() {
    return "Jean";
}

void initialize(unsigned int player_id, struct graph_t *graph) {
    graph_player = graph;

    visited_objective_player = calloc(graph->num_objectives, sizeof(unsigned int));
    visited_objective_opponent = calloc(graph->num_objectives, sizeof(unsigned int));

    color_player = player_id;
    if (color_player == BLACK)
        color_opponent = WHITE;
    else
        color_opponent = BLACK;
    position_player = graph_player->start[color_player];
    origin_position_player = graph_player->start[color_player];
    position_opponent = graph_player->start[color_opponent];
    origin_position_opponent = graph_player->start[color_opponent];
}

struct move_t play(const struct move_t previous_move) {
    // assert(previous_move.c == color_opponent);
    if (previous_move.t == 1) {
        // place the wall in the graph player
        graph_remove_edge(graph_player, previous_move.e[0]);
        graph_remove_edge(graph_player, previous_move.e[1]);
    } else if (previous_move.t == 2) {
        // change the position_opponent
        position_opponent = previous_move.m;
        for (unsigned int i = 0; i < graph_player->num_objectives; i++) {
            if (position_opponent == graph_player->objectives[i])
                visited_objective_opponent[i] = 1;
        }
    }

    // unsigned int next_objective_player = graph_player->objectives[0];
    unsigned int next_vertice_player = position_player;
    unsigned int *result_A_star_player = A_star(position_player, graph_player->objectives[0]);
    unsigned int min_dist_next_objective_player = result_A_star_player[2];
    free(result_A_star_player); // FREE 10
    // unsigned int next_objective_opponent = graph_player->objectives[0];
    unsigned int next_vertice_opponent = position_opponent;
    unsigned int *result_A_star_opponent = A_star(position_opponent, graph_player->objectives[0]);
    unsigned int min_dist_next_objective_opponent = result_A_star_opponent[2];
    free(result_A_star_opponent); // FREE

    int back_to_base_player = 1;
    int back_to_base_opponent = 1;

    for (unsigned int i = 0; i < graph_player->num_objectives; i++) {
        if (!visited_objective_player[i]) {
            back_to_base_player = 0;
            unsigned int *result_A_star_player_obj =
                A_star(position_player, graph_player->objectives[i]);
            if (result_A_star_player_obj[0] < min_dist_next_objective_player) {
                min_dist_next_objective_player = result_A_star_player_obj[0];
                next_vertice_player = result_A_star_player_obj[result_A_star_player_obj[0] - 1];
                // next_objective_player = graph_player->objectives[i];
            }
            free(result_A_star_player_obj); // FREE 10
        }
        if (!visited_objective_opponent[i]) {
            back_to_base_opponent = 0;
            unsigned int *result_A_star_opponent_obj =
                A_star(position_opponent, graph_player->objectives[i]);
            if (result_A_star_opponent_obj[0] < min_dist_next_objective_opponent) {
                min_dist_next_objective_opponent = result_A_star_opponent_obj[0];
                next_vertice_opponent =
                    result_A_star_opponent_obj[result_A_star_opponent_obj[0] - 1];
                // next_objective_opponent = graph_player->objectives[i];
            }
            free(result_A_star_opponent_obj); // FREE 10
        }
    }
    if (back_to_base_player) {
        unsigned int *return_way_player = A_star(position_player, origin_position_player);
        next_vertice_player = return_way_player[return_way_player[0] - 1];
        min_dist_next_objective_player = return_way_player[0];
        free(return_way_player); // FREE 10
    }
    if (back_to_base_opponent) {
        unsigned int *return_way_opponent = A_star(position_opponent, origin_position_opponent);
        next_vertice_opponent = return_way_opponent[return_way_opponent[0] - 1];
        min_dist_next_objective_opponent = return_way_opponent[0];
        free(return_way_opponent); // FREE 10
    }

    if (previous_move.t == 0 || previous_move.c == NO_COLOR) {
        position_player = next_vertice_player;
        struct edge_t w1 = {0, 0};
        struct edge_t w2 = {0, 0};
        struct move_t next_move = {.c = color_player,
                                   .t = 2,
                                   .m = position_player,
                                   .e = {w1, w2}}; // .e est en réalité non défini
        return next_move;
    }

    // Si le joueur adverse est plus proche de son objectif que nous, on place un
    // mur
    if (min_dist_next_objective_opponent < min_dist_next_objective_player) {
        unsigned int close_neighbor = get_close_neighbor(position_opponent, next_vertice_opponent);
        struct edge_t w1 = {position_opponent, close_neighbor};
        struct edge_t *edge_neighbors = malloc(4 * (sizeof(struct edge_t))); // TO BE FREE 15
        get_edge_neighbors(edge_neighbors, w1);
        struct edge_t w2 = edge_neighbors[0]; // 0 arbitraire
        graph_remove_edge(graph_player, w1);
        graph_remove_edge(graph_player, w2);

        struct move_t next_move = {
            .c = color_player, .t = 1, .m = 0, .e = {w1, w2}}; // .m est en réalité non défini
        free(edge_neighbors);                                  // FREE 15
        return next_move;
    }
    // Sinon on avance
    else {
        position_player = next_vertice_player;

        for (unsigned int i = 0; i < graph_player->num_objectives; i++) {
            if (position_player == graph_player->objectives[i])
                visited_objective_player[i] = 1;
        }
        struct edge_t w1 = {0, 0};
        struct edge_t w2 = {0, 0};
        struct move_t next_move = {.c = color_player,
                                   .t = 2,
                                   .m = position_player,
                                   .e = {w1, w2}}; // .e est en réalité non défini
        return next_move;
    }
}

void finalize() {
    gsl_spmatrix_uint_free(graph_player->t); // FREED 1
    free(graph_player->objectives);          // FREED 2
    free(graph_player);
    free(visited_objective_player); // Free the objective tracking arrays
    free(visited_objective_opponent);
}

// A_STAR

int cmp_length(unsigned int d1, unsigned int d2) {
    // Retourne 1 si d1 < d2, 0 sinon (rappelons que 0 équivaut dans notre cadre à
    // l'infini)
    if (d1 >= INF)
        return 0;
    else if (d2 >= INF)
        return 1;
    else
        return (d1 < d2);
}

unsigned int extractMin(unsigned int *couleur, unsigned int *d, unsigned int *h, int n) {
    // Retourne l'indice du minimum dans le tableau d et l'indique comme noir dans
    // le tableau noir
    unsigned int min = 0;
    while (couleur[min] != GRIS)
        min += 1;
    for (unsigned int i = min; (int)i < n; i++) {
        if (couleur[i] == GRIS && cmp_length(d[i] + h[i], d[min] + h[min]))
            min = i;
    }
    return min;
}

void release(unsigned int x, unsigned int y, unsigned int length, unsigned int *d,
             unsigned int *parent, unsigned int *couleur) {
    if (cmp_length(length + d[x], d[y])) {
        d[y] = length;
        parent[y] = x;
        couleur[y] = GRIS;
    }
}

int is_in_dir(vertex_t deb, vertex_t fin, unsigned int dir, int l) {
    if (l == 0)
        return 0;
    for (int k = graph_player->t->p[(int)deb]; k < graph_player->t->p[(int)deb + 1]; k++) {
        vertex_t next = graph_player->t->i[k];
        enum dir_t d = gsl_spmatrix_uint_get(graph_player->t, deb, next);
        if (d == dir) {
            if (next == fin)
                return 1;
            else if (d == NO_EDGE || d == WALL_DIR)
                return 0;
            else if (is_in_dir(next, fin, dir, l - 1))
                return 1;
        }
        if (d == NO_EDGE || d == WALL_DIR)
            return 0;
    }
    return 0;
}

unsigned int direction(vertex_t a, vertex_t b) {
    // Renvoie la direction à prendre pour aller de a vers b
    for (unsigned int dir = FIRST_DIR; dir < LAST_DIR + 1; dir++) {
        if (is_in_dir(a, b, dir, 3))
            return dir;
    }
    return 0;
}

/*---------*/

unsigned int max_lentgh_move(enum dir_t before, enum dir_t after) {
    // assert(before != 0 && after != 0);
    if (before == after) {
        return 3;
    } else if (abs(((int)after - (int)before) % 6) == 1 ||
               abs(((int)after - (int)before) % 6) == 5) {
        return 2;
    }
    return 1;
}

void outgoing_edge_list(enum dir_t before, unsigned int v, vertex_t *tab, unsigned int *dist) {
    int n = 0;
    for (int k = graph_player->t->p[v]; k < graph_player->t->p[v + 1];
         k++) {                         // Parcours les sommet accessibles depuis v
        if (graph_player->t->data[k] != WALL_DIR) {
            tab[n] = graph_player->t->i[k]; // Tableau représentant les sommets accessibles
        }
        dist[n] = 1;                    // Tableau représentant la distance aux sommets acessibles
        n++;

        // On regarde si le mouvement d'avant permet de continuer d'avancer à un
        // sommet suivant s1
        if (max_lentgh_move(before, (enum dir_t)graph_player->t->data[k]) == 2) {
            // On parcours les sommets accessibles de s1
            unsigned int next_v = graph_player->t->i[k];
            for (int j = graph_player->t->p[next_v]; j < graph_player->t->p[next_v + 1]; j++) {
                // Si le mouvement pour atteindre ce sommet est le même que le mouvement
                // utilisé pour atteindre v,
                //  on rajoute le sommet s1 à la liste des sommets accessible
                if (graph_player->t->data[j] == before) {
                    tab[n] = graph_player->t->i[j];
                    dist[n] = 2;
                    n++;
                }
            }
        }

        // De même pour les sommets acessibles avec 3 mouvements successifs
        if (max_lentgh_move(before, (enum dir_t)graph_player->t->data[k]) == 3) {
            unsigned int next_v = graph_player->t->i[k];
            for (int j = graph_player->t->p[next_v]; j < graph_player->t->p[next_v + 1]; j++) {
                if (graph_player->t->data[j] == before) {
                    tab[n] = graph_player->t->i[j];
                    dist[n] = 3;
                    n++;
                }
            }
        }
    }
    // On rempli l'information dans des pointeurs
    if (n < 9)
        tab[n] = INF;
}

int is_empty_color(unsigned int *couleur, unsigned int c, int n) {
    for (int i = 0; i < n; i++) {
        if (couleur[i] == c)
            return 0;
    }
    return 1;
}

unsigned int *A_star(unsigned int start, unsigned int end) {
    // Renvoie un tableau de la forme
    //  [longueur du tableau, end, ..., start]

    unsigned int n = graph_player->num_vertices;
    unsigned int *d = calloc(n, sizeof(unsigned int)); // TO BE FREE 3
    for (unsigned int i = 0; i < n; i++) {
        d[i] = INF;
    }
    d[start] = 0;
    vertex_t *parent = calloc(n, sizeof(vertex_t)); // le nombre de sommets représente l'absence
                                                    // de parent | TO BE FREE 4
    for (unsigned int i = 1; i < n; i++) {
        parent[i] = n;
    }
    unsigned int nb_neighbors = 0;
    unsigned int *voisins =
        graph_get_neighbors(graph_player, start, &nb_neighbors); // TO BE FREE 12
    parent[start] = voisins[nb_neighbors - 1];
    free(voisins);                                                  // FREE 12
    struct hexa_pos *h_pos = malloc(n * sizeof(struct hexa_pos *)); // TO BE FREE 5
    build_index_to_hex_table(h_pos, n);
    unsigned int *h = malloc(sizeof(unsigned int) * n); // TO BE FREE 6
    fill_heuristique(h, start, h_pos);
    free(h_pos);                                     // FREE 5
    vertex_t *couleur = calloc(n, sizeof(vertex_t)); // 0 -> le sommet n'a pas de couleur
                                                     // 1 -> le sommet est noir
                                                     // 2 -> le sommet est gris | TO BE FREE 7
    couleur[start] = GRIS;
    unsigned int x;
    while (1) {
        if (is_empty_color(couleur, GRIS, n))
            break;
        x = extractMin(couleur, d, h, n);
        if (x == end)
            break;
        unsigned int *dist =
            calloc(10,
                   sizeof(unsigned int)); // tableau des distances des sommets | TO BE FREE 8

        vertex_t *vertices = calloc(10, sizeof(vertex_t)); // TO BE FREE 9

        outgoing_edge_list(direction(parent[x], x), x, vertices,
                           dist); // Récupération des arcs allant vers les sommets possibles
        for (unsigned int j = 0; j < 10 && vertices[j] != INF; j++)
            release(x, vertices[j], dist[j], d, parent, couleur);
        free(dist);     // FREE 8
        free(vertices); // FREE 9
        couleur[x] = NOIR;
    }
    vertex_t *way = calloc(n, sizeof(vertex_t)); // TO BE FREE 10
    way[0] = 0;
    way[1] = end;
    while (end != start) {
        way[0]++;
        way[way[0]] = end;
        end = parent[end];
    }
    way[0]++;
    way[way[0]] = start;
    free(d);       // FREE 3
    free(parent);  // FREE 4
    free(couleur); // FREE 7
    free(h);       // FREE 6
    return way;
}

// OTHER FUNCTION

void outgoing_edge_list(enum dir_t before, unsigned int v, vertex_t *tab, unsigned int *dist) {
    int n = 0;
    for (int k = graph_player->t->p[v]; k < graph_player->t->p[v + 1];
         k++) { // Parcours les sommet accessibles depuis v
        if (graph_player->t->data[k] != WALL_DIR) {
            tab[n] = graph_player->t->i[k];
            dist[n] = 1;                    // Tableau représentant la distance aux sommets acessibles
            n++; // Tableau représentant les sommets accessibles
        }
        // On regarde si le mouvement d'avant permet de continuer d'avancer à un
        // sommet suivant s1
        if (max_lentgh_move(before, (enum dir_t)graph_player->t->data[k]) >= 2) {
            // On parcours les sommets accessibles de s1
            vertex_t next_v = tab[n-1];
            for (int j = graph_player->t->p[next_v]; j < graph_player->t->p[next_v + 1]; j++) {
                // Si le mouvement pour atteindre ce sommet est le même que le mouvement
                // utilisé pour atteindre v,
                //  on rajoute le sommet s1 à la liste des sommets accessible
                if (graph_player->t->data[j] == graph_player->t->data[k]) {
                    tab[n] = graph_player->t->i[j];
                    dist[n] = 2;
                    n++;
                }
            }

            // De même pour les sommets acessibles avec 3 mouvements successifs
            if (max_lentgh_move(before, (enum dir_t)graph_player->t->data[k]) == 3) {
                next_v = tab[n-1];
                for (int j = graph_player->t->p[next_v]; j < graph_player->t->p[next_v + 1]; j++) {
                    if (graph_player->t->data[j] == graph_player->t->data[k]) {
                        tab[n] = graph_player->t->i[j];
                        dist[n] = 3;
                        n++;
                    }   
                }
            }
        }
    }
    // On rempli l'information dans des pointeurs
    if (n < 9)
        tab[n] = INF;
}

unsigned int extractMin(unsigned int *couleur, unsigned int *d, unsigned int *h, int n) {
    // Retourne l'indice du minimum dans le tableau d et l'indique comme noir dans
    // le tableau noir
    unsigned int min = 0;
    while (couleur[min] != GRIS)
        min += 1;
    for (unsigned int i = min; (int)i < n; i++) {
        if (couleur[i] == GRIS && cmp_length(d[i] + h[i], d[min] + h[min]))
            min = i;
    }
    return min;
}

void release(unsigned int x, unsigned int y, unsigned int length, unsigned int *d,
             unsigned int *parent, unsigned int *couleur) {
    if (cmp_length(length + d[x], d[y])) {
        d[y] = length;
        parent[y] = x;
        couleur[y] = GRIS;
    }
}

void build_index_to_hex_table(struct hexa_pos *table, int m) {
    unsigned int idx = 0;

    // Parcours ligne par ligne selon q (axe horizontal)
    for (int r = -m + 1; r <= m - 1; r++) {
        int q_min = max(-m + 1, -r - m + 1);
        int q_max = min(m - 1, -r + m - 1);

        for (int q = q_min; q <= q_max; q++) {
            if (idx >= graph_player->num_vertices) {
                return;
            }
            table[idx].q = q;
            table[idx].r = r;
            idx++;
        }
    }
}

// Pour utiliser :
// struct hexa_pos *index_to_hex = malloc(num_vertices * sizeof(struct
// hexa_pos)); build_index_to_hex_table(table, m) { hex_pos pos_i =
// index_to_hex[i] pour récupérer les coordonnées du sommet i

int hexagonal_distance(int i, int j, struct hexa_pos *index_to_hex) {
    int qi = index_to_hex[i].q;
    int ri = index_to_hex[i].r;
    int qj = index_to_hex[j].q;
    int rj = index_to_hex[j].r;
    if (abs(qi - qj) > abs(ri - rj) && abs(qi - qj) > abs((qi + ri) - (qj + rj))) {
        return abs(qi - qj);
    } else if (abs(ri - rj) > abs(qi - qj) && abs(ri - rj) > abs((qi + ri) - (qj + rj))) {
        return abs(ri - rj);
    } else {
        return abs((qi + ri) - (qj + rj));
    }
}

void fill_heuristique(unsigned int *heuristique, unsigned int n, struct hexa_pos *index_to_hex) {
    int m = graph_player->num_vertices;
    for (int i = 0; i < m; i++) {
        heuristique[i] = hexagonal_distance(i, n, index_to_hex);
    }
}

unsigned int get_close_neighbor(unsigned int start, unsigned int dest) {
    struct hexa_pos *index_to_hex =
        malloc(graph_player->num_vertices * sizeof(struct hexa_pos *)); // TO BE FREE 11
    build_index_to_hex_table(index_to_hex, graph_player->num_vertices);

    unsigned int count;
    unsigned int *neighbors = graph_get_neighbors(graph_player, start, &count); // TO BE FREE 12
    if (neighbors == NULL || count == 0) {
        return start;
    }
    struct hexa_pos start_pos = index_to_hex[start];
    struct hexa_pos dest_pos = index_to_hex[dest];
    // Vecteur direction
    int vq = dest_pos.q - start_pos.q;
    int vr = dest_pos.r - start_pos.r;

    double best_dot = -1e9;
    unsigned int close_neighbor = neighbors[0]; // par défaut

    for (unsigned int i = 0; i < count; i++) {
        unsigned int neighbor = neighbors[i];
        struct hexa_pos neigh_pos = index_to_hex[neighbor];
        int nvq = neigh_pos.q - start_pos.q;
        int nvr = neigh_pos.r - start_pos.r;
        // Calcul du produit scalaire
        int dot = dot_product(vq, vr, nvq, nvr);

        if (dot > best_dot) {
            best_dot = dot;
            close_neighbor = neighbor;
        }
    }
    free(neighbors);    // FREE 12
    free(index_to_hex); // FREE 11
    return close_neighbor;
}

void get_edge_neighbors(struct edge_t *neighbors, struct edge_t e) {
    unsigned int nb_n_v1 = 0;
    unsigned int nb_n_v2 = 0;
    unsigned int *n_v1 = graph_get_neighbors(graph_player, e.fr, &nb_n_v1); // TO BE FREE 13
    unsigned int *n_v2 = graph_get_neighbors(graph_player, e.to, &nb_n_v2); // TO BE FREE 14
    unsigned int count = 0;
    for (unsigned int i = 0; i < nb_n_v1; i++) {
        for (unsigned int j = 0; j < nb_n_v2; j++) {
            if (n_v1[i] == n_v2[j]) {
                struct edge_t e1 = {e.fr, n_v1[i]};
                neighbors[count] = e1;
                struct edge_t e2 = {e.to, n_v1[i]};
                neighbors[count + 1] = e2;
                count += 2;
            }
        }
    }
    free(n_v1); // FREE 13
    free(n_v2); // FREE 14
}

char const *get_player_name() {
    return "Jean";
}

int min(int a, int b) {
    return a < b ? a : b;
}
int max(int a, int b) {
    return a > b ? a : b;
}

int dot_product(int ax, int ay, int bx, int by) {
    return ax * bx + ay * by;
}

int cmp_length(unsigned int d1, unsigned int d2) {
    // Retourne 1 si d1 < d2, 0 sinon (rappelons que 0 équivaut dans notre cadre à
    // l'infini)
    if (d1 >= INF)
        return 0;
    else if (d2 >= INF)
        return 1;
    else
        return (d1 < d2);
}

int is_in_dir(vertex_t deb, vertex_t fin, unsigned int dir, int l) {
    if (l == 0)
        return 0;
    for (int k = graph_player->t->p[(int)deb]; k < graph_player->t->p[(int)deb + 1]; k++) {
        vertex_t next = graph_player->t->i[k];
        enum dir_t d = gsl_spmatrix_uint_get(graph_player->t, deb, next);
        if (d == dir) {
            if (next == fin)
                return 1;
            else if (d == NO_EDGE)
                return 0;
            else if (is_in_dir(next, fin, dir, l - 1))
                return 1;
        }
        if (d == NO_EDGE)
            return 0;
    }
    return 0;
}

unsigned int direction(vertex_t a, vertex_t b) {
    // Renvoie la direction à prendre pour aller de a vers b
    for (unsigned int dir = FIRST_DIR; dir < LAST_DIR + 1; dir++) {
        if (is_in_dir(a, b, dir, 3))
            return dir;
    }
    return 0;
}

unsigned int max_lentgh_move(enum dir_t before, enum dir_t after) {
    // assert(before != 0 && after != 0);
    if (before == after) {
        return 3;
    } else if (abs(((int)after - (int)before) % 6) == 1 ||
               abs(((int)after - (int)before) % 6) == 5) {
        return 2;
    }
    return 1;
}

int is_empty_color(unsigned int *couleur, unsigned int c, int n) {
    for (int i = 0; i < n; i++) {
        if (couleur[i] == c)
            return 0;
    }
    return 1;
}

void dispTab(unsigned int *t, int n) {
    for (int i = 0; i < n; i++) {
        printf("%u ", t[i]);
    }
    printf("\n");
}
