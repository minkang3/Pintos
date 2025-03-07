#include "priority_queue.h"
#include "binary_heap.h"
#include <stdio.h>

#define HEAP_SIZE 256

static struct bin_heap PQ;

void priority_queue_init() {
  PQ.cap = HEAP_SIZE;  
  PQ.size = 0;
}

void priority_queue_add(struct thread* t) {
  heap_add(t, &PQ);
}

struct thread* priority_queue_pop_front() {
  return heap_pop(&PQ);
}

int get_highest_priority() {
  return (PQ.size > 0) ? PQ.arr[0]->priority : PRI_MIN - 1;
}

bool priority_queue_empty() {
  return heap_empty(&PQ);
}
