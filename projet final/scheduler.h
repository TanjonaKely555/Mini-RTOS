#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>
#include "tasks.h"

// RTOS configuration

#define NUM_TASKS    3       // number of tasks in the system
#define STACK_SIZE   64      // stack size per task in words
                             // 64 words = 256 bytes per task

// Task Control Block (TCB)
// One TCB per task — holds the saved stack pointer.
// On every context switch:
//   - current task's SP is saved into tcb[current_task].sp
//   - next task's SP is loaded from tcb[next_task].sp

typedef struct {
    uint32_t *sp;            // pointer to top of task's saved stack
} TCB;

// Scheduler globals — defined in scheduler.c

extern TCB      tcb[NUM_TASKS];       // array of task control blocks
extern uint32_t task_stacks[NUM_TASKS][STACK_SIZE]; // task stacks
extern int      current_task;         // index of currently running task

// Scheduler API

// scheduler_init()
// Initializes each task's stack with a fake exception frame
// so the first context switch works correctly.
// Must be called before scheduler_start().
void scheduler_init(void);

// scheduler_start()
// Loads the first task's stack pointer and launches it.
// Never returns.
void scheduler_start(void);

// SysTick_Handler()
// Called automatically by hardware every SysTick interval.
// Performs the Round-Robin context switch.
// Defined in scheduler.c as naked assembly function.
void SysTick_Handler(void);

#endif // SCHEDULER_H