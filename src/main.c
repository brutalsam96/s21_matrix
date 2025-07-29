#include "s21_matrix.h"

int main(){
    matrix_t a;
    s21_create_matrix(3,3, &a);
    double arr[9] = {1,2,3,4,5,6,7,8,9};
    assign_value(&a, arr);
    print_matrix(&a);
    s21_remove_matrix(&a);
}