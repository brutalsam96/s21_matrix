#include "s21_matrix.h"

int main(){
    matrix_t a, b;
    s21_create_matrix(3,3, &a);
    s21_create_matrix(3,3, &b);
    double arr[9] = {1.123456784654,2,3,4,5,6,7,8,9};
    double arr2[9] = {1.12345678948,2,3,4,5,6,7,8,9};
    assign_value(&a, arr);
    assign_value(&b, arr2);

    print_matrix(&a);
    print_matrix(&b);

    int c = s21_eq_matrix(&a, &b);
    printf("%d\n", c);
    s21_remove_matrix(&a);
    s21_remove_matrix(&b);
}

