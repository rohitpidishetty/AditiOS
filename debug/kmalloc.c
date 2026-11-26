#include<stdio.h>

#include<stddef.h>

#define HEAP_SIZE 65536 // kb


static unsigned char memory_buffer[HEAP_SIZE];

typedef struct allocation_meta {
  int is_free;
  size_t size;
  struct allocation_meta *next;
} alloc_meta;

void *kmalloc(size_t size) {
  return NULL;
}


void main() {
  printf("Lets work on kmalloc\n");

  char *buffer = (char *)kmalloc(10);
}