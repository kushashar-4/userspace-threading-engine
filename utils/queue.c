/**
 * @file queue.c
 * @author Kush Ashar (kushashar13@gmail.com)
 * @brief Queue implementation for TCB structures
 * @version 0.1
 * @date 2026-04-29
 *
 * @copyright Copyright (c) 2026
 *
 */

#include "queue.h"

void enqueue(TCBQueue_t *q, TCB_t *tcb) {
  tcb->next = NULL;
  if (q->tail == NULL) {
    q->head = tcb;
    q->tail = tcb;
  } else {
    q->tail->next = tcb;
    q->tail = tcb;
  }
}

TCB_t *dequeue(TCBQueue_t *q) {
  if (q->head == NULL)
    return NULL;

  TCB_t *ret_node = q->head;
  q->head = q->head->next;

  if (q->head == NULL) {
    q->tail = NULL;
  }

  return ret_node;
}
