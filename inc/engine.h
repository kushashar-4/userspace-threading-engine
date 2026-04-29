/**
 * @file thread.h
 * @author Kush Ashar (kushashar13@gmail.com)
 * @brief Thread management API (needs a fat refactor atm)
 * @version 0.1
 * @date 2026-04-27
 *
 * @copyright Copyright (c) 2026
 *
 */

#ifndef THREAD_H
#define THREAD_H

#include <stddef.h>
#include <stdint.h>

#include "types.h"
// Types

#define MIN_STACK_SIZE 2048
#define DEFAULT_STACK_SIZE 8192
#define MAX_STACK_SIZE 1048576

// API functions
// Thread functions
TCB_t *create_thread(void (*entry_point)(void), size_t stack_size);
void thread_sleep(TCB_t *tcb);
void scheduler_start(void);

// Scheduler functions (TODO: Separate these out into a private API instead of
// public)
void register_thread(TCB_t *tcb);
void schedule(void);

#endif