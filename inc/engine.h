/**
 * @file thread.h
 * @author Kush Ashar (kushashar13@gmail.com)
 * @brief User-facing thread management API.
 * @version 0.1
 * @date 2026-04-27
 *
 * @copyright Copyright (c) 2026
 *
 */

#ifndef THREAD_H
#define THREAD_H
// Types
#include <stddef.h>
#include <stdint.h>

#define MAX_STACK_SIZE 4096
typedef struct {
  void *stack_top_ptr;
  void *stack_base_ptr;
} TCB_StackInfo_t;

typedef enum {
  THREAD_READY = 0,
  THREAD_RUNNING,
  THREAD_BLOCKED,
  THREAD_TERMINATED,
} TCB_Status_e;

typedef struct TCB_t {
  TCB_StackInfo_t stack_info;
  TCB_Status_e status;
  uint32_t id;

  struct TCB_t *next;
} TCB_t;

// Thread functions
TCB_t *create_thread(void (*entry_point)(void), size_t stack_size);

// Scheduler functions
void register_thread(TCB_t *tcb);
void schedule(void);
void scheduler_init(void);

#endif