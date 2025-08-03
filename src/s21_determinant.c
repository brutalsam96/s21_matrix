#include "s21_matrix.h"


int s21_determinant(matrix_t *A, double *result) {
    if(A == NULL || result == NULL) return FAILURE;
    if(A->columns != A->rows) return ERROR;

    int n = A->rows;
    // print_matrix(A);
    
    if(n == 1) {
        *result = A->matrix[0][0];
    } else if(n == 2) {
        *result = A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
    } else {
        double det = 0.0;
        matrix_t minor;
        int sign = 1;
        s21_create_matrix(n,n, &minor);
        
        for(int i = 0; i < n; i++) {
            if(fabs(A->matrix[0][i]) > __DBL_EPSILON__) {
                get_minor(0,i,A,&minor);
                double minor_det;
                s21_determinant(&minor, &minor_det);
                det += sign * A->matrix[0][i] * minor_det;
            }
            sign = -sign;
        }
        *result = det;
        s21_remove_matrix(&minor);
    }
    return SUCCESS;
}
