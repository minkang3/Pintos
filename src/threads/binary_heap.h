#ifndef BINARY_HEAP_H
#define BINARY_HEAP_H

#include "thread.h"
#include <stdio.h>
#include <stdbool.h>

#define HEAP_SIZE 256

struct bin_heap {
  struct thread* arr[HEAP_SIZE];
  int cap;
  int size;
};

void heap_init(struct bin_heap* heap);
int heap_parent(int child);
void heap_swap(int a, int b, struct bin_heap* heap);
void heap_add(struct thread* t, struct bin_heap* heap);
void reheapify(int index, struct bin_heap* heap);
struct thread* heap_pop(struct bin_heap* heap);
bool heap_empty(struct bin_heap* heap);
void print_heap(struct bin_heap* heap);

#endif
