#include "priority_queue.h"
#include "binary_heap.h"
#include <stdio.h>

#define HEAP_SIZE 256

static struct bin_heap PQ;

bool thread_less(void* a, void* b) {
  struct thread* t1 = a;
  struct thread* t2 = b;
  return t1->priority < t2->priority;
}

void priority_queue_init() {
  heap_init(&PQ, thread_less);
}

void priority_queue_add(struct thread* t) {
  heap_add((void*)t, &PQ);
}

struct thread* priority_queue_pop_front() {
  return (struct thread*)heap_pop(&PQ);
}

int get_highest_priority() {
  return (PQ.size > 0) ? ((struct thread*)PQ.arr[0])->priority : PRI_MIN - 1;
}

bool priority_queue_empty() {
  return heap_empty(&PQ);
}
