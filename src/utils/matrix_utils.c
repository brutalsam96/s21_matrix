#include "../s21_matrix.h"

void print_matrix(matrix_t *src) {
  for (int i = 0; i < src->rows; i++) {
    for (int j = 0; j < src->columns; j++) {
      printf("%lf ", src->matrix[i][j]);
    }
    printf("\n");
  }
}

int assign_value(matrix_t *dst, double src[]) {
  if (src == NULL) return FAILURE;
  for (int i = 0; i < dst->rows; i++) {
    for (int j = 0; j < dst->columns; j++) {
      dst->matrix[i][j] = src[i * dst->columns + j];
    }
  }
  return SUCCESS;
}

int compare_double_7p(double a, double b) {
  int return_code = COMP_SUCCESS;
  double epsilon = 1e-7;

  if (!(fabs(a - b) <= epsilon)) {
    return_code = COMP_FAILURE;
  }
  return return_code;
}

int get_minor(int rows, int cols, matrix_t *src, matrix_t *dst) {
  if (src == NULL) return 1;
  int dst_row = 0;
  if (s21_create_matrix(src->rows - 1, src->columns - 1, dst)) return 1;
  for (int i = 0; i < src->rows; ++i) {
    if (i == rows) continue;
    int dst_col = 0;
    for (int j = 0; j < src->columns; ++j) {
      if (j == cols) continue;
      // printf("%lf\n", src->matrix[i][j]);
      dst->matrix[dst_row][dst_col] = src->matrix[i][j];
      dst_col++;
    }
    dst_row++;
  }
  return 0;
}

void s21_matrix_init(matrix_t *A) {
  if (!A) return;
  A->rows = 0;
  A->columns = 0;
  A->matrix = NULL;
}

void copy_matrix(matrix_t *A, matrix_t *B) {
  if (A->rows == B->rows && A->columns == B->columns) {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        B->matrix[i][j] = A->matrix[i][j];
      }
    }
  }
}