#include "mlfq_pq.h"
#include "mlfq.h"
#include <stdio.h>

bool queue_less(void* a, void* b) {
  struct queue* q1 = a;
  struct queue* q2 = b;

  return q1->priority < q2->priority;
}

void mpq_init(mlfq_pq* mpq) {
  heap_init(mpq, queue_less, NUM_PRIORITIES);
}

void mpq_add(mlfq_pq* mpq, struct queue* q) {
  q->active = true;
  heap_add((void*)q, mpq);
}

struct queue* mpq_pop_front(mlfq_pq* mpq) {
  struct queue* q = heap_pop(mpq);
  q->active = false;
  return q;
}

struct queue* mpq_peek_front(mlfq_pq* mpq) {
  struct queue* q = heap_peek(mpq);
  return q;
}

bool mpq_empty(mlfq_pq* mpq) {
  return heap_empty(mpq);
}

int mpq_get_highest_priority(mlfq_pq* mpq) {
  return (mpq->size > 0) ? ((struct queue*)mpq->arr[0])->priority : PRI_MIN - 1;
}

void mpq_resort(mlfq_pq* mpq) {
  heap_resort(mpq);
}

void mpq_update_elem(mlfq_pq* mpq, struct queue* q) {
  heap_update_elem(mpq, (void*)q);
}
