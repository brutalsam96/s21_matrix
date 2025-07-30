#include "s21_matrix.h"

int s21_eq_matrix(matrix_t *A, matrix_t *B) {

    if(A == NULL || B == NULL) return COMP_FAILURE;

    int return_code = COMP_SUCCESS;
    
    if(A->columns == B->columns && A->rows == B->rows) {
        int rows = A->rows, cols = B->columns;
        for(int i = 0; i < rows; ++i){
            for(int j = 0; j < cols; ++j){
                // if(A->matrix[i][j]!= B->matrix[i][j]) return_code = COMP_FAILURE;
                if(!(compare_double_7p(A->matrix[i][j], B->matrix[i][j]))) return_code = COMP_FAILURE;
            }
        }
    }
    
    return return_code;

}

// TEST CASES
/*
1. The comparison must be up to and including 7 decimal places.
2. Test different dimensions
*/