#include "tests.h"

START_TEST(test_sub_matrix) {
  matrix_t A, B, C, res;

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  s21_create_matrix(2, 2, &B);
  B.matrix[0][0] = 1;
  B.matrix[0][1] = 2;
  B.matrix[1][0] = 3;
  B.matrix[1][1] = 4;

  s21_create_matrix(2, 2, &C);
  C.matrix[0][0] = 0;
  C.matrix[0][1] = 0;
  C.matrix[1][0] = 0;
  C.matrix[1][1] = 0;

  ck_assert_int_eq(s21_sub_matrix(&A, &B, &res), 0);

  ck_assert_int_eq(s21_eq_matrix(&res, &C), 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_sub_matrix_error) {
  int code = s21_sub_matrix(NULL, NULL, NULL);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(test_sub_matrix_error_2) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  int code = s21_sub_matrix(&A, NULL, NULL);
  ck_assert_int_eq(code, 1);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_sub_matrix_error_3) {
  matrix_t A, B, res;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 2, &B);

  int code = s21_sub_matrix(&A, &B, &res);
  ck_assert_int_eq(code, 2);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_sub_matrix_error_4) {
  matrix_t A, B, res;
  s21_create_matrix(3, 2, &A);
  s21_create_matrix(2, 2, &B);

  int code = s21_sub_matrix(&A, &B, &res);
  ck_assert_int_eq(code, 2);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_sub_matrix_error_5) {
  matrix_t A, B;
  s21_create_matrix(3, 2, &A);
  s21_create_matrix(2, 2, &B);

  int code = s21_sub_matrix(&A, &B, NULL);
  ck_assert_int_eq(code, 1);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_sub_matrix_error_6) {
  matrix_t A, B, res;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 5, &B);

  int code = s21_sub_matrix(&A, &B, &res);
  ck_assert_int_eq(code, 2);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

Suite *s21_sub_matrix_suite(void) {
  Suite *s = suite_create("s21_sub_matrix");
  TCase *tc = tcase_create("Core");
  
  tcase_add_test(tc, test_sub_matrix);
  tcase_add_test(tc, test_sub_matrix_error);
  tcase_add_test(tc, test_sub_matrix_error_2);
  tcase_add_test(tc, test_sub_matrix_error_3);
  tcase_add_test(tc, test_sub_matrix_error_4);
  tcase_add_test(tc, test_sub_matrix_error_5);
  tcase_add_test(tc, test_sub_matrix_error_6);


  suite_add_tcase(s, tc);
  return s;
}