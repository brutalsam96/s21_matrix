#include "s21_matrix.h"


int s21_determinant(matrix_t *A, double *result) {
    if(A == NULL || result == NULL) return FAILURE;
    if(A->columns != A->rows) return ERROR;

    int n = A->rows;
    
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
            if(fabs(A->matrix[0][A->columns]) > __DBL_EPSILON__) {
                get_minor(n,n,A,&minor);
                double new_n = n;
                det += sign * A->matrix[0][n] * s21_determinant(&minor, &new_n);
            }
            sign = -sign;
        }
        *result = det;
        return SUCCESS;
    }
    
    int return_code = ERROR;
    if (A->columns > 2 && A->rows > 2) {
        
    } else {
        if (A->columns == 1 && A->rows == 1) {
        *result = A->matrix[0][0]; //TODO NEED TO SEE IF THIS CASE MIGHT BE CORRECT, AND COMPARE IT WITH OTHER FUNCTION
        }
    }
}
