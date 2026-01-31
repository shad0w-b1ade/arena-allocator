#include "test_runner.h"

TestStats g_test_stats = {0, 0, 0};

void run_test(const char *name, TestFunc func) {
    TEST_BEGIN(name);
    if (func()) {
        TEST_END();
    }
}

void print_test_summary(void) {
    printf("\n");
    printf("═══════════════════════════════════════\n");
    printf("Test Results:\n");
    printf("  Total:  %d\n", g_test_stats.total);
    printf("  " COLOR_GREEN "Passed: %d" COLOR_RESET "\n", g_test_stats.passed);
    
    if (g_test_stats.failed > 0) {
        printf("  " COLOR_RED "Failed: %d" COLOR_RESET "\n", g_test_stats.failed);
    }
    
    printf("═══════════════════════════════════════\n");
    
    if (g_test_stats.failed == 0) {
        printf(COLOR_GREEN "All tests passed! ✓" COLOR_RESET "\n");
    } else {
        printf(COLOR_RED "Some tests failed! ✗" COLOR_RESET "\n");
    }
}
