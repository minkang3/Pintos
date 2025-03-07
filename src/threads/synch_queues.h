#ifndef SYNCH_QUEUES_H
#define SYNCH_QUEUES_H
#include "thread.h"
#include "binary_heap.h"
#include "synch.h"

struct semaphore_elem 
  {
    int priority;
    struct semaphore semaphore;
  };

void sema_queue_init(struct bin_heap* queue);
void sema_queue_add(struct thread* t, struct bin_heap* queue);
struct thread* sema_queue_pop(struct bin_heap* queue);

void cond_queue_init(struct bin_heap* queue);
void cond_queue_add(struct semaphore* e, struct bin_heap* queue);
struct semaphore* cond_queue_pop(struct bin_heap* queue);

#endif
