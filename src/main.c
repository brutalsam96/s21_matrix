#include "s21_matrix.h"

int main(){
    matrix_t  b, c;
    double rr;
    s21_create_matrix(3,3,&b);
    double arr[16] = {2,5,7,6,3,4,5,-2,-3};

    assign_value(&b, arr);

    // print_matrix(&a);
    print_matrix(&b);
    // s21_calc_complements(&b, &c);
    s21_inverse_matrix(&b, &c);
    // int r = s21_determinant(&b, &rr);
    // printf("%lf\n", y);
    
    // print_matrix(&c);
    // s21_remove_matrix(&a);
    // s21_remove_matrix(&b);
}

