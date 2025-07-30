#include "s21_matrix.h"

int s21_transpose(matrix_t *A, matrix_t *result) {
    if (A == NULL || result == NULL)
        return FAILURE;

    int rows = A->rows;
    int cols = A->columns;

    if (s21_create_matrix(cols, rows, result) != SUCCESS)
        return FAILURE;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result->matrix[j][i] = A->matrix[i][j];
        }
    }

    return SUCCESS;
}