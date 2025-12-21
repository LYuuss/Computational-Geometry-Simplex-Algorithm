#ifndef SIMPLEX__H
#define SIMPLEX__H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct simplexTableau{
    int rows;
    int cols;
    int artificial_vars;
    double** tableau;
}simplexTableau;


typedef struct solution{
    bool exists;
    double* solu; 
    double z;
}sol;

// applies phaseI and alloc the first simplex tableau for var "tableau"
simplexTableau* phaseI(const char*);

// execute the algorithm on "tableau" got with phaseI
sol* simplex(simplexTableau*);  

// determines the column of the pivot
int choseCol(simplexTableau *);

// checks the column index of the basic vector related to the row
int getBasicVarIndex(simplexTableau*, int);

// after determining the column, determines the row 
int choseRow(simplexTableau *, int);

// performs gaussian elimination
void pivot(simplexTableau*, int, int);

// extracts the solution given by the tableau
double* extractSolution(simplexTableau*);

// free properly simplexTableau
void freeTableau(simplexTableau*);

//free properly solution structure
void freeSolution(sol*);


#endif
