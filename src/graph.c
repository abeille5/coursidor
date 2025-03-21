#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <gsl/gsl_spmatrix_uint.h>
#include "graph.h"



static inline int node_index(int row, int col, size_t m) {
    return row * (2 * m + 1) + col;
}


gsl_spmatrix_uint* generate_hexagonal_graph_coo(size_t m) {
    size_t n = 3*m*m+3*m+1; // Nombre total de sommets
    gsl_spmatrix_uint* mat = gsl_spmatrix_uint_alloc(n, n);
    
    size_t index = 0;
    for (size_t row = 0; row < 2 * m + 1; row++) {
        size_t row_size = (row < m) ? (m + row) : (3 * m - row);
        for (size_t col = 0; col < row_size; col++) {
            size_t i = index++;
            
            // Connexions aux voisins selon les directions définies dans dir_t
            if (col < row_size - 1)  // Voisin à l'est
                gsl_spmatrix_uint_set(mat, i, i + 1, E);
            if (col > 0)  // Voisin à l'ouest
                gsl_spmatrix_uint_set(mat, i, i - 1, W);
            if (row > 0 && col < row_size - 1)  // Voisin au nord-est
                gsl_spmatrix_uint_set(mat, i, i - row_size + 1, NE);
            if (row > 0 && col > 0)  // Voisin au nord-ouest
                gsl_spmatrix_uint_set(mat, i, i - row_size, NW);
            if (row < 2 * m && col > 0)  // Voisin au sud-ouest
                gsl_spmatrix_uint_set(mat, i, i + row_size - 1, SW);
            if (row < 2 * m && col < row_size - 1)  // Voisin au sud-est
                gsl_spmatrix_uint_set(mat, i, i + row_size, SE);
        }
    }
    
    return mat;
}

/*
int random_or_config()
{
    int a = rand() % 2;
    return (a == 1) ? player1.so : player2.so;
}
*/


int main()
{
    //srand(time(NULL));
    
    size_t m = 3; // Taille du côté du pavage hexagonal
    gsl_spmatrix_uint* coo_matrix = generate_hexagonal_graph_coo(m);
    
    printf("Matrice d'adjacence COO générée pour un pavage hexagonal de côté %zu.\n", m);
    
    gsl_spmatrix_uint_free(coo_matrix);
    return EXIT_SUCCESS;
}