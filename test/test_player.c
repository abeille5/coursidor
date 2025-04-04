#include "../src/player.h"
#include "../src/player2.h"
#include <assert.h>

void get_player_name_test() {

};

void initialize_test() {

};

void finalize_test() {

};

void cmp_length_test() {
  unsigned int a = 3;
  unsigned int b = 4;
  unsigned int c = 0; // inf
  assert(cmp_length(a, b) != 0);
  assert(cmp_length(a, a) == 0);
  assert(cmp_length(b, a) == 0);
  assert(cmp_length(a, c) != 0);
  assert(cmp_length(c, a) == 0);
};

void dispTab(unsigned int* tab, int n){
  for (int i  = 0 ; i < n ; i++)
    printf("%d ", tab[i]);
  printf("\n");
}

void extractMin_test() {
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
  d[8] = 0; // inf
  d[9] = 5;

  unsigned int r;
  
  r = extractMin(couleur, d, h, n);
  assert(r == 3 && couleur[3] != 0);
  r = extractMin(couleur, d, h, n);
  assert(r == 4 && couleur[4] != 0);
  r = extractMin(couleur, d, h, n);
  assert(r == 5 && couleur[5] != 0);
  r = extractMin(couleur, d, h, n);
  assert(r == 2 && couleur[2] != 0);
  r = extractMin(couleur, d, h, n);
  assert(r == 1 && couleur[1] != 0);
  r = extractMin(couleur, d, h, n);
  assert(r == 9 && couleur[9] != 0);
  r = extractMin(couleur, d, h, n);
  assert(r == 0 && couleur[0] != 0);
  r = extractMin(couleur, d, h, n);
  assert(r == 7 && couleur[7] != 0);
  r = extractMin(couleur, d, h, n);
  assert(r == 6 && couleur[6] != 0);
  r = extractMin(couleur, d, h, n);
  dispTab(d, 10);
  assert(r == 8 && couleur[8] != 0);
  free(couleur);
  free(d);
  free(h);
};

void release_test() {
  unsigned int* d = malloc(5*sizeof(unsigned int));
  unsigned int* parent = malloc(5*sizeof(unsigned int));
  unsigned int* couleur = malloc(5*sizeof(unsigned int));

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
};

void A_star_test() {

};

void max_length_move_test() {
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
};

void outgoing_edge_list_test() {

};

/*
#ifdef TEST_PLAYER_MAIN
int main() {
  printf("Running player tests...\n");
  get_player_name_test();
  initialize_test();
  // ... call other test functions ...
  return 0;
}
#endif
*/
