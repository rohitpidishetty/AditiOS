#include <stddef.h>

#define HEAP_SIZE 65536 // kb

// #define NON_TERMINAL_MODE

static unsigned char memory_buffer[HEAP_SIZE];

typedef struct alloc_block {
    int is_free;
    size_t size;
    struct alloc_block *next;
} alloc_block;

static alloc_block *alloc_head = NULL;
static alloc_block *alloc_current = NULL;

void *kmalloc(size_t size) {
    /**
     * This function 'kmalloc()' could further be improvised using
     * map functionality to find an available memory location
     * in O(1) time complexity.
     */

    if (alloc_head == NULL) {
        // Pre-allocation ~START~
        alloc_head = (alloc_block *)memory_buffer;
        alloc_head->is_free = 0;
        alloc_head->size = 0;
        alloc_current = alloc_head;
        // Pre-allocation ~END~

        // New allocation
        alloc_block *first_block = (alloc_block *)(memory_buffer + sizeof(alloc_block));
        first_block->is_free = 0;
        first_block->size = size;
        first_block->next = NULL;

        // Extend memory chaining
        alloc_current->next = first_block;
        alloc_current = alloc_current->next;
        return (void *)(first_block + 1);
    }

    alloc_block *current = alloc_head->next;

    while (current != NULL) {
        if (current->is_free == 1 && current->size >= size) {
            current->is_free = 0;
            return (void *)(current + 1);
        }
        current = current->next;
    }

    // After first_block, these are chaining allocations
    alloc_block *last_block =
        (alloc_block *)((unsigned char *)(alloc_current + 1) + alloc_current->size);

    size_t offset =
        (size_t)((unsigned char *)(alloc_current + 1) + alloc_current->size - memory_buffer);

    if (offset > HEAP_SIZE || sizeof(alloc_block) > HEAP_SIZE - offset ||
        size > HEAP_SIZE - offset - sizeof(alloc_block))
        return NULL;

    last_block->is_free = 0;
    last_block->size = size;
    last_block->next = NULL;

    alloc_current->next = last_block;
    alloc_current = alloc_current->next;

    return (void *)(last_block + 1);
}

void kfree(void *buffer_address) {

    alloc_block *temp = alloc_head;

    while (temp != NULL) {
        if ((void *)buffer_address == (void *)(temp + 1) && temp->is_free == 0) {
            temp->is_free = 1;
            unsigned char *data = (unsigned char *)(temp + 1);
            for (size_t i = 0; i < temp->size; i++) {
                data[i] = '\0';
            }
        }
        temp = temp->next;
    }
}
