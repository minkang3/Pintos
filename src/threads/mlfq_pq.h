#ifndef MLFQ_PQ_H
#define MLFQ_PQ_H

#include "threads/binary_heap.h"
#include "threads/thread.h"
#include "mlfq.h"
#include <stdbool.h>

#define NUM_PRIORITIES PRI_MAX - PRI_MIN + 1

typedef struct {
  void* arr[NUM_PRIORITIES];
  int cap;
  int size;
  less_func_t less_func;
  unsigned int counter;
} mlfq_pq;

void mpq_init(mlfq_pq* PQ);
void mpq_add(mlfq_pq* PQ, struct thread* t);
struct thread* mpq_pop_front(mlfq_pq* PQ);
bool mpq_empty(mlfq_pq* PQ);
int mpq_get_highest_priority(mlfq_pq* PQ);
void mpq_resort(mlfq_pq* PQ);
void mpq_update_elem(mlfq_pq* PQ, struct thread* t);

bool queue_less(void* a, void* b);

#endif
