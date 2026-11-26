#include <stddef.h>

#define HEAP_SIZE 65536 // Whole heap size

static unsigned char heap[HEAP_SIZE];
static size_t used_heap = 0;

void *kmalloc(size_t size) {

    if (size == 0 || size > HEAP_SIZE - used_heap)
        return NULL;

    void *ptr = &heap[used_heap];

    used_heap += size; // Updating with size of requested heap

    return ptr;
}