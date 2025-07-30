#include "s21_matrix.h"

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result){

    if(A == NULL || B == NULL || result == NULL) return FAILURE;

    int return_code = ERROR;
    
    if(A->columns == B->columns && A->rows == B->rows) {
        int rows = A->rows, cols = B->columns;
        if(s21_create_matrix(rows, cols, result) != SUCCESS) return FAILURE;
        for(int i = 0; i < rows; ++i){
            for(int j = 0; j < cols; ++j){
                result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
            }
        }
        return_code = SUCCESS;
    }
    else if (A->columns == B->rows) {
        int rows = A->rows, cols = B->columns;
        if(s21_create_matrix(rows, cols, result) != SUCCESS) return FAILURE;
        for(int i = 0; i < A->rows; i++){
            for(int j = 0; j < B->columns; j++){
                for(int k = 0; k < A->columns; k++) {
                    result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
                }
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