#include "../include/memory.h"
#include <assert.h>
#include <stdio.h>

typedef struct {
    int *items;
    int size;
} IntArray;

void test_allocator_free(void) {
    // given
    Allocator allocator = allocator_init(sizeof(int) * 50);

    IntArray a, b, c;

    a.size = 3;
    AllocatorPtr a_ptr = allocator_alloc(&allocator, sizeof(int) * a.size);
    a.items = a_ptr.ptr;
    a.items[0] = 1;
    a.items[1] = 2;
    a.items[2] = 3;

    b.size = 5;
    AllocatorPtr b_ptr = allocator_alloc(&allocator, sizeof(int) * b.size);
    b.items = b_ptr.ptr;
    b.items[0] = 4;
    b.items[1] = 5;
    b.items[2] = 6;

    c.size = 10;
    AllocatorPtr c_ptr = allocator_alloc(&allocator, sizeof(int) * c.size);
    c.items = c_ptr.ptr;
    c.items[0] = 7;
    c.items[1] = 8;
    c.items[2] = 9;

    assert(a_ptr.size != 0);
    assert(b_ptr.size != 0);
    assert(c_ptr.size != 0);

    size_t size = allocator.size;

    // when
    allocator_free(&allocator);

    assert(allocator.items_size == 2);
    assert(size - c_ptr.size == allocator.size);
    size = size - c_ptr.size;

    IntArray d;
    d.size = 10;
    AllocatorPtr d_ptr = allocator_alloc(&allocator, sizeof(int) * d.size);

    assert(d_ptr.size != 0);

    d.items = d_ptr.ptr;

    // then
    assert(allocator.items_size == 3);
    assert(size + d_ptr.size == allocator.size);
    assert(c_ptr.ptr == d_ptr.ptr);

    allocator_destroy(&allocator);
    printf("test_allocator_free: PASSED\n");
}
