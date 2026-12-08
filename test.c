#include "alloc.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

void test_arena_init(void) {
    arena_t *arena = NULL;
    size_t arena_capacity = 32 * 1024 * 1024;

    assert(arena_init(&arena, arena_capacity) == 0);
    assert(arena->offset == 0);
    assert(arena->buffer != NULL);

    arena_destroy(&arena);
    assert(arena == NULL);
}

void test_arena_alloc(void) {
    arena_t *arena = NULL;
    size_t arena_capacity = 32 * 1024, arena_align = 8;

    assert(arena_init(&arena, arena_capacity) == 0);
    assert(arena->buffer != NULL);

    typedef struct {
        char *name;
    } test_t;

    size_t alloc_size = sizeof(test_t *);

    test_t *test = (test_t *)arena_alloc(arena, alloc_size, arena_align);
    assert(test != NULL);

    test->name = (char *)"test";
    assert(strncmp(test->name, "test", strlen(test->name)) == 0);

    // The new offset should be a multiple of the arena alignment size(8 bytes)
    assert((arena->offset & (8 - 1)) == 0);

    arena_destroy(&arena);
    assert(arena == NULL);
}

void test_arena_alloc_full_capacity() {
    arena_t *arena = NULL;
    size_t arena_capacity = 16 * 1024 * 1024, arena_align = 8;

    assert(arena_init(&arena, arena_capacity) == 0);

    void *block = arena_alloc(arena, arena_capacity, 8);
    assert(block != NULL);

    memset(block, 'a', arena_capacity);

    // Arena OOM(trying to allocate past the arena's capacity)
    size_t alloc_capacity = 8;
    assert(arena_alloc(arena, alloc_capacity, arena_align) == NULL);

    arena_destroy(&arena);
    assert(arena == NULL);
}

int main(void) {
    test_arena_init();
    test_arena_alloc();
    test_arena_alloc_full_capacity();
}
