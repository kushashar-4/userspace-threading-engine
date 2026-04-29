/**
 * @file scheduler.c
 * @author Kush Ashar (kushashar13@gmail.com)
 * @brief Basic ready-queue based scheduler for user defined threads.
 * @version 0.1
 * @date 2026-04-27
 *
 * @copyright Copyright (c) 2026
 *
 */

// #include "ENGINE_CONFIG.h"
#include <stdio.h>
#include <unistd.h>

#include "engine.h"
#include "queue.h"

// Context switching functions
extern void ctx_switch_asm(TCB_t *old_thread, TCB_t *new_thread);

static TCB_t *curr_thread = NULL;
static TCB_t *idle_thread = NULL;

// Thread queues for scheduler logic

static TCBQueue_t ready_queue;
static TCBQueue_t blocked_queue;
static TCBQueue_t terminated_queue;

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
 * @brief Main scheduler logic (round robin for now). TODO: This entire function
 * must be made into a critical section
 *
 */
void schedule(void) {
  TCB_t *next_thread = dequeue(&ready_queue);
  // If there is a next thread ready to run, stop running the current thread,
  // enqueue the current thread, and context switch from the current thread to
  // the next one ready to run
  if (next_thread != NULL) {
    curr_thread->status = THREAD_READY;
    // Only enqueue a current running thread
    if (curr_thread != idle_thread) {
      enqueue(&ready_queue, curr_thread);
    }

    TCB_t *prev_thread = curr_thread;
    curr_thread = next_thread;
    curr_thread->status = THREAD_RUNNING;

    ctx_switch_asm(prev_thread, curr_thread);
  } else {
    // If there is no next thread in the queue, either keep running the current
    // thread if it exists & is running, or context switch from the current
    // thread to the idle thread.
    if (curr_thread != NULL && curr_thread->status == THREAD_RUNNING) {
      return;
    } else {
      TCB_t *prev_thread = curr_thread;
      curr_thread = idle_thread;
      curr_thread->status = THREAD_RUNNING;
      ctx_switch_asm(prev_thread, curr_thread);
    }
  }
}

/**
 * @brief Sets up scheduler and allows it to take over.
 *
 */
// Called from main. Create a dummy TCB that we can context switch from into the
// first ready task or the idle task. Also set up timer interrupts here.
void scheduler_start(void) {
  // Idle thread and main placeholder initialization
  idle_thread = create_thread(*idle_task, MIN_STACK_SIZE);
  static TCB_t main_placeholder;
  curr_thread = &main_placeholder;

  TCB_t *ready_thread = dequeue(&ready_queue);
  if (ready_thread == NULL) {
    ready_thread = idle_thread;
  }

  // Call function to set up timer interrupts

  TCB_t *prev_thread = curr_thread;
  curr_thread = ready_thread;
  curr_thread->status = THREAD_RUNNING;
  ctx_switch_asm(prev_thread, curr_thread);
}