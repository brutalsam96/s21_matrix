#include "tests.h"

START_TEST(test_mult_matrix) {
  matrix_t A, B, C, res;

  s21_create_matrix(3, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 5;
  A.matrix[2][0] = 3;
  A.matrix[2][1] = 6;

  s21_create_matrix(2, 3, &B);
  B.matrix[0][0] = 1;
  B.matrix[0][1] = -1;
  B.matrix[0][2] = 1;
  B.matrix[1][0] = 2;
  B.matrix[1][1] = 3;
  B.matrix[1][2] = 4;

  s21_create_matrix(3, 3, &C);
  C.matrix[0][0] = 9;
  C.matrix[0][1] = 11;
  C.matrix[0][2] = 17;
  C.matrix[1][0] = 12;
  C.matrix[1][1] = 13;
  C.matrix[1][2] = 22;
  C.matrix[2][0] = 15;
  C.matrix[2][1] = 15;
  C.matrix[2][2] = 27;

  ck_assert_int_eq(s21_mult_matrix(&A, &B, &res), 0);

  ck_assert_int_eq(s21_eq_matrix(&res, &C), 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_mult_matrix_2) {
  matrix_t A, B, C, res;

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 8;
  A.matrix[1][1] = 8;

  s21_create_matrix(2, 1, &B);
  B.matrix[0][0] = 1;
  B.matrix[1][0] = 5;

  s21_create_matrix(2, 1, &C);
  C.matrix[0][0] = 21;
  C.matrix[1][0] = 48;

  ck_assert_int_eq(s21_mult_matrix(&A, &B, &res), 0);

  ck_assert_int_eq(s21_eq_matrix(&res, &C), 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_mult_matrix_3) {
  matrix_t A, B, C, res;

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 8;
  A.matrix[1][1] = 8;

  s21_create_matrix(2, 2, &B);
  B.matrix[0][0] = 1;
  B.matrix[0][1] = 5; 
  B.matrix[1][0] = 8;
  B.matrix[1][1] = 8;

  s21_create_matrix(2, 2, &C);
  C.matrix[0][0] = 33;
  C.matrix[0][1] = 37;
  C.matrix[1][0] = 72;
  C.matrix[1][1] = 104;

  ck_assert_int_eq(s21_mult_matrix(&A, &B, &res), 0);
  ck_assert_int_eq(s21_eq_matrix(&C, &res), 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_mult_error) {
  matrix_t A, B, res;

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 8;
  A.matrix[1][1] = 8;

  s21_create_matrix(2, 1, &B);
  B.matrix[0][0] = 1;
  B.matrix[1][0] = 5;

  ck_assert_int_eq(s21_mult_matrix(&B, &A, &res), 2);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_mult_error_2) {
  matrix_t A, B;

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 8;
  A.matrix[1][1] = 8;

  s21_create_matrix(2, 1, &B);
  B.matrix[0][0] = 1;
  B.matrix[1][0] = 5;

  ck_assert_int_eq(s21_mult_matrix(&B, &A, NULL), 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_mult_error_3) {
  matrix_t A;

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 8;
  A.matrix[1][1] = 8;

  ck_assert_int_eq(s21_mult_matrix(&A, NULL, NULL), 1);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_mult_error_4) {
  matrix_t A;

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 4;
  A.matrix[1][0] = 8;
  A.matrix[1][1] = 8;

  ck_assert_int_eq(s21_mult_matrix(NULL, &A, NULL), 1);

  s21_remove_matrix(&A);
}
END_TEST

Suite *s21_mult_matrix_suite(void) {
  Suite *s = suite_create("s21_mult_matrix");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_mult_matrix);
  tcase_add_test(tc, test_mult_matrix_2);
  tcase_add_test(tc, test_mult_matrix_3);
  tcase_add_test(tc, test_mult_error);
  tcase_add_test(tc, test_mult_error_2);
  tcase_add_test(tc, test_mult_error_3);
  tcase_add_test(tc, test_mult_error_4);

  suite_add_tcase(s, tc);
  return s;
}