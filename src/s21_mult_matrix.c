#include "s21_matrix.h"

int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (A == NULL || B == NULL || result == NULL) return FAILURE;

  // Conformability check: columns of A must equal rows of B
  if (A->columns != B->rows) {
    return CALCULATION_ERROR;
  }

  int rows = A->rows;
  int cols = B->columns;
  int common = A->columns;

  if (s21_create_matrix(rows, cols, result) != SUCCESS) return FAILURE;

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      double sum = 0.0;
      for (int k = 0; k < common; k++) {
        sum += A->matrix[i][k] * B->matrix[k][j];
      }
      result->matrix[i][j] = sum;
    }
  }

  return SUCCESS;
}

// Test cases:
/*
1. precision test
2. different dimensions: for a, for b and for result
*/
