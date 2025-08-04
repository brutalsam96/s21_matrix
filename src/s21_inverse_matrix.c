#include "s21_matrix.h"

int s21_inverse_matrix(matrix_t *A, matrix_t *result){
    if(A == NULL || result == NULL) return FAILURE;
    if(A->columns != A->rows) return ERROR;
    double det;
    int return_code;
    s21_determinant(A, &det);
    if(det == 0) {
        return_code = ERROR;
    } else {
        s21_calc_complements(A, result);
        print_matrix(result);
        matrix_t new_res;
        s21_create_matrix(result->rows, result->columns, &new_res);
        new_res = *result;
        s21_transpose(result, &new_res);
        s21_mult_number(&new_res, -1.0, result);
        print_matrix(result);
    }
    return return_code;
}