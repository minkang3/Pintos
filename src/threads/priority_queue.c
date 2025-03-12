#include "priority_queue.h"
#include "binary_heap.h"
#include <stdio.h>

bool thread_less(void* a, void* b) {
  struct thread* t1 = a;
  struct thread* t2 = b;
  if (t1->priority == t2->priority)
    return t1->timestamp > t2->timestamp;
  else
    return t1->priority < t2->priority;
}

void pq_init(priority_queue* PQ) {
  heap_init(PQ, thread_less, PQ_SIZE);
}

void pq_add(priority_queue* PQ, struct thread* t) {
  heap_thread_add((void*)t, PQ);
}

struct thread* pq_pop_front(priority_queue* PQ) {
  return (struct thread*)heap_pop(PQ);
}

bool pq_empty(priority_queue* PQ) {
  return heap_empty(PQ);
}

int pq_get_highest_priority(priority_queue* PQ) {
  return (PQ->size > 0) ? ((struct thread*)PQ->arr[0])->priority : PRI_MIN - 1;
}

void pq_resort(priority_queue* PQ) {
  heap_resort(PQ);
}

void pq_update_elem(priority_queue* PQ, struct thread* t) {
  heap_update_elem(PQ, (void*)t);
}
