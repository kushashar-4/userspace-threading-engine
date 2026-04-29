#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>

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

#endif