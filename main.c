#include <stdio.h>
#include <stdlib.h>
#include "simplexPackage/simplex.h"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char* path = argv[1];

    simplexTableau* st = phaseI(path);
    if (!st) {
        fprintf(stderr, "phaseI failed (could not read/parse file or allocate tableau)\n");
        return EXIT_FAILURE;
    }

    sol* s = simplex(st);
    if (!s) {
        fprintf(stderr, "simplex failed (allocation or internal error)\n");
        freeTableau(st);
        return EXIT_FAILURE;
    }

    int num_vars = st->cols - st->artificial_vars - 1;

    if (s->exists) {
        printf("At least one solution:\n");
        for (int i = 0; i < num_vars; ++i) {
            printf("%.10g ", s->solu[i]);
        }
        printf("\n");
        printf("objective function z = %10.g\n", s->z );
    } else {
        printf("No solutions :(\n");
        printf("objective function z = %10.g\n", s->z );
    }

    freeTableau(st);
    freeSolution(s);
    return EXIT_SUCCESS;
}
