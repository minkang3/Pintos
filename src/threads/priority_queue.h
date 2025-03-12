#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include "thread.h"
#include "binary_heap.h"
#include <stdbool.h>

#define PQ_SIZE 256

typedef struct priority_queue {
  void* arr[PQ_SIZE];
  int cap;
  int size;
  less_func_t less_func;
  unsigned int counter;
} priority_queue;

void pq_init(priority_queue* PQ);
void pq_add(priority_queue* PQ, struct thread* t);
struct thread* pq_pop_front(priority_queue* PQ);
bool pq_empty(priority_queue* PQ);
int pq_get_highest_priority(priority_queue* PQ);
void pq_resort(priority_queue* PQ);
void pq_update_elem(priority_queue* PQ, struct thread* t);

bool thread_less(void* a, void* b);

#endif
