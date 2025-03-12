#ifndef MLFQ_H
#define MLFQ_H
#include <kernel/list.h>
#include "threads/thread.h"
#include "threads/mlfq_pq.h"
#include "fixed_point.h"

#define NUM_QUEUES PRI_MAX - PRI_MIN + 1

fixed_point load_avg;
int ready_threads;

struct mlfq {
  struct queue queues[NUM_QUEUES];
  mlfq_pq mpq;
};

void mlfq_init(void);
void mlfq_queue_init(struct queue* q, int priority);
void mlfq_add(struct thread* t);
bool mlfq_empty(void);
void update_load_avg(void);
void recalc_recent_cpu_all(void);
void recalc_recent_cpu(struct thread* t);
void recalc_priority_all(void);

#endif
