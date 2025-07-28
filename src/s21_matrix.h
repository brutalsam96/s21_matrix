#ifndef S21_MATRIX

#define S21_MATRIX

// Standard Libraries
#include <stdio.h>
#include <math.h>

//Types
typedef struct matrix_struct {
    double** matrix;
    int rows;
    int columns;
} matrix_t;

// Macros
#define SUCCESS 1
#define FAILURE 0

//Functions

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

//Transpose of matrix
int s21_transpose(matrix_t *A, matrix_t *result);

// Minor of matrix and matrix of algebraic complements
int s21_calc_complements(matrix_t *A, matrix_t *result);

// Matrix determinant using Gauss
int s21_determinant(matrix_t *A, double *result);

// Inverse matrix
int s21_inverse_matrix(matrix_t *A, matrix_t *result);

#endif

