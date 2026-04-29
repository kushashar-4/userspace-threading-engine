/**
 * @file queue.h
 * @author Kush Ashar (kushashar13@gmail.com)
 * @brief Queue implementation for TCB structures
 * @version 0.1
 * @date 2026-04-29
 *
 * @copyright Copyright (c) 2026
 *
 */

#ifndef QUEUE_H
#define QUEUE_H

#include "stddef.h"
#include "types.h"

typedef struct {
  TCB_t *head;
  TCB_t *tail;
} TCBQueue_t;

void enqueue(TCBQueue_t *q, TCB_t *tcb);
TCB_t *dequeue(TCBQueue_t *q);

#endif