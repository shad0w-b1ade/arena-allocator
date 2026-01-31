#pragma once
#include <stddef.h>
#include <stdint.h>

typedef struct {
  uint8_t *buffer;
  size_t size, offset;
} Arena;

Arena arena_create(size_t size);
void *arena_alloc(Arena *arena, size_t size, size_t alignment);
void arena_destroy(Arena *arena);

#define arena_reset(arena) ((arena)->offset = 0)
#define arena_remaining(arena) ((arena)->size - (arena)->offset)
#define arena_alloc_default(arena, size)                                       \
  (arena_alloc((arena), (size), sizeof(void *)))
