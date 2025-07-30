#include "tests.h"

START_TEST(mult_num_test1) {
    int rows = 3;
    int cols = 3;
    matrix_t a,r, ar;

    s21_create_matrix(rows, cols, &a);
    s21_create_matrix(rows, cols, &ar);
    assign_value(&a, (double[]){1.1, 2.2, 3.3, 4, 5, 6, 7, 8, 9});
    assign_value(&ar, (double[]){2.2, 4.4, 6.6, 8, 10, 12, 14, 16, 18});
    int ret = s21_mult_number(&a, 2.0, &r);
    ck_assert_int_eq(ret, 0);
    ck_assert_int_eq(s21_eq_matrix(&r, &ar), 1);
    s21_remove_matrix(&a);
    s21_remove_matrix(&r);
    s21_remove_matrix(&ar);
}
END_TEST


Suite *s21_mult_number_suite(void) {
  Suite *s = suite_create("s21_mult_number");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, mult_num_test1);


  suite_add_tcase(s, tc);
  return s;
}
