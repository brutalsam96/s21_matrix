#include "s21_matrix.h"

int s21_mult_number(matrix_t *A, double number, matrix_t *result){

    if(A == NULL || result == NULL) return FAILURE;

    int return_code = ERROR;
    
    if(A->columns || A->rows) {
        int rows = A->rows, cols = A->columns;
        if(s21_create_matrix(rows, cols, result) != SUCCESS) return FAILURE;
        for(int i = 0; i < rows; ++i){
            for(int j = 0; j < cols; ++j){
                result->matrix[i][j] = A->matrix[i][j] * number;
            }
        }
        return_code = SUCCESS;
    }
    
    return return_code;

}

// Test cases:
/*
1. precision test
2. different dimensions: for a, for b and for result
*/