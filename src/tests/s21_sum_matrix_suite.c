#include "tests.h"

START_TEST(sum_test1) {
    int rows = 3;
    int cols = 3;
    matrix_t a,b,r, ar;
    s21_create_matrix(rows, cols, &a);
    s21_create_matrix(rows, cols, &b);
    s21_create_matrix(0, 0, &r);
    s21_create_matrix(rows, cols, &ar);
    assign_value(&a, (double[]){1.1, 2.2, 3.3, 4, 5, 6, 7, 8, 9});
    assign_value(&b, (double[]){1.1, 2.2, 3.3, 4, 5, 6, 7, 8, 9});
    assign_value(&ar, (double[]){2.2, 4.4, 6.6, 8, 10, 12, 14, 16, 18});
    int ret = s21_sum_matrix(&a, &b, &r);
    ck_assert_int_eq(ret, 0);
    ck_assert_int_eq(s21_eq_matrix(&r, &ar), 1);
    s21_remove_matrix(&a);
    s21_remove_matrix(&b);
    s21_remove_matrix(&r);
    s21_remove_matrix(&ar);
}
END_TEST

START_TEST(sum_test2) {
    int rows = 3;
    int cols = 3;
    matrix_t a,b,r;
    s21_create_matrix(rows, cols, &a);
    s21_create_matrix(rows, 7, &b);
    s21_create_matrix(1, 1, &r);
    assign_value(&a, (double[]){1.1, 2.2, 3.3, 4, 5, 6, 7, 8, 9});
    assign_value(&b, (double[]){1.1, 2.2, 3.3, 4, 5, 6, 7, 8, 9});
    int ret = s21_sum_matrix(&a, &b, &r);
    ck_assert_int_eq(ret, 2);
    s21_remove_matrix(&a);
    s21_remove_matrix(&b);
    s21_remove_matrix(&r);
}
END_TEST


Suite *s21_sum_matrix_suite(void) {
  Suite *s = suite_create("s21_sub_matrix");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, sum_test1);
  tcase_add_test(tc, sum_test2);


  suite_add_tcase(s, tc);
  return s;
}
