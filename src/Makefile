# Compiler and Flags
CC = gcc
# CFLAGS = -Wall -Wextra -Werror -std=c11 -g -O0 # need to remove after
CFLAGS = -g -O0 # need to remove after
GCOVFLAGS = -fprofile-arcs -ftest-coverage
LDFLAGS = -lcheck -lm -lpthread -lsubunit

# Sources and Objects
SRC_LIB = s21_calc_complements.c s21_create_matrix.c s21_determinant.c s21_eq_matrix.c s21_mult_matrix.c s21_mult_number.c s21_remove_matrix.c s21_sub_matrix.c s21_sum_matrix.c s21_transpose.c s21_inverse_matrix.c utils/matrix_utils.c
OBJ_LIB = $(SRC_LIB:.c=.o)
LIB_NAME = s21_matrix.a

# Test Sources and Objects
TEST_SRC = $(filter-out tests/main.c, $(wildcard tests/*.c))
TEST_OBJS = $(TEST_SRC:.c=.o)
TEST_EXEC = test

# Coverage
COV_INFO = coverage.info
COV_REPORT_DIR = coverage_report
COV_EXCLUDES = '*/tests/*' '/usr/*'

# Default Target
.PHONY: all run_tests clean gcov coverage rebuild

# Build static library
all: $(LIB_NAME)

$(LIB_NAME): $(OBJ_LIB)
	ar rcs $@ $^

# Compile object files
%.o: %.c s21_matrix.h
	$(CC) $(CFLAGS) -c $< -o $@

# Build test binary
$(TEST_EXEC): tests/main.o $(TEST_OBJS) $(LIB_NAME)
	$(CC) $(CFLAGS) $(GCOVFLAGS) $^ $(LDFLAGS) -o $@

testdbg: tests/main.o $(TEST_OBJS) $(LIB_NAME)
	$(CC) $(CFLAGS) -g -O0 -o a.out $^ $(LDFLAGS)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --verbose --num-callers=50 ./a.out

# Run tests
run_tests: $(TEST_EXEC)
	-./$(TEST_EXEC)

rerun_tests: clean $(TEST_EXEC) run_tests
	
google_style_apply:
	find . \( -name "*.c" -o -name "*.h" \) -type f -exec clang-format -i --style=Google {} +

google_style_check:
	find . \( -name "*.c" -o -name "*.h" \) -type f -exec clang-format -n --style=Google {} +

# Generate .gcov files
gcov: clean
	$(MAKE) CFLAGS="$(CFLAGS) $(GCOVFLAGS)" run_tests
	gcov $(SRC_LIB)

# Generate HTML coverage report
gcov_report: clean
	$(MAKE) CFLAGS="$(CFLAGS) $(GCOVFLAGS)" run_tests
	lcov --capture --directory . --output-file $(COV_INFO)
	lcov --remove $(COV_INFO) $(COV_EXCLUDES) --output-file $(COV_INFO) --ignore-errors unused
	genhtml $(COV_INFO) --output-directory $(COV_REPORT_DIR)
	@echo "✅ Coverage report generated at: $(COV_REPORT_DIR)/index.html"
	@xdg-open $(COV_REPORT_DIR)/index.html || open $(COV_REPORT_DIR)/index.html || true

# Clean all build and coverage files
clean:
	rm -f $(OBJ_LIB) $(LIB_NAME) $(TEST_OBJS) $(TEST_EXEC) tests/*.o a.out test *.gch
	rm -f *.gcno *.gcda *.gcov *.info
	rm -rf $(COV_REPORT_DIR)
	rm -f tests/*.gcno tests/*.gcda tests/*.gcov tests/*.info


# Full rebuild
rebuild: clean all


clang:
	clang-format --style=Google -i *.c *.h tests/*.c tests/*.h