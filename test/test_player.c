#include "../src/player.h"
#include "../src/player2.h"
#include <assert.h>

void get_player_name_test()
{
  
};

void initialize_test()
{

};

void finalize_test()
{

};

void cmp_length_test()
{
<<<<<<< HEAD
    unsigned int a = 3;
    unsigned int b = 4;
    unsigned int c = 0; // inf
    assert(cmp_length_test(a,b) != 0);
    assert(cmp_length(a,a) == 0);
    assert(cmp_length(b,a) == 0);
    assert(cmp_length(a,c) != 0);
    assert(cmp_length(c,a) == 0);

=======
  unsigned int d1 = 1;
>>>>>>> origin/master
};

void extractMin_test()
{
    unsigned int * nonNoir = malloc(10*sizeof(unsigned int));
    unsigned int * d = malloc(10*sizeof(unsigned int));

    for (int i = 0; i<10; i++) {
        nonNoir[i] = i;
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

    unsigned int r = extractMin(nonNoir, d);
    assert(r == 3 && d[3] == 0);
    r = extractMin(nonNoir, d);
    assert(r == 4 && d[4] == 0);
    r = extractMin(nonNoir, d);
    assert(r == 5 && d[5] == 0);
    r = extractMin(nonNoir, d);
    assert(r == 2 && d[2] == 0);
    r = extractMin(nonNoir, d);
    assert(r == 1 && d[1] == 0);
    r = extractMin(nonNoir, d);
    assert(r == 9 && d[9] == 0);
    r = extractMin(nonNoir, d);
    assert(r == 8 && d[8] == 0);
    r = extractMin(nonNoir, d);
    assert(r == 7 && d[7] == 0);
    r = extractMin(nonNoir, d);
    assert(r == 6, d[8] == 0)
    r = extractMin_test(nonNoir, d);

    
    free(nonNoir);
    free(d);
};


void release_test()
{
};

void dijkstra_test()
{

};

void max_lentgh_move_test()
{
    enum dir_t d1 = 1;
    enum dir_t d2 = 2;
    enum dir_t d3 = 3;
    enum dir_t d4 = 4;
    enum dir_t d5 = 5;
    enum dir_t d6 = 6;
    assert(max_lentgh_move(d1,d1) == 3);
    assert(max_lentgh_move(d1,d2) == 2);
    assert(max_lentgh_move(d1,d6) == 2);
    assert(max_lentgh_move(d1,d3) == 1);
    assert(max_lentgh_move(d1,d4) == 1);
    assert(max_lentgh_move(d1,d5) == 1);
};

void outgoing_edge_list_test()
{

};

int main()
{
    get_player_name_test();
    initialize_test();
    finalize_test();
    cmp_length_test();
    extractMin_test();
    release_test();
    dijkstra_test();
    max_lentgh_move_test();
    outgoing_edge_list_test();
    return 0;
}
