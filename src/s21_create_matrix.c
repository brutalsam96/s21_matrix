#include "s21_matrix.h"

int s21_create_matrix(int rows, int columns, matrix_t *result) {
    if(result == NULL) return FAILURE;
    if(!rows && !columns || rows < 0 || columns < 0) return FAILURE;

    int return_code = 0;
    
    result->rows = rows;
    result->columns = columns;
    result->matrix = malloc((rows * sizeof(double*)));
    
    if (result->matrix == NULL) return FAILURE;

    for(int i = 0; i < rows; ++i) {
        result->matrix[i] = calloc(columns, sizeof(double));
        if (result->matrix[i] == NULL) {
            for (int j = 0; j < i; ++j) free(result->matrix[j]);
            free(result->matrix);
            result->matrix = NULL;
            return FAILURE;
        }
    }
    return_code = SUCCESS;
    return return_code;
}