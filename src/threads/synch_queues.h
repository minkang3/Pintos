#ifndef SYNCH_QUEUES_H
#define SYNCH_QUEUES_H
#include "threads/thread.h"
#include "threads/binary_heap.h"
#include "threads/synch.h"

void sema_queue_init(struct bin_heap* queue);
void sema_queue_add(struct thread* t, struct bin_heap* queue);
struct thread* sema_queue_pop(struct bin_heap* queue);

void cond_queue_init(struct bin_heap* queue);
void cond_queue_add(struct thread* t, struct bin_heap* queue);
struct thread* cond_queue_pop(struct bin_heap* queue);

#endif
