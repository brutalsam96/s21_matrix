#include "s21_matrix.h"

int main(){
    matrix_t a, b, c;
    // s21_create_matrix(3,2, &a);
    s21_create_matrix(3,2, &b);
    // double b = 2.0;
    // s21_create_matrix(3,3, &c);

    double arr[9] = {1,4,2,5,3,6};
    // double arr2[9] = {1,-1,1,2,3,4};

    assign_value(&b, arr);
    // assign_value(&b, arr2);

    // print_matrix(&a);
    print_matrix(&b);

    int r = s21_transpose(&b, &c);

    printf("%d\n", r);
    
    print_matrix(&c);
    // s21_remove_matrix(&a);
    // s21_remove_matrix(&b);
}

