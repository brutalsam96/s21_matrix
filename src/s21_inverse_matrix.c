#include "s21_matrix.h"

int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  if (A == NULL || result == NULL) return FAILURE;
  if (A->columns != A->rows) return ERROR;
  double det;
  int return_code = CALCULATION_ERROR;
  s21_determinant(A, &det);
  if (det == 0) {
    return_code = CALCULATION_ERROR;
  } else if (A->rows == 1) {
    s21_create_matrix(A->rows, A->columns, result);
    result->matrix[0][0] = 1 / A->matrix[0][0];
    return_code = SUCCESS;
  } else if (A->rows == 2) {
    s21_create_matrix(A->rows, A->columns, result);
    result->matrix[0][0] = A->matrix[1][1];
    result->matrix[0][1] = A->matrix[0][1] * -1;
    result->matrix[1][0] = A->matrix[1][0] * -1;
    result->matrix[1][1] = A->matrix[0][0];
    for(int i = 0; i < A->rows; i++){
      for(int j = 0; j < A->columns; j++){
        result->matrix[i][j] /= det;
      }
    }
    return_code = SUCCESS;

  } else {
    // n >= 3: A^{-1} = adj(A) / det(A) where adj(A) = transpose(cofactor(A))
    s21_create_matrix(A->rows, A->columns, result);
    s21_calc_complements(A, result);

    matrix_t new_res;
    s21_create_matrix(A->rows, A->columns, &new_res);

    s21_transpose(result, &new_res);

    s21_mult_number(&new_res, 1.0 / det, result);

    s21_remove_matrix(&new_res);
    return_code = SUCCESS;
  }
  return return_code;
}
