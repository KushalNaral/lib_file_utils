#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "file_utils.h"

void test_file_load(void) {
  char *content = NULL;
  size_t length = 0;

  int result = file_load("tests/fixtures/hello.txt", &content, &length);

  assert(result == 0);
  assert(content != NULL);

  const char expected[] = "Hello, C!\n";

  assert(length == sizeof(expected) - 1);
  assert(memcmp(content, expected, length) == 0);

  free(content);

  printf("test_file_load: PASSED\n");
}

void test_file_load_nonexistent(void) {
  char *content = NULL;
  size_t length = 0;

  int result =
      file_load("tests/fixtures/does-not-exist.txt", &content, &length);

  assert(result == -1);
  assert(content == NULL);
  assert(length == 0);

  printf("test_file_load_nonexistent: PASSED\n");
}

void test_file_load_null_arguments(void) {
  char *content = NULL;
  size_t length = 0;

  assert(file_load(NULL, &content, &length) == -1);
  assert(file_load("tests/fixtures/hello.txt", NULL, &length) == -1);
  assert(file_load("tests/fixtures/hello.txt", &content, NULL) == -1);

  printf("test_file_load_null_arguments: PASSED\n");
}

void test_file_load_numbers(void) {
  int *numbers = NULL;
  size_t count = 0;

  int result =
      file_load_numbers("tests/fixtures/numbers.txt", &numbers, &count);

  assert(result == 0);
  assert(numbers != NULL);
  assert(count == 4);

  int expected[] = {123, 456, 789, 42};

  for (size_t i = 0; i < count; i++) {
    assert(numbers[i] == expected[i]);
  }

  free(numbers);

  printf("test_file_load_numbers: PASSED\n");
}

void test_file_load_numbers_empty(void) {
  int *numbers = NULL;
  size_t count = 0;

  int result = file_load_numbers("tests/fixtures/empty.txt", &numbers, &count);

  assert(result == 0);
  assert(count == 0);

  free(numbers);

  printf("test_file_load_numbers_empty: PASSED\n");
}

void test_file_load_numbers_nonexistent(void) {
  int *numbers = NULL;
  size_t count = 0;

  int result =
      file_load_numbers("tests/fixtures/does-not-exist.txt", &numbers, &count);

  assert(result == -1);
  assert(numbers == NULL);
  assert(count == 0);

  printf("test_file_load_numbers_nonexistent: PASSED\n");
}

void test_file_load_numbers_invalid_input(void) {
  int *numbers = NULL;
  size_t count = 0;

  int result =
      file_load_numbers("tests/fixtures/invalid_numbers.txt", &numbers, &count);

  assert(result == -1);
  assert(numbers == NULL);
  assert(count == 0);

  printf("test_file_load_numbers_invalid_input: PASSED\n");
}

void test_file_load_numbers_null_arguments(void) {
  int *numbers = NULL;
  size_t count = 0;

  assert(file_load_numbers(NULL, &numbers, &count) == -1);

  assert(file_load_numbers("tests/fixtures/numbers.txt", NULL, &count) == -1);

  assert(file_load_numbers("tests/fixtures/numbers.txt", &numbers, NULL) == -1);

  printf("test_file_load_numbers_null_arguments: PASSED\n");
}

void test_file_load_numbers_growth(void) {
  int *numbers = NULL;
  size_t count = 0;

  int result =
      file_load_numbers("tests/fixtures/many_numbers.txt", &numbers, &count);

  assert(result == 0);
  assert(numbers != NULL);
  assert(count == 20);

  for (size_t i = 0; i < count; i++) {
    assert(numbers[i] == (int)i + 1);
  }

  free(numbers);

  printf("test_file_load_numbers_growth: PASSED\n");
}

int main(void) {
  printf("Running file_utils tests...\n\n");

  test_file_load();
  test_file_load_nonexistent();
  test_file_load_null_arguments();

  test_file_load_numbers();
  test_file_load_numbers_empty();
  test_file_load_numbers_nonexistent();
  test_file_load_numbers_invalid_input();
  test_file_load_numbers_null_arguments();
  test_file_load_numbers_growth();

  printf("\nAll tests passed!\n");

  return 0;
}
