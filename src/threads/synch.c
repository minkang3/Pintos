/* This file is derived from source code for the Nachos
   instructional operating system.  The Nachos copyright notice
   is reproduced in full below. */

/* Copyright (c) 1992-1996 The Regents of the University of California.
   All rights reserved.

   Permission to use, copy, modify, and distribute this software
   and its documentation for any purpose, without fee, and
   without written agreement is hereby granted, provided that the
   above copyright notice and the following two paragraphs appear
   in all copies of this software.

   IN NO EVENT SHALL THE UNIVERSITY OF CALIFORNIA BE LIABLE TO
   ANY PARTY FOR DIRECT, INDIRECT, SPECIAL, INCIDENTAL, OR
   CONSEQUENTIAL DAMAGES ARISING OUT OF THE USE OF THIS SOFTWARE
   AND ITS DOCUMENTATION, EVEN IF THE UNIVERSITY OF CALIFORNIA
   HAS BEEN ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

   THE UNIVERSITY OF CALIFORNIA SPECIFICALLY DISCLAIMS ANY
   WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
   WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
   PURPOSE.  THE SOFTWARE PROVIDED HEREUNDER IS ON AN "AS IS"
   BASIS, AND THE UNIVERSITY OF CALIFORNIA HAS NO OBLIGATION TO
   PROVIDE MAINTENANCE, SUPPORT, UPDATES, ENHANCEMENTS, OR
   MODIFICATIONS.
*/

#include "threads/synch.h"
#include <stdio.h>
#include <string.h>
#include "threads/interrupt.h"
#include "threads/thread.h"
#include "threads/synch_queues.h"

extern bool thread_mlfqs;

/* Initializes semaphore SEMA to VALUE.  A semaphore is a
   nonnegative integer along with two atomic operators for
   manipulating it:

   - down or "P": wait for the value to become positive, then
     decrement it.

   - up or "V": increment the value (and wake up one waiting
     thread, if any). */
void
sema_init (struct semaphore *sema, unsigned value) 
{
  ASSERT (sema != NULL);

  sema->value = value;

  //pq_init(&sema->queue);
  list_init(&sema->waiters);
}

/* Down or "P" operation on a semaphore.  Waits for SEMA's value
   to become positive and then atomically decrements it.

   This function may sleep, so it must not be called within an
   interrupt handler.  This function may be called with
   interrupts disabled, but if it sleeps then the next scheduled
   thread will probably turn interrupts back on. */
void
sema_down (struct semaphore *sema) 
{
  enum intr_level old_level;
  struct thread* cur = thread_current();

  ASSERT (sema != NULL);
  ASSERT (!intr_context ());

  old_level = intr_disable ();
  while (sema->value == 0) 
    {
      cur->blocking_sema = sema;
      //pq_add(&sema->queue, cur);
      //list_insert_ordered(&sema->waiters, &cur->elem);
      list_push_back(&sema->waiters, &cur->elem);
      thread_block ();
    }
  cur->blocking_sema = NULL;
  sema->value--;
  intr_set_level (old_level);
}

/* Down or "P" operation on a semaphore, but only if the
   semaphore is not already 0.  Returns true if the semaphore is
   decremented, false otherwise.

   This function may be called from an interrupt handler. */
bool
sema_try_down (struct semaphore *sema) 
{
  enum intr_level old_level;
  bool success;

  ASSERT (sema != NULL);

  old_level = intr_disable ();
  if (sema->value > 0) 
    {
      sema->value--;
      success = true; 
    }
  else
    success = false;
  intr_set_level (old_level);

  return success;
}

/* Up or "V" operation on a semaphore.  Increments SEMA's value
   and wakes up one thread of those waiting for SEMA, if any.

   This function may be called from an interrupt handler. */
void
sema_up (struct semaphore *sema) 
{
  enum intr_level old_level;

  ASSERT (sema != NULL);

  old_level = intr_disable ();

  sema->value++;

  //if (!pq_empty(&sema->queue)) {
  if (!list_empty(&sema->waiters)) {
    thread_unblock (list_entry (list_pop_front (&sema->waiters),
                                struct thread, elem));
    //thread_unblock(pq_pop_front(&sema->queue));
  }

  intr_set_level (old_level);
}

static void sema_test_helper (void *sema_);

/* Self-test for semaphores that makes control "ping-pong"
   between a pair of threads.  Insert calls to printf() to see
   what's going on. */
void
sema_self_test (void) 
{
  struct semaphore sema[2];
  int i;

  printf ("Testing semaphores...");
  sema_init (&sema[0], 0);
  sema_init (&sema[1], 0);
  thread_create ("sema-test", PRI_DEFAULT, sema_test_helper, &sema);
  for (i = 0; i < 10; i++) 
    {
      sema_up (&sema[0]);
      sema_down (&sema[1]);
    }
  printf ("done.\n");
}

/* Thread function used by sema_self_test(). */
static void
sema_test_helper (void *sema_) 
{
  struct semaphore *sema = sema_;
  int i;

  for (i = 0; i < 10; i++) 
    {
      sema_down (&sema[0]);
      sema_up (&sema[1]);
    }
}

/* Initializes LOCK.  A lock can be held by at most a single
   thread at any given time.  Our locks are not "recursive", that
   is, it is an error for the thread currently holding a lock to
   try to acquire that lock.

   A lock is a specialization of a semaphore with an initial
   value of 1.  The difference between a lock and such a
   semaphore is twofold.  First, a semaphore can have a value
   greater than 1, but a lock can only be owned by a single
   thread at a time.  Second, a semaphore does not have an owner,
   meaning that one thread can "down" the semaphore and then
   another one "up" it, but with a lock the same thread must both
   acquire and release it.  When these restrictions prove
   onerous, it's a good sign that a semaphore should be used,
   instead of a lock. */
void
lock_init (struct lock *lock)
{
  ASSERT (lock != NULL);

  lock->holder = NULL;
  lock->pri_donated = false;

  lock->value = 1;
  pq_init(&lock->queue);
}

void
donate_priority(struct lock* lock, struct thread* cur) {
  if (lock->holder->priority < cur->priority) {
    if (lock->holder->orig_pri < 0) {
      //lock->pri_donated = true;
      //lock->og_priority = lock->holder->priority;
      lock->holder->orig_pri = lock->holder->priority;
    }
    // Count number of unique locks per thread
    if (lock->pri_donated == false) {
      lock->og_priority = lock->holder->priority;

      lock->holder->num_donated++;
      lock->pri_donated = true;
    }

    lock->holder->priority = cur->priority;
    lock->donated_priority = cur->priority;

    synch_update_priority(lock->holder);

    if (lock->holder->blocking_lock != NULL) {
      donate_priority(lock->holder->blocking_lock, lock->holder);
    }
  }
}

/* Acquires LOCK, sleeping until it becomes available if
   necessary.  The lock must not already be held by the current
   thread.

   This function may sleep, so it must not be called within an
   interrupt handler.  This function may be called with
   interrupts disabled, but interrupts will be turned back on if
   we need to sleep. */
void
lock_acquire (struct lock *lock)
{
  enum intr_level old_level; 
  struct thread* cur;

  ASSERT (lock != NULL);
  ASSERT (!intr_context ());
  ASSERT (!lock_held_by_current_thread (lock));

  old_level = intr_disable();

  cur = thread_current();
  
  while (lock->value == 0) {
    // Donate priority
    if (!thread_mlfqs)
      donate_priority(lock, cur);

    cur->blocking_lock = lock;

    pq_add(&lock->queue, cur);
    thread_block();
  }

  cur->blocking_lock = NULL;

  lock->value = 0;
  lock->holder = thread_current ();

  intr_set_level(old_level);
}

/* Tries to acquires LOCK and returns true if successful or false{{{
   on failure.  The lock must not already be held by the current
   thread.

   This function will not sleep, so it may be called within an
   interrupt handler. */
bool
lock_try_acquire (struct lock *lock)
{
  bool success;
  enum intr_level old_level;

  ASSERT (lock != NULL);
  ASSERT (!lock_held_by_current_thread (lock));

  old_level = intr_disable();

  if (lock->value == 1) {
    lock->value = 0;
    success = true;
    lock->holder = thread_current ();
  } else {
    success = false;
  }

  intr_set_level(old_level);

  return success;
}/*}}}*/

/* Releases LOCK, which must be owned by the current thread.

   An interrupt handler cannot acquire a lock, so it does not
   make sense to try to release a lock within an interrupt
   handler. */
void
lock_release (struct lock *lock) 
{
  enum intr_level old_level;
  struct thread* cur = thread_current();

  ASSERT (lock != NULL);
  ASSERT (lock_held_by_current_thread (lock));

  // Check if priority has been donated
  if (!thread_mlfqs && lock->pri_donated) {
    //ASSERT (cur->num_donated > 0);
    cur->num_donated--;
    //if (cur->num_donated == 0)
    //  thread_set_priority(cur->orig_pri);

    if (lock->donated_priority >= cur->priority) {
      if (cur->num_donated == 0) {
	if (cur->scheduled_pri >= 0) {
	  cur->priority = cur->scheduled_pri;
	  cur->scheduled_pri = -1;
	} else {
	  cur->priority = cur->orig_pri;
	  cur->orig_pri = -1;
	}
      }
      else
	cur->priority = lock->og_priority;

    }

    lock->pri_donated = false;
  }

  old_level = intr_disable();

  lock->holder = NULL;
  lock->value = 1;

  if (!pq_empty(&lock->queue)) {
    thread_unblock(pq_pop_front(&lock->queue));
  }

  intr_set_level(old_level);
}

/* Returns true if the current thread holds LOCK, false
   otherwise.  (Note that testing whether some other thread holds
   a lock would be racy.) */
bool
lock_held_by_current_thread (const struct lock *lock) 
{
  ASSERT (lock != NULL);

  return lock->holder == thread_current ();
}

/* Initializes condition variable COND.  A condition variable
   allows one piece of code to signal a condition and cooperating
   code to receive the signal and act upon it. */
void
cond_init (struct condition *cond)
{
  ASSERT (cond != NULL);

  pq_init(&cond->queue);
}

/* Atomically releases LOCK and waits for COND to be signaled by
   some other piece of code.  After COND is signaled, LOCK is
   reacquired before returning.  LOCK must be held before calling
   this function.

   The monitor implemented by this function is "Mesa" style, not
   "Hoare" style, that is, sending and receiving a signal are not
   an atomic operation.  Thus, typically the caller must recheck
   the condition after the wait completes and, if necessary, wait
   again.

   A given condition variable is associated with only a single
   lock, but one lock may be associated with any number of
   condition variables.  That is, there is a one-to-many mapping
   from locks to condition variables.

   This function may sleep, so it must not be called within an
   interrupt handler.  This function may be called with
   interrupts disabled, but interrupts will be turned back on if
   we need to sleep. */
void
cond_wait (struct condition *cond, struct lock *lock) 
{
  enum intr_level old_level; 

  ASSERT (cond != NULL);
  ASSERT (lock != NULL);
  ASSERT (!intr_context ());
  ASSERT (lock_held_by_current_thread (lock));

  old_level = intr_disable();
  
  pq_add(&cond->queue, thread_current());
  lock_release (lock);
  thread_block();
  lock_acquire (lock);

  intr_set_level(old_level);
}

/* If any threads are waiting on COND (protected by LOCK), then
   this function signals one of them to wake up from its wait.
   LOCK must be held before calling this function.

   An interrupt handler cannot acquire a lock, so it does not
   make sense to try to signal a condition variable within an
   interrupt handler. */
void
cond_signal (struct condition *cond, struct lock *lock UNUSED) 
{
  enum intr_level old_level;
  
  ASSERT (cond != NULL);
  ASSERT (lock != NULL);
  ASSERT (!intr_context ());
  ASSERT (lock_held_by_current_thread (lock));

  old_level = intr_disable();

  if (!heap_empty(&cond->queue)) 
    //sema_up (&list_entry (list_pop_front (&cond->waiters),
    //                      struct semaphore_elem, elem)->semaphore);
    thread_unblock(pq_pop_front(&cond->queue));

  intr_set_level(old_level);
}

/* Wakes up all threads, if any, waiting on COND (protected by
   LOCK).  LOCK must be held before calling this function.

   An interrupt handler cannot acquire a lock, so it does not
   make sense to try to signal a condition variable within an
   interrupt handler. */
void
cond_broadcast (struct condition *cond, struct lock *lock) 
{
  ASSERT (cond != NULL);
  ASSERT (lock != NULL);

  while (!heap_empty(&cond->queue))
    cond_signal (cond, lock);
}

void
synch_update_priority(struct thread* t) {
  if (t->blocking_sema != NULL) {
    //pq_update_elem(&t->blocking_sema->queue, t);
  } else if (t->blocking_lock != NULL) {
    pq_update_elem(&t->blocking_lock->queue, t);
  } else if (t->status == THREAD_READY) {
    thread_ready_queue_update(t);
  }
}
