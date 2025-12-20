#include "simplex.h"
#include <float.h>
#include <math.h>


simplexTableau* phaseI(File* f){

    //read all line of f where one line should be equal to a point "(4,5,7)\n(3,2,2)"
    //add artificial variables for each line
    //eventually a row for the objective function
}

/**
    applies the simplex algorithm
    checks if at the end of the algorithm we maximized z at 0.
    If we could, extract a sol from the tableau
*/
sol* simplex(simplexTableau* st){
    sol* s = malloc(sizeof(sol));
    s->exists = false;
    int lastRow = st->rows -1;
    int lastCol = st->cols -1;
    while(true){
        int c = choseCol(st);
        if( c < 0) {
            if( st->*( (tableau + lastRow) + lastCol ) == 0 ) {
                printf("At least a solution exists\n");
                s->exists = true;
                s->solu = extractSolution(st):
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

    return s;

}

/**
    determines the col by scanning the smallest leftmost negative value present 
        in the last row's leftside 
    return -1 if no negative value
*/
int choseCol(simplexTableau* st){
    double min = O;
    int last = st->rows -1;
    int col = -1;

    for(int j = 0; j < st->cols - 1; ++j ){
        value = *((st->tableau + last) + j);
        if(value < min){
            col = j;
        }
    }

    return col;
}



/*
    checks the column index of the basic vector related to the row 
*/ 
int getBasicVarIndex(simplexTableau* st, int r) {
    for (int j = 0; j < st->cols - 1; j++) {
        if( st-> *((tableau + r) + j) >= 0.99999 && st-> *((tableau + r) + j) <= 1.00001 ) {
            
            bool isBasic = true;
            for(int k = 0; k < st->rows; k++) {
                if( k != r && st-> *((tableau + k) + j) > 0.00001 || *((st->tableau + k) + j) < -0.00001 )  {
                    isBasic = false;
                    break;
                }
            }
            if (isBasic) return j;
        }
    }
    return -1; // should never happen
}

/**
    determines the row by calculating reduced cost in case of ties,
        pick the row having the smallest basic vector index
    
    the reduced cost is given by tableau[i][col-1]/tableau[i][c]
*/
int choseRow(simplexTableau* st, int c){
    int cost = DBL_MAX;
    int last = st->cols -1; // excluding right-side of the tableau
    int r = -2;

    double epsilon = 1e-6;

    for(int i = 0; i < st->rows - 1; ++i){     
        if( st-> *((tableau + i) + c) > epsilon){

            double l = st-> *((tableau + i) + last)/st-> *((tableau + i) + c);

            if( cost - epsilon > l){
                cost = l;
                r = i;
            }
            else if ( fabs(cost, l) < epsilon){
                int index_best = getBasicVarIndex(st, r);
                int index_current = getBasicVarIndex(st, i);
                r = (index_best > index_current) ? i : r;
            }

        } 
    }
    return r;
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

/*
    Put in a vector the solution given by the tableau 
*/
double* extractSolution(simplexTableau* st){
    int num_vars = st->cols - st->artificial_vars - 1; 
    int last_col = st->cols - 1;
    double* solu = malloc(sizeof(double) * num_vars);
    double epsilon = 1e-6;

    for (int j = 0; j < num_vars; ++j){
        bool is_basic = false;
        int one_index = -1;
        for (int i = 0; i < st->rows - 1; ++i) {
            double val = *((st->tableau + i) + j);

            if (fabs(val - 1.0) < epsilon) {
                if (one_index != -1) {
                    is_basic = false;
                    break;
                }
                one_index = i;
            } 
            else if (fabs(val) > epsilon) {
                is_basic = false;
                break;
            }
        }

        if (is_basic && one_index != -1) {

            *(solution + j) = *((st->tableau + one_index) + last_col);
        } else {
            *(solution + j) = 0.0;
        }
    }
}

