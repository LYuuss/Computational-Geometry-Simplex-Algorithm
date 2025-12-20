#include "simplex.h"
#include <float.h>


simplexTableau* phaseI(File* f){

    //read all line of f where one line should be equal to a point "(4,5,7)\n(3,2,2)"
    //add artificial variables
    //a row for the objective function
}

/**
    applies the simplex algorithm
    checks if at the end of the algorithm we maximized z at 0.
    If we could, extract a sol from the tableau
*/
sol* simplex(simplexTableau* st){
    sol* s = malloc(sizeof(sol));
    s->exists = false;
    int lastRow = st->row -1;
    int lastCol = st->col -1;
    while(true){
        int c = choseCol(st);
        if( c < 0) {
            if( st->*( (tableau + lastRow) + lastCol ) == 0 ) {
                printf("At least a solution exists\n");
                s->exists = true;
                extractSolution(st, s->solu):
            }
            else {
                printf("No solutions\n");
            }
            break;
        }

        int r = choseRow(st, c);
        if(r < 0) {
            printf("No solutions");
            break;
        }

        pivot(st, r, c); 

    }

}

/**
    determines the col by scanning the smallest leftmost negative value present 
        in the last row's leftside 
    return -1 if no negative value
*/
int choseCol(simplexTableau* st){
    double min = O;
    int last = row -1;
    int col = -1;

    for(int j = 0; j < col-1; ++j ){
        value = *((st->tableau + last) + j);
        if(value < min){
            col = j;
        }
    }

    return col;
}

/**
    determines the row by calculating reduced cost in case of ties,
        pick the row having the smallest basic vector index
    
    the reduced cost is given by tableau[i][col-1]/tableau[i][c]
*/
int choseRow(simplexTableau* st, int c){
    int cost = DBL_MAX;
    int last = col -1; // right-side of the tableau
    int row = -2;

    for(int i = 0; i < row-1; ++i){     
        if( st-> *((tableau + i) + c) > 0){
            double l = st-> *((tableau + i) + last)/st-> *((tableau + i) + c);
            if( cost > l){
                cost = l;
                row = i;
            }

        } 
    }

    return row;
}

void pivot(simplexTableau* st, int row, int col) {
    
    double piv = st->tableau[row][col];

    for (int j = 0; j < st->cols; j++) {
        st-> *((tableau + row) + j) /= val;
    }

    for (int i = 0; i < st->rows; i++) {
        if (i != row) {
            double factor = st->tableau[i][col];

            for (int j = 0; j < st->cols; j++) {
                st-> *((tableau + i) + j) -= factor * st-> *((tableau +row) + j);
            }
        }
    }
}

void extractSolution(simplexTableau* st, double* solu){
    
}

