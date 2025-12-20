#ifndef SIMPLEX__H
#define SIMPLEX__H

#include <stdio.h>
#include <stdlib.h>


typedef struct simplexTableau{
    int row;
    int col;
    double** tableau;
}simplexTableau;


typedef struct solution{
    bool exists;
    double* solu; 
}sol;

// applies phaseI and alloc the first simplex tableau for var "tableau"
void phaseI(File*);

// execute the algorithm on "tableau" got with phaseI
sol* simplex();  

// determines the column of the pivot
int choseCol(simplexTableau *);

// after determining the column, determines the row 
int choseRow(simplexTableau *, int);

// performs gaussian elimination
void pivot(simplexTableau*, int);

// extracts the solution given by the tableau
void extractSolution(simplexTableau*, double*);

#endif