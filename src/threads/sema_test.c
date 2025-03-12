#include "thread.h"
#include <stdio.h>
#include "threads/synch.h"
#include "threads/mlfq.h"

void mlfq_test(void) {
  ASSERT(thread_mlfqs);
  msg("Num ready_threads: %d", ready_threads);
}
