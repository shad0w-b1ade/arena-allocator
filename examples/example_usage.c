#include "../include/arena.h"
#include <stdio.h>
#include <string.h>

typedef struct {
  int id;
  char name[32];
  double salary;
} Employee;

int main(void) {
  // Create an arena for temporary data
  Arena arena = arena_create(4096);

  // Allocate some employees
  Employee *emp1 =
      (Employee *)arena_alloc(&arena, sizeof(Employee), sizeof(Employee));
  emp1->id = 1;
  strcpy(emp1->name, "Alice");
  emp1->salary = 75000.0;

  Employee *emp2 =
      (Employee *)arena_alloc(&arena, sizeof(Employee), sizeof(Employee));
  emp2->id = 2;
  strcpy(emp2->name, "Bob");
  emp2->salary = 82000.0;

  // Allocate an array
  int *numbers = (int *)arena_alloc(&arena, sizeof(int) * 100, sizeof(int));
  for (int i = 0; i < 100; i++) {
    numbers[i] = i * i;
  }

  printf("Employee 1: %s ($%.2f)\n", emp1->name, emp1->salary);
  printf("Employee 2: %s ($%.2f)\n", emp2->name, emp2->salary);
  printf("Sum of first 10 squares: ");

  int sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += numbers[i];
  }
  printf("%d\n", sum);

  printf("Arena used: %zu bytes\n", arena.offset);

  // Clean up everything at once
  arena_destroy(&arena);

  return 0;
}
