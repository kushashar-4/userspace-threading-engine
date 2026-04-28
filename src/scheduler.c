/**
 * @file scheduler.c
 * @author Kush Ashar (kushashar13@gmail.com)
 * @brief Basic round-robin (for now) scheduler for user-defined threads.
 * @version 0.1
 * @date 2026-04-27
 *
 * @copyright Copyright (c) 2026
 *
 */

#include "ENGINE_CONFIG.h"
#include "engine.h"
#include <stdio.h>
#include <unistd.h>

extern void ctx_switch(TCB_t *old_thread, TCB_t *new_thread);

static TCB_t *curr_thread = NULL;
static TCB_t *idle_thread = NULL;

// Thread queues and helper functions, move to a utils module at some point
typedef struct {
  TCB_t *head;
  TCB_t *tail;
} TCBQueue_t;

static TCBQueue_t ready_queue;
static TCBQueue_t blocked_queue;
static TCBQueue_t terminated_queue;

static void enqueue(TCBQueue_t *q, TCB_t *tcb) {
  tcb->next = NULL;
  if (q->tail == NULL) {
    q->head = tcb;
    q->tail = tcb;
  } else {
    q->tail->next = tcb;
    q->tail = tcb;
  }
}

static TCB_t *dequeue(TCBQueue_t *q) {
  if (q->head == NULL)
    return NULL;

  TCB_t *ret_node = q->head;
  q->head = q->head->next;

  if (q->head == NULL) {
    q->tail = NULL;
  }

  return ret_node;
}

static void idle_task(void) {
  while (1) {
    pause();
  }
}

/**
 * @brief Add a thread to the scheduler ready queue.
 *
 * @param tcb
 */
void register_thread(TCB_t *tcb) {
  if (tcb->status == THREAD_READY) {
    enqueue(&ready_queue, tcb);
  } else {
    printf("Unable to register thread with scheduler - ready state required.");
  }
}

/**
 * @brief Main scheduler logic. This entire function must be made into a
 * critical section
 *
 */
void schedule(void) {
#if SCH_TYPE_ROUND_ROBIN == 1
  // Round robin scheduler implementation
  //   TODO: Make this a critical section
  // Find the next thread, if it is not NULL, it means something is waiting to
  // run. Enqueue the current thread and switch to the new thread. If the next
  // thread is NULL, check if the current thread is still running/not in blocked
  // state. If so, keep running it. If not, run the idle thread.
  TCB_t *next_thread = dequeue(&ready_queue);
  if (next_thread != NULL) {
    curr_thread->status = THREAD_READY;
    enqueue(&ready_queue, curr_thread);

    TCB_t *prev_thread = curr_thread;
    curr_thread = next_thread;
    curr_thread->status = THREAD_RUNNING;

    ctx_switch(prev_thread, curr_thread);
  } else {
    if (curr_thread != NULL && curr_thread->status == THREAD_RUNNING) {
      return;
    } else {
      TCB_t *prev_thread = curr_thread;
      curr_thread = idle_thread;
      curr_thread->status = THREAD_RUNNING;
      ctx_switch(prev_thread, curr_thread);
    }
  }

#endif

#if SCH_TYPE_PRIO == 1
// Priority scheduler implementation
#endif

#if SCH_TYPE_FCFS == 1
// First come first serve scheduler implementation
#endif
}

void scheduler_init(void) {
  idle_thread = create_thread(*idle_task, 10);
  curr_thread = dequeue(&ready_queue);
}