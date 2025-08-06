#include "tests.h"

int main(void) {
  int failed = 0;
  Suite *s_array[] = {s21_create_matrix_suite(),
                      s21_eq_matrix_suite(),
                      s21_sum_matrix_suite(),
                      s21_sub_matrix_suite(),
                      s21_mult_number_suite(),
                      s21_mult_matrix_suite(),
                      s21_transpose_suite(),
                      s21_calc_complements_suite(),
                      s21_determinant_suite(),
                      s21_inverse_matrix_suite(),
                      NULL};

  for (int i = 0; s_array[i] != NULL; i++) {
    SRunner *sr = srunner_create(s_array[i]);
    srunner_set_fork_status(sr, CK_NOFORK);
    srunner_run_all(sr, CK_NORMAL);
    failed += srunner_ntests_failed(sr);
    srunner_free(sr);
  }

  printf("Overall failed: %d\n", failed);
  return (failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}

// TODO need test case for 1x1 2x2 matrices