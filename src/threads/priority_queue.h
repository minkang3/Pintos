#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include "thread.h"
#include <stdbool.h>

void priority_queue_init();
void priority_queue_add(struct thread* t);
struct thread* priority_queue_pop_front();
bool priority_queue_empty();
int get_highest_priority();
//void print_priority_queue();

bool thread_less(void* a, void* b);

#endif
