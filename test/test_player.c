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

void extractMin_test()
{
    unsigned int * noir = malloc(10*sizeof(unsigned int));
    unsigned int * d = malloc(10*sizeof(unsigned int));
    int n = 9;

    for (int i = 0; i<n; i++) {
        noir[i] = 0;
    }
    d[0] = 6; 
    d[1] = 5; 
    d[2] = 3; 
    d[3] = 1; 
    d[4] = 2; 
    d[5] = 2; 
    d[6] = 12; 
    d[7] = 7; 
    d[8] = 0; //inf
    d[9] = 5;   

    unsigned int r = extractMin(noir, d, n);
    assert(r == 3 && d[3] != 0);
    r = extractMin(noir, d, n);
    assert(r == 4 && d[4] != 0);
    r = extractMin(noir, d, n);
    assert(r == 5 && d[5] != 0);
    r = extractMin(noir, d, n);
    assert(r == 2 && d[2] != 0);
    r = extractMin(noir, d, n);
    assert(r == 9 && d[1] != 0);
    r = extractMin(noir, d, n);
    printf("%d \n", r);
    assert(r == 1 && d[9] != 0);
    r = extractMin(noir, d, n);
    assert(r == 8 && d[8] != 0);
    r = extractMin(noir, d, n);
    assert(r == 7 && d[7] != 0);
    r = extractMin(noir, d, n);
    assert(r == 6 && d[8] != 0);
    r = extractMin(noir, d, n);

    
    free(noir);
    free(d);
>>>>>>> 45d708e (fixing extractMin test)
};

void extractMin_test() {
  unsigned int *noir = malloc(10 * sizeof(unsigned int));
  unsigned int *d = malloc(10 * sizeof(unsigned int));
  int n = 9;

  for (int i = 0; i < n; i++) {
    noir[i] = 0;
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

  unsigned int r = extractMin(noir, d, n);
  assert(r == 3 && d[3] != 0);
  r = extractMin(noir, d, n);
  assert(r == 4 && d[4] != 0);
  r = extractMin(noir, d, n);
  assert(r == 5 && d[5] != 0);
  r = extractMin(noir, d, n);
  assert(r == 2 && d[2] != 0);
  r = extractMin(noir, d, n);
  assert(r == 9 && d[9] != 0);
  r = extractMin(noir, d, n);
  printf("%d \n", r);
  assert(r == 1 && d[1] != 0);
  r = extractMin(noir, d, n);
  assert(r == 8 && d[8] != 0);
  r = extractMin(noir, d, n);
  assert(r == 7 && d[7] != 0);
  r = extractMin(noir, d, n);
  assert(r == 6 && d[8] != 0);
  r = extractMin(noir, d, n);

  free(noir);
  free(d);
};

void release_test() {};

void dijkstra_test() {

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
