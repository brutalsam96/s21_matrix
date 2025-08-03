#include "s21_matrix.h"

int s21_calc_complements(matrix_t *A, matrix_t *result) {
    if(A == NULL || result == NULL) return FAILURE;
    if(A->columns != A->rows) return ERROR;
    if(s21_create_matrix(A->rows, A->columns, result)) return ERROR;
    int n = A->rows;
    if(n == 1) {
        result->matrix[0][0] = A->matrix[0][0];
    } else if(n == 2) {
        result->matrix[0][0] =  A->matrix[1][1];  // +A[1][1]
        result->matrix[0][1] = -A->matrix[1][0];  // -A[1][0]  
        result->matrix[1][0] = -A->matrix[0][1];  // -A[0][1]
        result->matrix[1][1] =  A->matrix[0][0];  // +A[0][0]
    } else {
        for(int i = 0; i < A->rows; i++) {
            for(int j = 0; j < A->columns; j++) {
                matrix_t temp;
                get_minor(i,j, A, &temp);
                // print_matrix(&temp);
                double sign = ((i+j) % 2 == 0) ? 1.0 : -1.0;
                double determinant;
                if(temp.rows < 3) {
                    determinant = temp.matrix[0][0] * temp.matrix[1][1] - temp.matrix[1][0] * temp.matrix[0][1];
                } else {
                    s21_determinant(&temp, &determinant);
                }
                double algebraic_complement = sign * determinant;
                result->matrix[i][j] = algebraic_complement;
                s21_remove_matrix(&temp);
            }
        }
    }

    
    return SUCCESS;
}
