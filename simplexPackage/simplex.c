#include "simplex.h"
#include <ctype.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <float.h>
#include <math.h>

static char* trim(char* s) {
    while (*s && isspace((unsigned char)*s)) s++;
    if (*s == '\0') return s;
    char* end = s + strlen(s) - 1;
    while (end > s && isspace((unsigned char)*end)) end--;
    end[1] = '\0';
    return s;
}

/* Parses a line like "(-2,3,2)" or "-2 3 2" into a dynamic array.
   Returns number of parsed values in *out_len and the allocated array in *out.
   Caller must free(*out). */
static bool parse_vector_line(const char* line, double** out, int* out_len) {
    *out = NULL;
    *out_len = 0;

    // Copy to a mutable buffer
    char* buf = strdup(line);
    if (!buf) return false;

    char* p = buf;

    // Optional parentheses
    while (*p && isspace((unsigned char)*p)) p++;
    if (*p == '(') p++;

    int cap = 8;
    double* arr = malloc((size_t)cap * sizeof(double));
    if (!arr) { free(buf); return false; }

    while (*p) {
        // Skip separators
        while (*p && (isspace((unsigned char)*p) || *p == ',')) p++;
        if (*p == ')' || *p == '\0') break;

        errno = 0;
        char* endptr = NULL;
        double v = strtod(p, &endptr);
        if (endptr == p || errno == ERANGE) {
            free(arr);
            free(buf);
            return false;
        }

        if (*out_len >= cap) {
            cap *= 2;
            double* tmp = realloc(arr, (size_t)cap * sizeof(double));
            if (!tmp) { free(arr); free(buf); return false; }
            arr = tmp;
        }
        arr[*out_len] = v;
        (*out_len)++;

        p = endptr;
    }

    free(buf);

    if (*out_len == 0) {
        free(arr);
        return false;
    }

    *out = arr;
    return true;
}

/* Allocates a rows x cols matrix in one contiguous block */
static double** alloc_matrix(int rows, int cols) {
    double** M = malloc((size_t)rows * sizeof(double*));
    if (!M) return NULL;

    double* data = calloc((size_t)rows * (size_t)cols, sizeof(double));
    if (!data) { free(M); return NULL; }

    for (int i = 0; i < rows; ++i)
        M[i] = data + (size_t)i * (size_t)cols;

    return M;
}

/**
   Build the Phase I tableau from a column-oriented file.
 
   File format:
     - First n non-empty lines: each is a column vector of size m (e.g. "(-2,3,2)")
     - Last non-empty line: RHS vector b of size m
 
   Phase I adds:
     - one extra constraint row: sum(x_j) = 1
     - one artificial variable per constraint (m+1)
     - one objective row for Phase I
  
   Returns a newly allocated tableau, or NULL on error.
 */
simplexTableau* phaseI(const char* path) {
    FILE* f = fopen(path, "r");
    if (!f) {
        perror("phaseI fopen");
        return NULL;
    }

    // Read non-empty lines
    char* line = NULL;
    size_t sz = 0;

    int lines_cap = 8;
    int lines_len = 0;
    char** lines = malloc((size_t)lines_cap * sizeof(char*));
    if (!lines) { fclose(f); return NULL; }

    while (getline(&line, &sz, f) != -1) {
        char* t = trim(line);
        if (*t == '\0') continue; // ignore blank line(s)

        if (lines_len >= lines_cap) {
            lines_cap *= 2;
            char** tmp = realloc(lines, (size_t)lines_cap * sizeof(char*));
            if (!tmp) { fclose(f); free(line); return NULL; }
            lines = tmp;
        }
        lines[lines_len++] = strdup(t);
    }

    fclose(f);
    free(line);

    if (lines_len < 2) {
        // need at least 1 column and b
        for (int i = 0; i < lines_len; ++i) free(lines[i]);
        free(lines);
        return NULL;
    }

    // Last line is b, previous lines are columns
    int n = lines_len - 1;

    double* first_col = NULL;
    int m = 0;
    if (!parse_vector_line(lines[0], &first_col, &m)) {
        for (int i = 0; i < lines_len; ++i) free(lines[i]);
        free(lines);
        return NULL;
    }
    free(first_col);

    // Parse all columns
    double** cols = malloc((size_t)n * sizeof(double*));
    if (!cols) {
        for (int i = 0; i < lines_len; ++i) free(lines[i]);
        free(lines);
        return NULL;
    }

    for (int j = 0; j < n; ++j) {
        int len = 0;
        if (!parse_vector_line(lines[j], &cols[j], &len) || len != m) {
            // cleanup
            for (int k = 0; k < j; ++k) free(cols[k]);
            free(cols);
            for (int i = 0; i < lines_len; ++i) free(lines[i]);
            free(lines);
            return NULL;
        }
    }

    // Parse b
    double* b = NULL;
    int b_len = 0;
    if (!parse_vector_line(lines[lines_len - 1], &b, &b_len) || b_len != m) {
        for (int j = 0; j < n; ++j) free(cols[j]);
        free(cols);
        for (int i = 0; i < lines_len; ++i) free(lines[i]);
        free(lines);
        return NULL;
    }

    // Done with input lines
    for (int i = 0; i < lines_len; ++i) free(lines[i]);
    free(lines);

    // Build Phase I tableau
    // constraints = m + 1 (extra sum row)
    // rows = (m+1) + 1 objective = m + 2
    // artificial = m + 1
    // cols = n + (m+1) + 1 RHS = n + m + 2
    int constraints = m + 1;
    int rows = constraints + 1;
    int artificial = constraints;
    int cols_total = n + artificial + 1;

    simplexTableau* st = malloc(sizeof(simplexTableau));
    if (!st) {
        for (int j = 0; j < n; ++j) free(cols[j]);
        free(cols);
        free(b);
        return NULL;
    }

    st->rows = rows;
    st->cols = cols_total;
    st->artificial_vars = artificial;
    st->tableau = alloc_matrix(rows, cols_total);
    if (!st->tableau) {
        free(st);
        for (int j = 0; j < n; ++j) free(cols[j]);
        free(cols);
        free(b);
        return NULL;
    }

    int lastRow = rows - 1;
    int lastCol = cols_total - 1;
    int artStart = n;

    // Fill A block from columns (column-oriented input)
    for (int j = 0; j < n; ++j) {
        for (int i = 0; i < m; ++i) {
            st->tableau[i][j] = cols[j][i];
        }
    }

    // Sum constraint row (row index m): all ones on original vars
    for (int j = 0; j < n; ++j) {
        st->tableau[m][j] = 1.0;
    }

    // Artificial identity block for constraint rows 0..m
    for (int i = 0; i < constraints; ++i) {
        st->tableau[i][artStart + i] = 1.0;
    }

    // RHS b, extended by +1 for sum constraint row
    for (int i = 0; i < m; ++i) st->tableau[i][lastCol] = b[i];
    st->tableau[m][lastCol] = 1.0;

    // Objective row for Phase I: maximize z = -sum(artificial)
    // Encode as: z + sum(a_i) = 0  -> artificial coefficients = +1, RHS = 0
    for (int k = 0; k < artificial; ++k) {
        st->tableau[lastRow][artStart + k] = 1.0;
    }
    st->tableau[lastRow][lastCol] = 0.0;

    // Canonicalize objective row since artificial vars are basic:
    // objective_row -= each constraint row
    for (int i = 0; i < constraints; ++i) {
        for (int j = 0; j < cols_total; ++j) {
            st->tableau[lastRow][j] -= st->tableau[i][j];
        }
    }

    // cleanup temporary parsed columns / b
    for (int j = 0; j < n; ++j) free(cols[j]);
    free(cols);
    free(b);

    return st;
}


/**
    applies the simplex algorithm
    checks if at the end of the algorithm we maximized z at 0.
    If we could, extract a sol from the tableau
*/
sol* simplex(simplexTableau* st){
    sol* s = malloc(sizeof(sol));
    s->exists = false;
    s->solu = NULL;
    int lastRow = st->rows - 1;
    int lastCol = st->cols - 1;
    double epsilon = 1e-6;

    while(true){
        int c = choseCol(st);
        if( c < 0) {
            s->z = -st->tableau[lastRow][lastCol];
            if( fabs(s->z) < epsilon ) {
            //  printf("At least a solution exists\n");
                s->exists = true;
                s->solu = extractSolution(st);
            }

            break;
        }

        int r = choseRow(st, c);
        if(r < 0) {
        //    printf("No solutions");
            s->z = -st->tableau[lastRow][lastCol];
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
    double min = 0.0;
    int last = st->rows -1;
    int col = -1;

    for(int j = 0; j < st->cols - 1; ++j ){
        double value = st->tableau[last][j];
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
        if( st->tableau[r][j] >= 0.99999 && st->tableau[r][j] <= 1.00001 ) {
            
            bool isBasic = true;
            for(int k = 0; k < st->rows; k++) {
                if( k != r && (st->tableau[k][j] > 0.00001 || st->tableau[k][j] < -0.00001) )  {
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
    double cost = DBL_MAX;
    int last = st->cols -1; // excluding right-side of the tableau
    int r = -2;

    double epsilon = 1e-6;

    for(int i = 0; i < st->rows - 1; ++i){     
        if( st->tableau[i][c] > epsilon){

            double l = st->tableau[i][last] / st->tableau[i][c];

            if( cost - epsilon > l){
                cost = l;
                r = i;
            }
            else if ( fabs(cost - l) < epsilon){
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
        st->tableau[row][j] /= piv;
    }

    for (int i = 0; i < st->rows; i++) {
        if (i != row) {
            double factor = st->tableau[i][col];

            for (int j = 0; j < st->cols; j++) {
                st->tableau[i][j] -= factor * st->tableau[row][j];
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
        bool is_basic = true;
        int one_index = -1;
        for (int i = 0; i < st->rows - 1; ++i) {
            double val = st->tableau[i][j];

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

            *(solu + j) =st->tableau[one_index][last_col];
        } else {
            *(solu + j) = 0.0;
        }
    }

    return solu;
}

/*
    Free simplex tableau
*/
void freeTableau(simplexTableau *st) {
    if (!st) return;

    if (st->tableau) {
        // If allocated as contiguous block (rows pointers into one data block)
        // free the data block first, then the row pointer array.
        if (st->rows > 0 && st->tableau[0]) {
            free(st->tableau[0]);
        }
        free(st->tableau);
    }

    free(st);
}

/*
    free solution (if any)
*/
void freeSolution(sol *s) {
    if (!s) return;

    free(s->solu);
    free(s);
}

