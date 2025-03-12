#ifndef MLFQ_H
#define MLFQ_H
#include <kernel/list.h>
#include "threads/thread.h"

#define NUM_QUEUES PRI_MAX - PRI_MIN + 1

struct mlfq {
  struct queue queues[NUM_QUEUES];
  struct bin_heap ready_queues;
};

struct queue {
  int priority;
  bool ready; // Maybe?
  struct list fifo;
};


void mlfq_init();
void queue_init(struct queue* q, int priority);

#endif
