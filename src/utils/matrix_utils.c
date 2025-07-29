#include "../s21_matrix.h"

void print_matrix(matrix_t *src) {
    for(int i = 0; i < src->rows; i++) {
        for(int j = 0; j < src->columns; j++){
            printf("%.2lf ", src->matrix[i][j]);
        }
        printf("\n");
    }
}

int assign_value(matrix_t *dst, double src[]) {
    if(src == NULL) return FAILURE;
    for(int i = 0; i < dst->rows; i++) {
        for(int j = 0; j < dst->columns; j++){
            dst->matrix[i][j] = src[i * dst->columns + j];
        }
    }
    return SUCCESS;
}