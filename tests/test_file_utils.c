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

  const char expected[] = "Hello, C!\n";

  assert(length == sizeof(expected) - 1);
  assert(memcmp(content, expected, length) == 0);

  free(content);

  printf("test_file_load: PASSED\n");
}

void test_file_load_nonexistent(void) {
  char *content = NULL;
  size_t length = 0;

  int result = file_load("does-not-exist.txt", &content, &length);

  assert(result == -1);

  printf("test_file_load_nonexistent: PASSED\n");
}

void test_file_load_null_arguments(void) {
  char *content = NULL;
  size_t length = 0;

  assert(file_load(NULL, &content, &length) == -1);
  assert(file_load("hello.txt", NULL, &length) == -1);
  assert(file_load("hello.txt", &content, NULL) == -1);

  printf("test_file_load_null_arguments: PASSED\n");
}

int main(void) {
  test_file_load();
  test_file_load_nonexistent();
  test_file_load_null_arguments();

  printf("\nAll tests passed!\n");

  return 0;
}
