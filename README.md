# Arena Allocator

A simple, fast arena (bump) allocator implementation in C.

## Features

- **Fast allocations**: O(1) bump pointer allocation
- **Bulk deallocation**: Free all allocations at once
- **Alignment support**: Proper alignment for any data type
- **Zero fragmentation**: Sequential memory layout
- **Simple API**: Easy to use and understand
- **Lightweight**: Macros for zero-overhead reset and capacity checks

## Building

### Using Make
```bash
make          # Build everything
make test     # Run tests
make example  # Run example
make clean    # Clean build artifacts
```

### Using CMake
```bash
mkdir build && cd build
cmake ..
make
ctest --output-on-failure  # Run tests
./example_usage            # Run example
```

## Usage

### Basic Example
```c
#include "arena.h"

// Create an arena with 4KB capacity
Arena arena = arena_create(4096);

// Allocate memory with default alignment
int *numbers = (int *)arena_alloc_default(&arena, sizeof(int) * 100);

// Use the memory...
for (int i = 0; i < 100; i++) {
    numbers[i] = i * i;
}

// Check remaining capacity
printf("Remaining: %zu bytes\n", arena_remaining(&arena));

// Reset arena (reuse memory without freeing)
arena_reset(&arena);

// Free everything at once
arena_destroy(&arena);
```

### With Custom Alignment
```c
// Allocate with specific alignment (e.g., 16-byte alignment for SIMD)
float *simd_data = (float *)arena_alloc(&arena, sizeof(float) * 64, 16);
```

## API

### Functions
```c
Arena arena_create(size_t size);
// Create an arena with the specified capacity in bytes
// Returns: Initialized Arena struct

void *arena_alloc(Arena *arena, size_t size, size_t alignment);
// Allocate memory with custom alignment
// Returns: Pointer to allocated memory, or NULL if out of space

void arena_destroy(Arena *arena);
// Free the arena's memory and reset all fields
```

### Macros
```c
arena_reset(arena)
// Reset the arena offset to 0 (reuse memory without freeing)
// Expands to: ((arena)->offset = 0)

arena_remaining(arena)
// Get remaining capacity in bytes
// Expands to: ((arena)->size - (arena)->offset)

arena_alloc_default(arena, size)
// Allocate memory with pointer-sized alignment (convenience macro)
// Expands to: (arena_alloc((arena), (size), sizeof(void *)))
```

### Arena Structure
```c
typedef struct {
    uint8_t *buffer;   // Pointer to allocated memory
    size_t size;       // Total capacity in bytes
    size_t offset;     // Current allocation offset
} Arena;
```

## Advanced Examples

### Allocating Structures
```c
typedef struct {
    int id;
    char name[32];
    double value;
} Data;

Arena arena = arena_create(8192);

// Single allocation
Data *item = (Data *)arena_alloc_default(&arena, sizeof(Data));
item->id = 1;
strcpy(item->name, "Example");
item->value = 3.14;

// Array allocation
Data *items = (Data *)arena_alloc_default(&arena, sizeof(Data) * 100);
for (int i = 0; i < 100; i++) {
    items[i].id = i;
}

arena_destroy(&arena);
```

### Per-Frame Allocation Pattern
```c
Arena frame_arena = arena_create(1024 * 1024); // 1MB

while (game_running) {
    // Allocate temporary data for this frame
    Entity *entities = (Entity *)arena_alloc_default(&frame_arena, 
                                                      sizeof(Entity) * entity_count);
    
    // Use the data...
    update_entities(entities, entity_count);
    render_entities(entities, entity_count);
    
    // Reset for next frame (instant "free")
    arena_reset(&frame_arena);
}

arena_destroy(&frame_arena);
```

### Nested Arenas
```c
// Parent arena for long-lived data
Arena main_arena = arena_create(1024 * 1024);

// Child arena for temporary operations
Arena temp_arena = arena_create(64 * 1024);

// Do work with temp_arena...
parse_file(&temp_arena, "data.txt");

// Throw away all temp data
arena_destroy(&temp_arena);

// main_arena data still intact
arena_destroy(&main_arena);
```

## When to Use

Arena allocators are ideal for:
- **Temporary data with the same lifetime** - All allocations freed together
- **Per-frame allocations in games** - Reset every frame for near-zero cost
- **Parser/compiler passes** - Allocate AST nodes, free all at once
- **Request handling in servers** - Per-request arena, reset after response
- **String building** - Allocate fragments, concatenate, discard
- **Any scenario with bulk allocation/deallocation** - No individual frees needed

## Performance Characteristics

| Operation | Time Complexity | Notes |
|-----------|----------------|-------|
| Create | O(1) | One malloc call |
| Allocate | O(1) | Bump pointer, alignment calculation |
| Reset | O(1) | Single assignment |
| Destroy | O(1) | One free call |
| Remaining | O(1) | Simple subtraction |

## Limitations

- **No individual frees** - Must reset or destroy entire arena
- **Fixed capacity** - Cannot grow (by design for simplicity)
- **Manual alignment** - Caller responsible for alignment requirements
- **No thread safety** - Use separate arenas per thread or add synchronization

## Project Structure
```
arena-allocator/
├── include/
│   └── arena.h          # Public API
├── src/
│   └── arena.c          # Implementation
├── tests/
│   ├── test_runner.h    # Test framework
│   ├── test_runner.c
│   └── test_arena.c     # Unit tests
├── examples/
│   └── example_usage.c  # Usage examples
├── Makefile             # Build with Make
├── CMakeLists.txt       # Build with CMake
└── README.md
```

## Running Tests

The test suite includes:
- Basic allocation and deallocation
- Multiple allocations
- Alignment verification
- Out-of-memory handling
- Arena reset functionality
- Array allocations
- Stress testing
```bash
# With Make
make test

# With CMake
cd build
ctest --output-on-failure
```
