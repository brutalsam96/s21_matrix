
#include "tests.h"

START_TEST(test_create_matrix_success) {
  matrix_t m;
  int code = s21_create_matrix(3, 3, &m);
  ck_assert_int_eq(code, 0);
  ck_assert_ptr_nonnull(m.matrix);
  ck_assert_int_eq(m.rows, 3);
  ck_assert_int_eq(m.columns, 3);
  s21_remove_matrix(&m);
}
END_TEST

START_TEST(test_create_matrix_invalid) {
  matrix_t m;
  int code = s21_create_matrix(-5, 2, &m);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(test_create_matrix_invalid_2) {
#line 22
  int code = s21_create_matrix(2, 2, NULL);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(test_create_matrix_invalid_3) {
  matrix_t m;
  int code = s21_create_matrix(2, -2, &m);
  ck_assert_int_eq(code, 1);
}
END_TEST

Suite *s21_create_matrix_suite(void) {
  Suite *s = suite_create("s21_create");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, test_create_matrix_success);
  tcase_add_test(tc, test_create_matrix_invalid);
  tcase_add_test(tc, test_create_matrix_invalid_2);
  tcase_add_test(tc, test_create_matrix_invalid_3);
  ;

  suite_add_tcase(s, tc);
  return s;
}
