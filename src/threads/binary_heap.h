#ifndef BINARY_HEAP_H
#define BINARY_HEAP_H

#include "thread.h"
#include "binary_heap.h"
#include <stdio.h>
#include <stdbool.h>

#define HEAP_SIZE 256

typedef bool (*less_func_t)(void* a, void* b);

struct bin_heap {
  void* arr[HEAP_SIZE];
  int cap;
  int size;
  less_func_t less_func;
  unsigned int counter;
};

void heap_init(struct bin_heap* heap, less_func_t less_func, int cap);
int heap_parent(int child);
void heap_swap(int a, int b, struct bin_heap* heap);
void heap_thread_add(void* t, struct bin_heap* heap);
void heap_add(void* t, struct bin_heap* heap);
void reheapify(int index, struct bin_heap* heap);
void* heap_pop(struct bin_heap* heap);
void* heap_peek(struct bin_heap* heap);
bool heap_empty(struct bin_heap* heap);
void print_heap(struct bin_heap* heap);
void heap_resort(struct bin_heap* heap);
void heap_update_elem(struct bin_heap* heap, void* elem);

#endif
