#include "include/memory.h"

size_t ALLOCATOR_ITEMS_SIZE = 1024;

Allocator allocator_init(size_t size) {
  Allocator result = {.size = 0,
                      .capacity = size,
                      .buffer = malloc(size),
                      .items_size = 0,
                      .items = (AllocatorPtr *)malloc(sizeof(AllocatorPtr) *
                                                      ALLOCATOR_ITEMS_SIZE)};
  return result;
}

AllocatorPtr *allocator_alloc(Allocator *allocator, size_t size) {
  AllocatorPtr result = {.ptr = NULL, .size = 0};
  if ((allocator->size + size) >= allocator->capacity ||
      allocator->items_size == ALLOCATOR_ITEMS_SIZE) {
    printf("Could not allocate memory:\nCapacity: %lu\nSize: %lu\nRequested: "
           "%lu\n",
           allocator->capacity, allocator->size, size);
    return NULL;
  }

  result.ptr = &allocator->buffer[allocator->size];
  result.size = size;
  allocator->size += size;
  allocator->items[allocator->items_size++] = result;

  return &allocator->items[allocator->items_size - 1];
}

void allocator_free(Allocator *allocator, AllocatorPtr *ptr) {
  size_t item_index = 0;
  bool isFound = false;
  for (int i = allocator->items_size - 1; i >= 0; i--) {
    if (allocator->items[i].ptr == ptr->ptr) {
      item_index = i;
      isFound = true;
    }
  }
  if (isFound == true && item_index < allocator->items_size - 1) {
    for (size_t i = item_index; i < allocator->items_size - 1; i++) {
      AllocatorPtr *current = &allocator->items[i];
      AllocatorPtr *next = &allocator->items[i + 1];
      memmove(current->ptr, next->ptr, next->size);
      next->ptr = current->ptr;
      allocator->items[i] = allocator->items[i + 1];
    }
  }

  allocator->items_size--;
  allocator->size -= ptr->size;
}

void allocator_destroy(Allocator *allocator) {
  free(allocator->buffer);
  free(allocator->items);
}
