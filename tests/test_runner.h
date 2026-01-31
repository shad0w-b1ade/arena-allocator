#ifndef TEST_RUNNER_H
#define TEST_RUNNER_H

#include <stdbool.h>
#include <stdio.h>

// Colors
#define COLOR_GREEN "\x1b[32m"
#define COLOR_RED "\x1b[31m"
#define COLOR_YELLOW "\x1b[33m"
#define COLOR_BLUE "\x1b[34m"
#define COLOR_RESET "\x1b[0m"

// Test statistics
typedef struct {
  int total;
  int passed;
  int failed;
} TestStats;

extern TestStats g_test_stats;

// Test macros
#define TEST_BEGIN(name)                                                       \
  do {                                                                         \
    printf(COLOR_BLUE "TEST: %s" COLOR_RESET "\n", name);                      \
    g_test_stats.total++;                                                      \
  } while (0)

#define TEST_END()                                                             \
  do {                                                                         \
    printf(COLOR_GREEN "  PASS" COLOR_RESET "\n\n");                         \
    g_test_stats.passed++;                                                     \
  } while (0)

#define ASSERT(condition, message)                                             \
  do {                                                                         \
    if (!(condition)) {                                                        \
      printf(COLOR_RED "  FAIL at %s:%d: %s" COLOR_RESET "\n\n", __FILE__,   \
             __LINE__, message);                                               \
      g_test_stats.failed++;                                                   \
      return false;                                                            \
    }                                                                          \
  } while (0)

#define ASSERT_EQ(a, b, message) ASSERT((a) == (b), message)

#define ASSERT_NE(a, b, message) ASSERT((a) != (b), message)

#define ASSERT_NULL(ptr, message) ASSERT((ptr) == NULL, message)

#define ASSERT_NOT_NULL(ptr, message) ASSERT((ptr) != NULL, message)

// Test function type
typedef bool (*TestFunc)(void);

// Test registration
void run_test(const char *name, TestFunc func);
void print_test_summary(void);

#endif // TEST_RUNNER_H
