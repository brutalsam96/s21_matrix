# C Matrix Operations Library

This project is a C library for performing common matrix operations. It is designed to be a simple, efficient, and easy-to-use library for developers working on numerical applications.
It was developed as part of the S21 curriculum, focusing on structured programming principles and the use of custom types to create fast vector based calculations.

## Features

*   **Matrix Creation and Destruction:** Create matrices of any size and safely deallocate them.
*   **Basic Arithmetic:** Perform matrix addition, subtraction, and multiplication with both scalars and other matrices.
*   **Matrix Comparison:** Check for matrix equality.
*   **Advanced Operations:**
    *   Transpose
    *   Determinant calculation
    *   Matrix of cofactors (algebraic complements)
    *   Inverse matrix calculation

## How to Build and Run

The project uses a Makefile for building the library and running tests.

### Building the Library

To build the static library `s21_matrix.a`, navigate to the `src` directory and run:

```bash
make
```

### Running Tests

To run the test suite, use the following command:

```bash
make test
```

## Usage

To use the library in your own project, include the `s21_matrix.h` header file and link against the `s21_matrix.a` static library.

```c
#include "s21_matrix.h"

int main() {
    matrix_t A, B, result;

    s21_create_matrix(2, 2, &A);
    s21_create_matrix(2, 2, &B);

    // ... populate matrices A and B ...

    int status = s21_sum_matrix(&A, &B, &result);

    if (status == OK) {
        // Use the result matrix
        print_matrix(&result);
        s21_remove_matrix(&result);
    }

    s21_remove_matrix(&A);
    s21_remove_matrix(&B);

    return 0;
}
```

## API Reference

### Core Functions

*   `int s21_create_matrix(int rows, int columns, matrix_t *result)`: Creates a new matrix.
*   `void s21_remove_matrix(matrix_t *A)`: Deallocates a matrix.
*   `int s21_eq_matrix(matrix_t *A, matrix_t *B)`: Checks if two matrices are equal.

### Arithmetic Operations

*   `int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result)`: Adds two matrices.
*   `int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result)`: Subtracts two matrices.
*   `int s21_mult_number(matrix_t *A, double number, matrix_t *result)`: Multiplies a matrix by a scalar.
*   `int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result)`: Multiplies two matrices.

### Advanced Operations

*   `int s21_transpose(matrix_t *A, matrix_t *result)`: Transposes a matrix.
*   `int s21_calc_complements(matrix_t *A, matrix_t *result)`: Calculates the matrix of cofactors.
*   `int s21_determinant(matrix_t *A, double *result)`: Calculates the determinant of a matrix.
*   `int s21_inverse_matrix(matrix_t *A, matrix_t *result)`: Calculates the inverse of a matrix.

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.
