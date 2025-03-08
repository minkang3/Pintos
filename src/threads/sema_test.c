#include "thread.h"
#include <stdio.h>
#include "threads/synch.h"

static struct semaphore sema;

void sema_test_thread(void);

void sema_test(void) {
  sema_init(&sema, 0);

  thread_set_priority (PRI_MIN);
  thread_create("thread1", PRI_MAX, sema_test_thread, NULL);
  msg ("Back in main (should print second)");
  sema_up(&sema);
  msg("After waking up from main (should print fourth)");
  sema_up(&sema);
}

void sema_test_thread(void) {
  msg ("In sema test thread (should print first)");
  sema_down(&sema);
  msg ("Semaphore thread woken up (should print third)");
}
