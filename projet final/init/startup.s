//================================================================
// startup.s — Mini-RTOS compteur electrique
// Cortex-M0 bare-metal startup code
//================================================================

// 1. VECTOR TABLE

    .syntax unified

    .section .vectors, "a", %progbits
    .global vector_table
vector_table:
    .word   initial_sp              // [0]  Initial stack pointer
    .word   reset_handler           // [1]  Reset
    .word   default_handler         // [2]  NMI
    .word   default_handler         // [3]  HardFault
    .word   default_handler         // [4]  Reserved
    .word   default_handler         // [5]  Reserved
    .word   default_handler         // [6]  Reserved
    .word   default_handler         // [7]  Reserved
    .word   default_handler         // [8]  Reserved
    .word   default_handler         // [9]  Reserved
    .word   default_handler         // [10] Reserved
    .word   default_handler         // [11] SVCall
    .word   default_handler         // [12] Reserved
    .word   default_handler         // [13] Reserved
    .word   default_handler         // [14] PendSV
    .word   SysTick_Handler         // [15] SysTick → context switch

    .space  32*4                    // [16-47] peripheral IRQ slots

// 2. STACK  (512 bytes in RAM)

    .section .stack, "aw", %nobits
    .global initial_sp
    .balign 8
stack_mem:
    .space  512
initial_sp = .

// 3. EXCEPTION HANDLERS

    .text
    .balign 2

    // reset_handler: entry point after power-on
    .global reset_handler
    .thumb_func
reset_handler:
    ldr     r0, =pre_main
    bx      r0
    .size   reset_handler, .-reset_handler

    // default_handler: catches all unhandled exceptions
    // halt here — check IPSR in debugger to find which exception fired
    .global default_handler
    .thumb_func
default_handler:
    b       .
    .size   default_handler, .-default_handler

// 4. PRE_MAIN — runtime initialization before main()

    .global pre_main
    .thumb_func
pre_main:

    // --- Copy .data initial values from ROM to RAM ---
    ldr     r0, =Load$$ER_RW$$RW$$Base      // .data start in ROM
    ldr     r1, =Load$$ER_RW$$RW$$Limit     // .data end in ROM
    ldr     r2, =Image$$ER_RW$$RW$$Base     // .data destination in RAM

rw_next:
    cmp     r0, r1
    bge     rw_done
    ldmia   r0!, {r3}                       // read word from ROM
    stmia   r2!, {r3}                       // write word to RAM
    b       rw_next
rw_done:

    // --- Zero-initialize .bss ---
    ldr     r0, =Image$$ER_RW$$ZI$$Base     // .bss start in RAM
    ldr     r1, =Image$$ER_RW$$ZI$$Limit    // .bss end in RAM
    movs    r2, #0

zi_next:
    cmp     r0, r1
    bge     zi_done
    stmia   r0!, {r2}                       // write zero
    b       zi_next
zi_done:

    // --- Call main() ---
    ldr     r0, =main
    blx     r0

    // --- If main() ever returns, loop forever ---
L0: b       L0
    .size   pre_main, .-pre_main

    .eabi_attribute Tag_ABI_align_preserved, 1

    .end