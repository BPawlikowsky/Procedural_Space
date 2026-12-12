#pragma once
#include "config.h"
#include "datatypes.h"

typedef struct {
  void *ptr;
  size_t size;
} AllocatorPtr;

typedef struct {
  size_t size;
  size_t capacity;
  unsigned char *buffer;
  AllocatorPtr *items;
  size_t items_size;
} Allocator;

Allocator allocator_init(size_t size);
AllocatorPtr *allocator_alloc(Allocator *allocator, size_t size);
void allocator_free(Allocator *allocator, AllocatorPtr *ptr);
void allocator_destroy(Allocator *allocator);
