#include "../include/arena.h"
#include "test_runner.h"
#include <string.h>

// Test basic creation and destruction
bool test_create_destroy(void) {
  Arena arena = arena_create(1024);
  ASSERT_NOT_NULL(arena.buffer, "Arena buffer should not be NULL");
  ASSERT_EQ(arena.size, 1024, "Arena size should be 1024");
  ASSERT_EQ(arena.offset, 0, "Initial offset should be 0");

  arena_destroy(&arena);
  ASSERT_NULL(arena.buffer, "Buffer should be NULL after destroy");
  return true;
}

// Test basic allocation
bool test_basic_alloc(void) {
  Arena arena = arena_create(1024);

  int *num = (int *)arena_alloc(&arena, sizeof(int), sizeof(int));
  ASSERT_NOT_NULL(num, "Allocation should succeed");

  *num = 42;
  ASSERT_EQ(*num, 42, "Value should be preserved");

  arena_destroy(&arena);
  return true;
}

// Test multiple allocations
bool test_multiple_alloc(void) {
  Arena arena = arena_create(2048);

  int *a = (int *)arena_alloc(&arena, sizeof(int), sizeof(int));
  double *b = (double *)arena_alloc(&arena, sizeof(double), sizeof(double));
  char *c = (char *)arena_alloc(&arena, 50 * sizeof(char), sizeof(char));

  ASSERT_NOT_NULL(a, "First allocation should succeed");
  ASSERT_NOT_NULL(b, "Second allocation should succeed");
  ASSERT_NOT_NULL(c, "Third allocation should succeed");

  *a = 123;
  *b = 3.14;
  strcpy(c, "Hello");

  ASSERT_EQ(*a, 123, "Integer value should be preserved");
  ASSERT(*b > 3.13 && *b < 3.15, "Double value should be preserved");
  ASSERT_EQ(strcmp(c, "Hello"), 0, "String should be preserved");

  arena_destroy(&arena);
  return true;
}

// Test alignment
bool test_alignment(void) {
  Arena arena = arena_create(4096);

  void *p1 = arena_alloc(&arena, 1, 8);
  void *p2 = arena_alloc(&arena, 1, 16);
  void *p3 = arena_alloc(&arena, 1, 32);

  ASSERT_NOT_NULL(p1, "8-byte aligned allocation should succeed");
  ASSERT_NOT_NULL(p2, "16-byte aligned allocation should succeed");
  ASSERT_NOT_NULL(p3, "32-byte aligned allocation should succeed");

  ASSERT_EQ((uintptr_t)p1 % 8, 0, "Should be 8-byte aligned");
  ASSERT_EQ((uintptr_t)p2 % 16, 0, "Should be 16-byte aligned");
  ASSERT_EQ((uintptr_t)p3 % 32, 0, "Should be 32-byte aligned");

  arena_destroy(&arena);
  return true;
}

// Test out of memory
bool test_out_of_memory(void) {
  Arena arena = arena_create(64);

  void *p1 = arena_alloc_default(&arena, 32);
  ASSERT_NOT_NULL(p1, "First allocation should succeed");

  void *p2 = arena_alloc_default(&arena, 100);
  ASSERT_NULL(p2, "Allocation exceeding capacity should fail");

  arena_destroy(&arena);
  return true;
}

// Test reset
bool test_reset(void) {
  Arena arena = arena_create(64);

  void *p1 = arena_alloc_default(&arena, 32);
  (void)p1;

  arena_reset(&arena);
  ASSERT_EQ(arena.offset, 0, "Arena offset should be zero");

  arena_destroy(&arena);
  return true;
}

// Test remaining capacity
bool test_remaining(void) {
  Arena arena = arena_create(64);

  void *p1 = arena_alloc_default(&arena, 32);
  (void)p1;

  size_t remaining_bytes = arena_remaining(&arena);
  ASSERT_EQ(remaining_bytes, 32, "Arena remaining bytes should equal 32");

  arena_destroy(&arena);
  return true;
}

// Test array allocation
bool test_array_alloc(void) {
  Arena arena = arena_create(100000);

  int *array = (int *)arena_alloc(&arena, 1000 * sizeof(int), sizeof(int));
  ASSERT_NOT_NULL(array, "Large array allocation should succeed");

  // Initialize and verify
  for (int i = 0; i < 1000; i++) {
    array[i] = i * 2;
  }

  for (int i = 0; i < 1000; i++) {
    ASSERT_EQ(array[i], i * 2, "Array values should be preserved");
  }

  arena_destroy(&arena);
  return true;
}

// Stress test
bool test_stress(void) {
  Arena arena = arena_create(1024 * 1024); // 1MB

  int count = 0;
  while (1) {
    void *p = arena_alloc(&arena, 16, sizeof(void *));
    if (p == NULL)
      break;
    count++;
  }

  ASSERT(count > 1000, "Should handle many small allocations");
  printf("    Made %d allocations\n", count);

  arena_destroy(&arena);
  return true;
}

// Main test runner
int main(void) {
  printf("\n");
  run_test("Create and Destroy", test_create_destroy);
  run_test("Basic Allocation", test_basic_alloc);
  run_test("Multiple Allocations", test_multiple_alloc);
  run_test("Alignment", test_alignment);
  run_test("Out of Memory", test_out_of_memory);
  run_test("Reset", test_reset);
  run_test("Remaining Capacity", test_remaining);
  run_test("Array Allocation", test_array_alloc);
  run_test("Stress Test", test_stress);

  print_test_summary();

  return g_test_stats.failed > 0 ? 1 : 0;
}
