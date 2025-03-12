#ifndef MLFQ_H
#define MLFQ_H
#include <kernel/list.h>
#include "threads/thread.h"
#include "threads/mlfq_pq.h"

#define NUM_QUEUES PRI_MAX - PRI_MIN + 1

struct mlfq {
  struct queue queues[NUM_QUEUES];
  mlfq_pq mpq;
};

void mlfq_init(void);
void mlfq_queue_init(struct queue* q, int priority);
void mlfq_add(struct thread* t);

#endif
