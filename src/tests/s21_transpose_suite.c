#include "tests.h"

START_TEST(test_transpose_matrix) {
  matrix_t A, C, res;

  s21_create_matrix(3, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 5;
  A.matrix[2][0] = 3;
  A.matrix[2][1] = 6;

  s21_create_matrix(2, 3, &C);
  C.matrix[0][0] = 1;
  C.matrix[0][1] = 2;
  C.matrix[0][2] = 3;
  C.matrix[1][0] = 4;
  C.matrix[1][1] = 5;
  C.matrix[1][2] = 6;

  ck_assert_int_eq(s21_transpose(&A, &res), 0);

  ck_assert_int_eq(s21_eq_matrix(&res, &C), 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_transpose_matrix_2) {
  matrix_t A, C, res;

  s21_create_matrix(3, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 5;
  A.matrix[2][0] = 3;
  A.matrix[2][1] = 6;

  s21_create_matrix(2, 3, &C);
  C.matrix[0][0] = 1;
  C.matrix[0][1] = 2;
  C.matrix[0][2] = 3;
  C.matrix[1][0] = 4;
  C.matrix[1][1] = 5;
  C.matrix[1][2] = 6;

  ck_assert_int_eq(s21_transpose(&C, &res), 0);

  ck_assert_int_eq(s21_eq_matrix(&res, &A), 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&C);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_transpose_error) {
  matrix_t A;

  s21_create_matrix(3, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 5;
  A.matrix[2][0] = 3;
  A.matrix[2][1] = 6;

  ck_assert_int_eq(s21_transpose(&A, NULL), 1);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_transpose_error_2) {
  matrix_t res;

  ck_assert_int_eq(s21_transpose(NULL, &res), 1);
}
END_TEST

START_TEST(test_determinant_1) {
  matrix_t A;
  double res = 0, original = -2;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  ck_assert_int_eq(s21_determinant(&A, &res), 0);

  ck_assert_double_eq_tol(res, original, 1e-7);

  s21_remove_matrix(&A);
}
END_TEST


Suite *s21_transpose_suite(void) {
  Suite *s = suite_create("s21_transpose");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, test_transpose_matrix);
  tcase_add_test(tc, test_transpose_matrix_2);
  tcase_add_test(tc, test_transpose_error);
  tcase_add_test(tc, test_transpose_error_2);

  suite_add_tcase(s, tc);
  return s;
}