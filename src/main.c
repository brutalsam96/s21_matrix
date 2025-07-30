#include "s21_matrix.h"

int main(){
    matrix_t a, c;
    s21_create_matrix(3,3, &a);
    double b = 2.0;
    // s21_create_matrix(3,3, &b);
    s21_create_matrix(3,3, &c);
    double arr[9] = {1.123456784654,2,3,4,5,6,7,8,9};
    // double arr2[9] = {1.12345678948,2,3,4,5,6,7,8,9};
    assign_value(&a, arr);
    // assign_value(&b, arr2);

    print_matrix(&a);
    // print_matrix(&b);

    int r = s21_mult_number(&a, b, &c);
    printf("%d\n", r);
    print_matrix(&c);
    s21_remove_matrix(&a);
    // s21_remove_matrix(&b);
}

