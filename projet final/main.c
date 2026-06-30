// main.c — Mini-RTOS compteur electrique
// Entry point — initializes scheduler and SysTick, starts RTOS

#include "scheduler.h"
#include "tasks.h"

// SysTick registers (memory-mapped)

#define SYST_CSR    (*((volatile uint32_t *)0xE000E010))  // Control and Status
#define SYST_RVR    (*((volatile uint32_t *)0xE000E014))  // Reload Value
#define SYST_CVR    (*((volatile uint32_t *)0xE000E018))  // Current Value


// SysTick configuration
// Reload value = number of clock cycles per task slice - 1
// At 10 MHz simulator clock:
//   1000 cycles = 100 microseconds per task slice
//   Full Round-Robin cycle = 3 × 100 µs = 300 µs

#define SYSTICK_RELOAD  999     // 1000 cycles per slice (999 = 1000-1)


// main()
// 1. Initialize scheduler (build task stacks)
// 2. Configure SysTick timer
// 3. Start scheduler (never returns)

int main(void) {

    // ── Step 1: Initialize scheduler ───────────────────────────
    // Builds fake exception frames on each task's stack
    // Must be done before SysTick is enabled
    scheduler_init();

    // ── Step 2: Configure SysTick ──────────────────────────────

    // Set reload value — defines task slice duration
    SYST_RVR = SYSTICK_RELOAD;

    // Clear current value — ensures counter starts fresh
    SYST_CVR = 0;

    // Start SysTick:
    // bit 2 (CLKSOURCE) = 1 → use CPU clock
    // bit 1 (TICKINT)   = 1 → enable SysTick interrupt
    // bit 0 (ENABLE)    = 1 → start counter
    SYST_CSR = 0x07;

    // ── Step 3: Start scheduler ────────────────────────────────
    // Loads task 0 (TaskBlink) context and jumps into it
    // This function never returns
    scheduler_start();

    // Never reached — just to satisfy compiler
    while(1);
}