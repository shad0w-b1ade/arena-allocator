#include "../include/arena.h"
#include <stdlib.h>

Arena arena_create(size_t size) {
  Arena arena;
  arena.buffer = (unsigned char *)malloc(size);
  arena.size = size;
  arena.offset = 0;
  return arena;
}

void *arena_alloc(Arena *arena, size_t size, size_t alignment) {
  uintptr_t current_ptr = (uintptr_t)(arena->buffer + arena->offset);

  uintptr_t aligned_ptr = (current_ptr + alignment - 1) & ~(alignment - 1);
  size_t padding = aligned_ptr - current_ptr;

  if (arena->offset + padding + size > arena->size) {
    return NULL;
  }

  arena->offset += padding + size;
  return (void *)aligned_ptr;
}

void arena_destroy(Arena *arena) {
  free(arena->buffer);
  arena->buffer = NULL;
  arena->size = 0;
  arena->offset = 0;
}
