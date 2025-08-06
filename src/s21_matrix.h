#ifndef S21_MATRIX

#define S21_MATRIX

// Коды
#define OK 0
#define INCORRECT_MATRIX 1
#define CALCULATION_ERROR 2

// Standard Libraries
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

// Types
typedef struct matrix_struct {
  double **matrix;
  int rows;
  int columns;
} matrix_t;

// Macros
// Operations Return Status
#define SUCCESS 0
#define FAILURE 1
#define ERROR 2

// 0 - OK
// 1 - Error, incorrect matrix
// 2 - Calculation error (mismatched matrix sizes; matrix for which calculations
// cannot be performed, etc.)

// Comparision Return Status
#define COMP_SUCCESS 1
#define COMP_FAILURE 0

// Functions

// Basic operations with matrix
int s21_create_matrix(int rows, int columns, matrix_t *result);
void s21_remove_matrix(matrix_t *A);

// Comparision operators with matrix
int s21_eq_matrix(matrix_t *A, matrix_t *B);

// Arithmetic operators with matrix
int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
int s21_mult_number(matrix_t *A, double number, matrix_t *result);
int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result);

// Transpose of matrix
int s21_transpose(matrix_t *A, matrix_t *result);

// Minor of matrix and matrix of algebraic complements
int s21_calc_complements(matrix_t *A, matrix_t *result);

// Matrix determinant using Gauss
int s21_determinant(matrix_t *A, double *result);

// Inverse matrix
int s21_inverse_matrix(matrix_t *A, matrix_t *result);

// Helper functions
void print_matrix(matrix_t *src);
int assign_value(matrix_t *dst, double src[]);
int compare_double_7p(double a, double b);
int get_minor(int rows, int cols, matrix_t *src, matrix_t *dst);
void s21_matrix_init(matrix_t *A);
void copy_matrix(matrix_t *A, matrix_t *B);
#endif
