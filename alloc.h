#include <stddef.h>
#include <stdint.h>

typedef struct {
    size_t capacity;
    size_t offset;
    uint8_t *buffer;
} arena_t;

int arena_init(arena_t **arena, size_t capacity);
void *arena_alloc(arena_t *arena, size_t size, size_t align);
void arena_destroy(arena_t **arena);
