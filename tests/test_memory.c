#include "../include/memory.h"
#include <assert.h>

typedef struct {
  int *items;
  int size;
} IntArray;

void test_allocator_free(void) {
  // given
  Allocator allocator = allocator_init(sizeof(int) * 50);

  IntArray a, b, c;

  a.size = 3;
  AllocatorPtr *a_ptr = allocator_alloc(&allocator, sizeof(int) * a.size);
  a.items = a_ptr->ptr;
  a.items[0] = 1;
  a.items[1] = 2;
  a.items[2] = 3;

  b.size = 5;
  AllocatorPtr *b_ptr = allocator_alloc(&allocator, sizeof(int) * b.size);
  b.items = b_ptr->ptr;
  b.items[0] = 4;
  b.items[1] = 5;
  b.items[2] = 6;

  c.size = 10;
  AllocatorPtr *c_ptr = allocator_alloc(&allocator, sizeof(int) * c.size);
  c.items = c_ptr->ptr;
  c.items[0] = 7;
  c.items[1] = 8;
  c.items[2] = 9;

  assert(a_ptr != NULL);
  assert(b_ptr != NULL);
  assert(c_ptr != NULL);

  // When

  for (int i = 0; i < 3; i++)
    printf("b.items[%i]: %i\n", i, b.items[i]);
  for (int i = 0; i < 3; i++)
    printf("c.items[%i]: %i\n", i, c.items[i]);
  allocator_free(&allocator, a_ptr);

  // Then
  assert(b.size == 5);
  for (int i = 0; i < 3; i++)
    printf("b.items[%i]: %i\n", i, b.items[i]);
  for (int i = 0; i < 3; i++)
    printf("c.items[%i]: %i\n", i, c.items[i]);
  assert(b.items[0] == 4);
  assert(b.items[1] == 5);
  assert(b.items[2] == 6);
  assert(c.size == 10);
  assert(c.items[0] == 7);
  assert(c.items[1] == 8);
  assert(c.items[2] == 9);
  printf("test_allocator_free: PASSED\n");
}