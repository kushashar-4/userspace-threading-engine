/**
 * @file thread.c
 * @author Kush Ashar (kushashar13@gmail.com)
 * @brief User-facing thread management API implementation.
 * @version 0.1
 * @date 2026-04-27
 *
 * @copyright Copyright (c) 2026
 *
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#include "ENGINE_CONFIG.h"
#include "engine.h"

#define SIXTEEN_BYTE_ALIGN ~0xF
#define NUM_RELEVANT_REGS 6

static int thread_id_tracker = 0;

static void init_stack_frame(TCB_t *tcb, void (*entry_point)(void));

static void init_stack_frame(TCB_t *tcb, void (*entry_point)(void)) {
  uint64_t *sp = (uint64_t *)tcb->stack_info.stack_top_ptr;
  *(--sp) = (uint64_t)entry_point;
  for (int i = 0; i < NUM_RELEVANT_REGS; i++) {
    *(--sp) = 0;
  }
}

TCB_t *create_thread(void (*entry_point)(void), size_t stack_size) {
  if (entry_point == NULL || stack_size > MAX_STACK_SIZE)
    return NULL;

  TCB_t *tcb = malloc(sizeof(*tcb));
  if (!tcb)
    return NULL;

  void *stack_base = malloc(stack_size);
  if (!stack_base) {
    free(tcb);
    return NULL;
  }

  uintptr_t stack_top = (uintptr_t)stack_base + stack_size;
  stack_top = stack_top & SIXTEEN_BYTE_ALIGN;
  tcb->stack_info.stack_top_ptr = (void *)stack_top;

  tcb->id = thread_id_tracker++;
  tcb->status = THREAD_READY;
  tcb->stack_info.stack_base_ptr = stack_base;

  init_stack_frame(tcb, entry_point);
  register_thread(tcb);

  return tcb;
}

// TODO: implement lol
void thread_sleep(TCB_t *tcb) { return; }
