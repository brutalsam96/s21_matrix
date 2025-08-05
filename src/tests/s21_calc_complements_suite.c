
#include "tests.h"

START_TEST(test_calc_complements_1) {
  matrix_t A, res, original;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 0;
  A.matrix[1][1] = 4;
  A.matrix[1][2] = 2;
  A.matrix[2][0] = 5;
  A.matrix[2][1] = 2;
  A.matrix[2][2] = 1;

  s21_create_matrix(3, 3, &original);
  original.matrix[0][0] = 0;
  original.matrix[0][1] = 10;
  original.matrix[0][2] = -20;
  original.matrix[1][0] = 4;
  original.matrix[1][1] = -14;
  original.matrix[1][2] = 8;
  original.matrix[2][0] = -8;
  original.matrix[2][1] = -2;
  original.matrix[2][2] = 4;

  ck_assert_int_eq(s21_calc_complements(&A, &res), 0);

  ck_assert_int_eq(s21_eq_matrix(&res, &original), 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&original);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_calc_complements_2) {
  matrix_t A;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 0;
  A.matrix[1][1] = 4;
  A.matrix[1][2] = 2;
  A.matrix[2][0] = 5;
  A.matrix[2][1] = 2;
  A.matrix[2][2] = 1;

  ck_assert_int_eq(s21_calc_complements(&A, NULL), 1);

  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_calc_complements_3) {
  matrix_t res;

  ck_assert_int_eq(s21_calc_complements(NULL, &res), 1);
}
END_TEST

START_TEST(test_calc_complements_4) {
  matrix_t A, res, original;

  s21_create_matrix(2, 2, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[1][0] = 3;
  A.matrix[1][1] = 4;

  s21_create_matrix(2, 2, &original);
  original.matrix[0][0] = 4;
  original.matrix[0][1] = -3;
  original.matrix[1][0] = -2;
  original.matrix[1][1] = 1;

  ck_assert_int_eq(s21_calc_complements(&A, &res), 0);
  ck_assert_int_eq(s21_eq_matrix(&res, &original), 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&res);
  s21_remove_matrix(&original);
}
END_TEST

START_TEST(test_calc_complements_5) {
  matrix_t A, res, original;

  s21_create_matrix(3, 3, &A);
  A.matrix[0][0] = 0;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 1;
  A.matrix[1][0] = 1;
  A.matrix[1][1] = 0;
  A.matrix[1][2] = 4;
  A.matrix[2][0] = 5;
  A.matrix[2][1] = 2;
  A.matrix[2][2] = 3;

  s21_create_matrix(3, 3, &original);
  original.matrix[0][0] = -8;
  original.matrix[0][1] = 17;
  original.matrix[0][2] = 2;
  original.matrix[1][0] = -4;
  original.matrix[1][1] = -5;
  original.matrix[1][2] = 10;
  original.matrix[2][0] = 8;
  original.matrix[2][1] = 1;
  original.matrix[2][2] = -2;

  ck_assert_int_eq(s21_calc_complements(&A, &res), 0);
  ck_assert_int_eq(s21_eq_matrix(&res, &original), 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&res);
  s21_remove_matrix(&original);
}
END_TEST

START_TEST(test_calc_complements_identity) {
  matrix_t A, res, original;

  s21_create_matrix(4, 4, &A);
  s21_create_matrix(4, 4, &original);

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      A.matrix[i][j] = (i == j) ? 1 : 0;
    }
  }

  original.matrix[0][0] = 1;
  original.matrix[0][1] = 0;
  original.matrix[0][2] = 0;
  original.matrix[0][3] = 0;
  original.matrix[1][0] = 0;
  original.matrix[1][1] = 1;
  original.matrix[1][2] = 0;
  original.matrix[1][3] = 0;
  original.matrix[2][0] = 0;
  original.matrix[2][1] = 0;
  original.matrix[2][2] = 1;
  original.matrix[2][3] = 0;
  original.matrix[3][0] = 0;
  original.matrix[3][1] = 0;
  original.matrix[3][2] = 0;
  original.matrix[3][3] = 1;

  ck_assert_int_eq(s21_calc_complements(&A, &res), 0);
  ck_assert_int_eq(s21_eq_matrix(&res, &original), 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&res);
  s21_remove_matrix(&original);
}
END_TEST

START_TEST(test_calc_complements_6) {
  matrix_t A, res;

  s21_create_matrix(2, 3, &A);
  A.matrix[0][0] = 1;
  A.matrix[0][1] = 2;
  A.matrix[0][2] = 3;
  A.matrix[1][0] = 4;
  A.matrix[1][1] = 5;
  A.matrix[1][2] = 6;

  ck_assert_int_eq(s21_calc_complements(&A, &res), 2);

  s21_remove_matrix(&A);
}
END_TEST

Suite *s21_calc_complements_suite(void) {
    Suite *s = suite_create("calc_components_test");
    TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_calc_complements_1);
  tcase_add_test(tc, test_calc_complements_2);
  tcase_add_test(tc, test_calc_complements_3);
  tcase_add_test(tc, test_calc_complements_4);
  tcase_add_test(tc, test_calc_complements_5);
  tcase_add_test(tc, test_calc_complements_identity);
  tcase_add_test(tc, test_calc_complements_6);

    suite_add_tcase(s, tc);
    return s;
}