#ifndef ENGINE_CONFIG_H
#define ENGINE_CONFIG_H

// Scheduler type selection
// IMPORTANT: Only set one of these to one at once (or code will break badly)
#define SCH_TYPE_ROUND_ROBIN 1
#define SCH_TYPE_PRIO 0
#define SCH_TYPE_FCFS 0

// Thread stack configuration
#define MIN_STACK_SIZE 2048
#define DEFAULT_STACK_SIZE 8192
#define MAX_STACK_SIZE 1048576

#endif