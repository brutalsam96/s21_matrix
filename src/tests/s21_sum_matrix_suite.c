#include "tests.h"

// Happy path: simple 3x3 sum with fractional values
START_TEST(sum_test1) {
    int rows = 3;
    int cols = 3;
    matrix_t a,b,r, ar;
    s21_create_matrix(rows, cols, &a);
    s21_create_matrix(rows, cols, &b);
    s21_matrix_init(&r);
    s21_create_matrix(rows, cols, &ar);
    assign_value(&a, (double[]){1.1, 2.2, 3.3, 4, 5, 6, 7, 8, 9});
    assign_value(&b, (double[]){1.1, 2.2, 3.3, 4, 5, 6, 7, 8, 9});
    assign_value(&ar, (double[]){2.2, 4.4, 6.6, 8, 10, 12, 14, 16, 18});
    int ret = s21_sum_matrix(&a, &b, &r);
    ck_assert_int_eq(ret, SUCCESS);
    ck_assert_int_eq(s21_eq_matrix(&r, &ar), COMP_SUCCESS);
    s21_remove_matrix(&a);
    s21_remove_matrix(&b);
    s21_remove_matrix(&r);
    s21_remove_matrix(&ar);
}
END_TEST

// Error: mismatched columns
START_TEST(sum_test2) {
    int rows = 3;
    matrix_t a,b,r;
    s21_create_matrix(rows, 3, &a);
    s21_create_matrix(rows, 7, &b);
    s21_matrix_init(&r);
    assign_value(&a, (double[]){1.1, 2.2, 3.3, 4, 5, 6, 7, 8, 9});
    assign_value(&b, (double[]){1.1, 2.2, 3.3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21});
    int ret = s21_sum_matrix(&a, &b, &r);
    ck_assert_int_eq(ret, ERROR);
    s21_remove_matrix(&a);
    s21_remove_matrix(&b);
    s21_remove_matrix(&r);
}
END_TEST

// Error: mismatched rows
START_TEST(sum_test3_mismatch_rows) {
    matrix_t a,b,r;
    s21_create_matrix(2, 3, &a);
    s21_create_matrix(3, 3, &b);
    s21_matrix_init(&r);
    assign_value(&a, (double[]){1,2,3,4,5,6});
    assign_value(&b, (double[]){1,2,3,4,5,6,7,8,9});
    int ret = s21_sum_matrix(&a, &b, &r);
    ck_assert_int_eq(ret, ERROR);
    s21_remove_matrix(&a);
    s21_remove_matrix(&b);
    s21_remove_matrix(&r);
}
END_TEST

// Error: NULL pointer arguments
START_TEST(sum_test4_null_args) {
    matrix_t a,b,r;
    s21_create_matrix(1, 1, &a);
    s21_create_matrix(1, 1, &b);
    s21_matrix_init(&r);
    int ret1 = s21_sum_matrix(NULL, &b, &r);
    int ret2 = s21_sum_matrix(&a, NULL, &r);
    int ret3 = s21_sum_matrix(&a, &b, NULL);
    ck_assert_int_eq(ret1, FAILURE);
    ck_assert_int_eq(ret2, FAILURE);
    ck_assert_int_eq(ret3, FAILURE);
    s21_remove_matrix(&a);
    s21_remove_matrix(&b);
    s21_remove_matrix(&r);
}
END_TEST

// Precision: tiny + huge where sum still finite
START_TEST(sum_test5_precision) {
    matrix_t a,b,r, ar;
    s21_create_matrix(2, 2, &a);
    s21_create_matrix(2, 2, &b);
    s21_matrix_init(&r);
    s21_create_matrix(2, 2, &ar);

    assign_value(&a, (double[]){1e308, 1e-7, -1e308, 0.0});
    assign_value(&b, (double[]){1.0, 1e-7, -2.0, -0.0});
    // Expected results
    assign_value(&ar, (double[]){1e308 + 1.0, 2e-7, -1e308 - 2.0, 0.0});

    int ret = s21_sum_matrix(&a, &b, &r);
    ck_assert_int_eq(ret, SUCCESS);
    ck_assert_int_eq(s21_eq_matrix(&r, &ar), COMP_SUCCESS);

    s21_remove_matrix(&a);
    s21_remove_matrix(&b);
    s21_remove_matrix(&r);
    s21_remove_matrix(&ar);
}
END_TEST

// Size-1 and non-square matrices
START_TEST(sum_test6_various_sizes) {
    // 1x1
    matrix_t a1,b1,r1, er1;
    s21_create_matrix(1,1,&a1);
    s21_create_matrix(1,1,&b1);
    s21_matrix_init(&r1);
    s21_create_matrix(1,1,&er1);
    assign_value(&a1,(double[]){-3.14});
    assign_value(&b1,(double[]){2.0});
    assign_value(&er1,(double[]){-1.14});
    ck_assert_int_eq(s21_sum_matrix(&a1,&b1,&r1), SUCCESS);
    ck_assert_int_eq(s21_eq_matrix(&r1,&er1), COMP_SUCCESS);

    // 1xN
    matrix_t a2,b2,r2, er2;
    s21_create_matrix(1,4,&a2);
    s21_create_matrix(1,4,&b2);
    s21_matrix_init(&r2);
    s21_create_matrix(1,4,&er2);
    assign_value(&a2,(double[]){1,2,3,4});
    assign_value(&b2,(double[]){4,3,2,1});
    assign_value(&er2,(double[]){5,5,5,5});
    ck_assert_int_eq(s21_sum_matrix(&a2,&b2,&r2), SUCCESS);
    ck_assert_int_eq(s21_eq_matrix(&r2,&er2), COMP_SUCCESS);

    // Nx1
    matrix_t a3,b3,r3, er3;
    s21_create_matrix(4,1,&a3);
    s21_create_matrix(4,1,&b3);
    s21_matrix_init(&r3);
    s21_create_matrix(4,1,&er3);
    assign_value(&a3,(double[]){1,2,3,4});
    assign_value(&b3,(double[]){-1,-2,-3,-4});
    assign_value(&er3,(double[]){0,0,0,0});
    ck_assert_int_eq(s21_sum_matrix(&a3,&b3,&r3), SUCCESS);
    ck_assert_int_eq(s21_eq_matrix(&r3,&er3), COMP_SUCCESS);

    s21_remove_matrix(&a1); s21_remove_matrix(&b1); s21_remove_matrix(&r1); s21_remove_matrix(&er1);
    s21_remove_matrix(&a2); s21_remove_matrix(&b2); s21_remove_matrix(&r2); s21_remove_matrix(&er2);
    s21_remove_matrix(&a3); s21_remove_matrix(&b3); s21_remove_matrix(&r3); s21_remove_matrix(&er3);
}
END_TEST

// // Result pointer equal to input (in-place) - current implementation always recreates result,
// // but we still validate behavior doesn't crash and returns expected values if r==a or r==b.
// START_TEST(sum_test7_inplace_result_is_a) {
//     matrix_t a,b,ar,r;
//     s21_create_matrix(2,2,&a);
//     s21_create_matrix(2,2,&b);
//     s21_matrix_init(&r);
//     s21_create_matrix(2,2,&ar);
//     assign_value(&a,(double[]){1,2,3,4});
//     assign_value(&b,(double[]){10,20,30,40});
//     assign_value(&ar,(double[]){11,22,33,44});
//     // Call with result == &a
//     int ret = s21_sum_matrix(&a,&b,&a);
//     ck_assert_int_eq(ret, SUCCESS);
//     ck_assert_int_eq(s21_eq_matrix(&r,&ar), COMP_SUCCESS);
//     s21_remove_matrix(&a);
//     s21_remove_matrix(&b);
//     s21_remove_matrix(&ar);
//     s21_remove_matrix(&r);
// }
// END_TEST

// START_TEST(sum_test8_inplace_result_is_b) {
//     matrix_t a,b,br,r;
//     s21_create_matrix(2,2,&a);
//     s21_create_matrix(2,2,&b);
//     s21_create_matrix(2,2,&br);
//     s21_matrix_init(&r);
//     assign_value(&a,(double[]){5,6,7,8});
//     assign_value(&b,(double[]){1,2,3,4});
//     assign_value(&br,(double[]){6,8,10,12});
//     // Call with result == &b
//     int ret = s21_sum_matrix(&a,&b,&b);
//     ck_assert_int_eq(ret, SUCCESS);
//     ck_assert_int_eq(s21_eq_matrix(&r,&br), COMP_SUCCESS);
//     s21_remove_matrix(&a);
//     s21_remove_matrix(&b);
//     s21_remove_matrix(&br);
//     s21_remove_matrix(&r);
// }
// END_TEST

// Ensure result stays untouched on mismatch (implementation creates new result only on match;
// we prefill r to sentinel and make sure function doesn't return SUCCESS)
START_TEST(sum_test9_result_untouched_on_error) {
    matrix_t a,b,r, r_before;
    s21_create_matrix(2,2,&a);
    s21_create_matrix(2,3,&b);
    s21_create_matrix(2,2,&r);
    s21_create_matrix(2,2,&r_before);
    assign_value(&a,(double[]){1,2,3,4});
    assign_value(&b,(double[]){1,2,3,4,5,6});
    assign_value(&r,(double[]){9,9,9,9});
    assign_value(&r_before,(double[]){9,9,9,9});
    int ret = s21_sum_matrix(&a,&b,&r);
    ck_assert_int_eq(ret, ERROR);
    // size should remain 2x2, and data unchanged
    ck_assert_int_eq(r.rows, 2);
    ck_assert_int_eq(r.columns, 2);
    ck_assert_int_eq(s21_eq_matrix(&r,&r_before), COMP_SUCCESS);
    s21_remove_matrix(&a);
    s21_remove_matrix(&b);
    s21_remove_matrix(&r);
    s21_remove_matrix(&r_before);
}
END_TEST

// Zeros and negatives: ensure arithmetic correctness including -0.0
START_TEST(sum_test10_zero_and_negatives) {
    matrix_t a,b,r, er;
    s21_create_matrix(2,3,&a);
    s21_create_matrix(2,3,&b);
    s21_create_matrix(0,0,&r);
    s21_create_matrix(2,3,&er);
    assign_value(&a,(double[]){0.0, -0.0, -1.5, 2.5, -3.0, 4.0});
    assign_value(&b,(double[]){0.0,  0.0,  1.5, -2.5,  3.0, -4.0});
    assign_value(&er,(double[]){0.0,  0.0,  0.0,  0.0,  0.0,  0.0});
    int ret = s21_sum_matrix(&a,&b,&r);
    ck_assert_int_eq(ret, SUCCESS);
    ck_assert_int_eq(s21_eq_matrix(&r,&er), COMP_SUCCESS);
    s21_remove_matrix(&a);
    s21_remove_matrix(&b);
    s21_remove_matrix(&r);
    s21_remove_matrix(&er);
}
END_TEST

START_TEST(test_sum_matrix) {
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
  C.matrix[0][0] = 2;
  C.matrix[0][1] = 4;
  C.matrix[1][0] = 6;
  C.matrix[1][1] = 8;

  ck_assert_int_eq(s21_sum_matrix(&A, &B, &res), 0);

  ck_assert_int_eq(s21_eq_matrix(&res, &C), 1);

  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
  s21_remove_matrix(&C);
  s21_remove_matrix(&res);
}
END_TEST

START_TEST(test_sum_matrix_error) {
  int code = s21_sum_matrix(NULL, NULL, NULL);
  ck_assert_int_eq(code, 1);
}
END_TEST

START_TEST(test_sum_matrix_error_2) {
  matrix_t A;
  s21_create_matrix(2, 2, &A);
  int code = s21_sum_matrix(&A, NULL, NULL);
  ck_assert_int_eq(code, 1);
  s21_remove_matrix(&A);
}
END_TEST

START_TEST(test_sum_matrix_error_3) {
  matrix_t A, B, res;
  s21_create_matrix(2, 3, &A);
  s21_create_matrix(2, 2, &B);
  int code = s21_sum_matrix(&A, &B, &res);
  ck_assert_int_eq(code, 2);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_sum_matrix_error_4) {
  matrix_t A, B, res;
  s21_create_matrix(3, 2, &A);
  s21_create_matrix(2, 2, &B);
  int code = s21_sum_matrix(&A, &B, &res);
  ck_assert_int_eq(code, 2);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_sum_matrix_error_5) {
  matrix_t A, B;
  s21_create_matrix(3, 2, &A);
  s21_create_matrix(2, 2, &B);

  int code = s21_sum_matrix(&A, &B, NULL);
  ck_assert_int_eq(code, 1);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST

START_TEST(test_sum_matrix_error_6) {
  matrix_t A, B, res;
  s21_create_matrix(2, 2, &A);
  s21_create_matrix(2, 1, &B);

  int code = s21_sum_matrix(&A, &B, &res);
  ck_assert_int_eq(code, 2);
  s21_remove_matrix(&A);
  s21_remove_matrix(&B);
}
END_TEST
Suite *s21_sum_matrix_suite(void) {
  Suite *s = suite_create("s21_sum_matrix");
  TCase *tc = tcase_create("Core");

  tcase_add_test(tc, sum_test1);
  tcase_add_test(tc, sum_test2);
  tcase_add_test(tc, sum_test3_mismatch_rows);
  tcase_add_test(tc, sum_test4_null_args);
  tcase_add_test(tc, sum_test5_precision);
  tcase_add_test(tc, sum_test6_various_sizes);
//   tcase_add_test(tc, sum_test7_inplace_result_is_a);
//   tcase_add_test(tc, sum_test8_inplace_result_is_b);
  tcase_add_test(tc, sum_test9_result_untouched_on_error);
  tcase_add_test(tc, sum_test10_zero_and_negatives); 
  tcase_add_test(tc, test_sum_matrix);
  tcase_add_test(tc, test_sum_matrix_error);
  tcase_add_test(tc, test_sum_matrix_error_2);
  tcase_add_test(tc, test_sum_matrix_error_3);
  tcase_add_test(tc, test_sum_matrix_error_4);
  tcase_add_test(tc, test_sum_matrix_error_5);
  tcase_add_test(tc, test_sum_matrix_error_6);

  suite_add_tcase(s, tc);
  return s;
}
