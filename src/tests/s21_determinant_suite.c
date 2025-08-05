#include "tests.h"

START_TEST(test_determinant_1) {
  matrix_t A;
  double res = 0, original = -2;
  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  ck_assert_int_eq(s21_determinant(&A, &res),  0);

  ck_assert_double_eq_tol(res, original, 1e-7);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_2) {
  matrix_t A;
  double res = 0, original = 0;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;
  A.matrix[2][0] = 7;
  A.matrix[2][1] = 8;
  A.matrix[2][2] = 9;

  ck_assert_int_eq(s21_determinant(&A, &res),  0);

  ck_assert_double_eq_tol(res, original, 1e-7);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_3) {
  matrix_t A;
  double res = 0, original = 3;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 0;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;
  A.matrix[2][0] = 7;
  A.matrix[2][1] = 8;
  A.matrix[2][2] = 9;

  ck_assert_int_eq(s21_determinant(&A, &res),  0);

  ck_assert_double_eq_tol(res, original, 1e-7);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_4) {
  matrix_t A;
  double res = 0, original = 84;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 0;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 0;
  A.matrix[1][1] = 0;
  A.matrix[1][2] = 6;
  A.matrix[2][0] = 7;
  A.matrix[2][1] = 8;
  A.matrix[2][2] = 9;

  ck_assert_int_eq(s21_determinant(&A, &res),  0);

  ck_assert_double_eq_tol(res, original, 1e-7);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_5) {
  matrix_t A;
  double res = 0, original = -1;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 1;
  A.matrix[0][2] = 1;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 2;
  A.matrix[1][2] = 3;
  A.matrix[2][0] = 4;
  A.matrix[2][1] = 5;
  A.matrix[2][2] = 6;

  ck_assert_int_eq(s21_determinant(&A, &res),  0);

  ck_assert_double_eq_tol(res, original, 1e-7);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_6) {
  matrix_t A;
  double res = 0;

  s21_create_matrix(3, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 1;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 2;
  A.matrix[2][0] = 4;
  A.matrix[2][1] = 5;

  ck_assert_int_eq(s21_determinant(&A, &res), 2);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_7) {
  matrix_t A;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 1;
  A.matrix[0][2] = 1;
  A.matrix[1][0] = 2;
  A.matrix[1][1] = 2;
  A.matrix[1][2] = 3;
  A.matrix[2][0] = 4;
  A.matrix[2][1] = 5;
  A.matrix[2][2] = 6;

  ck_assert_int_eq(s21_determinant(&A, NULL), 1);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_8) {
  ck_assert_int_eq(s21_determinant(NULL, NULL), 1);
}
END_TEST

START_TEST(test_determinant_zero_row) {
  matrix_t A;
  double res = 1.0;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 0;
  A.matrix[0][1] = 0;
  A.matrix[0][2] = 0;
  A.matrix[1][0] = 1;
  A.matrix[1][1] = 2;
  A.matrix[1][2] = 3;
  A.matrix[2][0] = 4;
  A.matrix[2][1] = 5;
  A.matrix[2][2] = 6;

  ck_assert_int_eq(s21_determinant(&A, &res),  0);
  ck_assert_double_eq_tol(res, 0.0, 1e-7);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_duplicate_rows) {
  matrix_t A;
  double res = 1.0;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 1;
  A.matrix[1][1] = 2;
  A.matrix[1][2] = 3;
  A.matrix[2][0] = 4;
  A.matrix[2][1] = 5;
  A.matrix[2][2] = 6;

  ck_assert_int_eq(s21_determinant(&A, &res),  0);
  ck_assert_double_eq_tol(res, 0.0, 1e-7);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_identity) {
  matrix_t A;
  double res = 0.0;

  s21_create_matrix(4, 4, &A);
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      A.matrix[i][j] = (i == j) ? 1.0 : 0.0;
    }
  }

  ck_assert_int_eq(s21_determinant(&A, &res),  0);
  ck_assert_double_eq_tol(res, 1.0, 1e-7);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_upper_triangular) {
  matrix_t A;
  double res = 0.0;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 2;
  A.matrix[0][1] = 3;
  A.matrix[0][2] = 1;
  A.matrix[1][0] = 0;
  A.matrix[1][1] = 4;
  A.matrix[1][2] = 5;
  A.matrix[2][0] = 0;
  A.matrix[2][1] = 0;
  A.matrix[2][2] = 6;

  ck_assert_int_eq(s21_determinant(&A, &res),  0);
  ck_assert_double_eq_tol(res, 2 * 4 * 6, 1e-7);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_1x1) {
  matrix_t A;
  double res = 0.0;

  s21_create_matrix(1, 1, &A);
  A.matrix[0][0] = 42.0;

  ck_assert_int_eq(s21_determinant(&A, &res),  0);
  ck_assert_double_eq_tol(res, 42.0, 1e-7);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_negative_fractions) {
  matrix_t A;
  double res = 0.0;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = -1.5;
  A.matrix[0][1] = 2.0;
  A.matrix[0][2] = 3.5;
  A.matrix[1][0] = 4.25;
  A.matrix[1][1] = -5.0;
  A.matrix[1][2] = 6.0;
  A.matrix[2][0] = 7.75;
  A.matrix[2][1] = 8.0;
  A.matrix[2][2] = -9.0;

  ck_assert_int_eq(s21_determinant(&A, &res),  0);
  ck_assert_double_eq_tol(res, 428.625, 1e-07);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_tiny_values) {
  matrix_t A;
  double res = 0.0;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1e-10;
  A.matrix[0][1] = 2e-10;
  A.matrix[0][2] = 3e-10;
  A.matrix[1][0] = 4e-10;
  A.matrix[1][1] = 5e-10;
  A.matrix[1][2] = 6e-10;
  A.matrix[2][0] = 7e-10;
  A.matrix[2][1] = 8e-10;
  A.matrix[2][2] = 9e-10;

  ck_assert_int_eq(s21_determinant(&A, &res),  0);
  ck_assert_double_eq_tol(res, 0.0, 1e-20);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_large_4x4) {
  matrix_t A;
  double res = 0.0;

  s21_create_matrix(4, 4, &A);
  A.matrix[0][0] = 3;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 0;
  A.matrix[0][3] = 1;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 0;
  A.matrix[1][2] = 1;
  A.matrix[1][3] = 2;
  A.matrix[2][0] = 3;
  A.matrix[2][1] = 0;
  A.matrix[2][2] = 2;
  A.matrix[2][3] = 1;
  A.matrix[3][0] = 9;
  A.matrix[3][1] = 2;
  A.matrix[3][2] = 3;
  A.matrix[3][3] = 1;

  ck_assert_int_eq(s21_determinant(&A, &res),  0);
  ck_assert_double_eq_tol(res, 24.0, 1e-07);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_determinant_almost_identity) {
  matrix_t A;
  double res = 0.0;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1.0;
  A.matrix[0][1] = 0.0;
  A.matrix[0][2] = 0.0;
  A.matrix[1][0] = 0.0;
  A.matrix[1][1] = 1.0;
  A.matrix[1][2] = 0.0;
  A.matrix[2][0] = 0.0;
  A.matrix[2][1] = 0.0;
  A.matrix[2][2] = 0.999999;

  ck_assert_int_eq(s21_determinant(&A, &res),  0);
  ck_assert_double_eq_tol(res, 0.999999, 1e-7);

  s21_remove_matrix(&A);
}
END_TEST


Suite *s21_determinant_suite(void) {
    Suite *s = suite_create("determinant_test");
    TCase *tc = tcase_create("Core");

    tcase_add_test(tc, test_determinant_1);
    tcase_add_test(tc, test_determinant_2);
    tcase_add_test(tc, test_determinant_3);
    tcase_add_test(tc, test_determinant_4);
    tcase_add_test(tc, test_determinant_5);
    tcase_add_test(tc, test_determinant_6);
    tcase_add_test(tc, test_determinant_7);
    tcase_add_test(tc, test_determinant_8);
    tcase_add_test(tc, test_determinant_zero_row);
    tcase_add_test(tc, test_determinant_duplicate_rows);
    tcase_add_test(tc, test_determinant_identity);
    tcase_add_test(tc, test_determinant_upper_triangular);
    tcase_add_test(tc, test_determinant_1x1);
    tcase_add_test(tc, test_determinant_negative_fractions);
    tcase_add_test(tc, test_determinant_tiny_values);
    tcase_add_test(tc, test_determinant_large_4x4);
    tcase_add_test(tc, test_determinant_almost_identity);

    suite_add_tcase(s, tc);
    return s;
}