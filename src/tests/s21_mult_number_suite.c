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

START_TEST(test_mult_number) {
  matrix_t A, C, res;

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  s21_create_matrix(2, 2, &C);
  C.matrix[0][0] = 2;
  C.matrix[0][1] = 4;
  C.matrix[1][0] = 6;
  C.matrix[1][1] = 8;

  ck_assert_int_eq(s21_mult_number(&A, 2, &res), 0);

  ck_assert_int_eq(s21_eq_matrix(&res, &C), 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_mult_number_error) {
  int code = s21_mult_number(NULL, 2, NULL);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(test_mult_number_error_2) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  int code = s21_mult_number(&A, 2, NULL);
  ck_assert_int_eq(code, 1);
  s21_remove_matrix(&A);
}
END_TEST

Suite *s21_mult_number_suite(void) {
  Suite *s = suite_create("s21_mult_number");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, mult_num_test1);
  tcase_add_test(tc, test_mult_number);
  tcase_add_test(tc, test_mult_number_error);
  tcase_add_test(tc, test_mult_number_error_2);


  suite_add_tcase(s, tc);
  return s;
}
