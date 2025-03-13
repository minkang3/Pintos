#ifndef MLFQ_PQ_H
#define MLFQ_PQ_H

#include "threads/binary_heap.h"
#include "threads/thread.h"
//#include "mlfq.h"
#include <stdbool.h>

#define NUM_PRIORITIES PRI_MAX - PRI_MIN + 1

typedef struct mlfq_pq {
  void* arr[NUM_PRIORITIES];
  int cap;
  int size;
  less_func_t less_func;
  unsigned int counter;
} mlfq_pq;

struct queue {
  int priority;
  //bool ready; // Maybe?
  struct list lst;
  bool active;
};

bool queue_less(void* a, void* b);

void mpq_init(mlfq_pq* mpq);
void mpq_add(mlfq_pq* mpq, struct queue* q);
struct queue* mpq_pop_front(mlfq_pq* mpq);
struct queue* mpq_peek_front(mlfq_pq* mpq);
bool mpq_empty(mlfq_pq* mpq);
int mpq_get_highest_priority(mlfq_pq* mpq);
void mpq_resort(mlfq_pq* mpq);
void mpq_update_elem(mlfq_pq* mpq, struct queue* q);

/*
void queue_add(struct queue* q, struct thread* t);
void queue_empty(struct queue* q);
*/


#endif
