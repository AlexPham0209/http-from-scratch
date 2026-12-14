#include "file.h"
#include "unity.h"
#include "unity_internals.h"
#include <complex.h>

void setUp() {}

void tearDown() {}

void test_file_extension(void) {
  TEST_ASSERT_EQUAL_STRING(get_filename_ext("index.html"), "html");
  TEST_ASSERT_EQUAL_STRING(get_filename_ext("index.go.wow.txt"), "txt");
  TEST_ASSERT_EQUAL_STRING(get_filename_ext("index"), "");
}

int main(void) {
  UNITY_BEGIN();
  RUN_TEST(test_file_extension);
  return UNITY_END();
}