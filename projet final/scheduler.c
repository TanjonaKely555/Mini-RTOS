// scheduler.c — Mini-RTOS Scheduler + Context Switch
#include "scheduler.h"

// Scheduler globals
TCB      tcb[NUM_TASKS];
uint32_t task_stacks[NUM_TASKS][STACK_SIZE];
int      current_task = 0;

// Task function pointer array
void (*task_functions[NUM_TASKS])(void) = {
    Task1,
    Task2,
    Task3
};

// scheduler_init()
void scheduler_init(void) {
    int i;
    uint32_t *stack_top;

    for (i = 0; i < NUM_TASKS; i++) {
        stack_top = &task_stacks[i][STACK_SIZE];

        // --- Build fake hardware exception frame (8 registers) ---
        *(--stack_top) = 0x01000000;                  // xPSR: T-bit set (Thumb mode)
        *(--stack_top) = (uint32_t)task_functions[i]; // PC: task entry
        *(--stack_top) = 0xFFFFFFF9;                  // LR: EXC_RETURN
        *(--stack_top) = 0x00000000;                  // R12
        *(--stack_top) = 0x00000000;                  // R3
        *(--stack_top) = 0x00000000;                  // R2
        *(--stack_top) = 0x00000000;                  // R1
        *(--stack_top) = 0x00000000;                  // R0

        // --- Build fake manual save frame (R4-R11) ---
        *(--stack_top) = 0x00000000;                  // R11
        *(--stack_top) = 0x00000000;                  // R10
        *(--stack_top) = 0x00000000;                  // R9
        *(--stack_top) = 0x00000000;                  // R8
        *(--stack_top) = 0x00000000;                  // R7
        *(--stack_top) = 0x00000000;                  // R6
        *(--stack_top) = 0x00000000;                  // R5
        *(--stack_top) = 0x00000000;                  // R4

        tcb[i].sp = stack_top;
    }
}

// scheduler_start()
void scheduler_start(void) {
    __asm volatile (
        "LDR R0, =tcb                \n" // R0 = &tcb[0]
        "LDR R1, [R0]                \n" // R1 = tcb[0].sp (adresse mémoire de la pile)
        "MOV SP, R1                  \n" // SP = R1 (Chargement valide de SP via registre bas)
        "POP {R4-R7}                 \n" // Dépile la première moitié (R4 à R7)
        "POP {R0-R3}                 \n" // Extrait la seconde moitié (R8-R11 temporairement dans R0-R3)
        "MOV R8, R0                  \n" // Transfère vers les registres hauts
        "MOV R9, R1                  \n"
        "MOV R10, R2                 \n"
        "MOV R11, R3                 \n"
        "LDR R0, =0xFFFFFFF9         \n" // Charge EXC_RETURN dans un registre bas
        "MOV LR, R0                  \n" // Copie vers le Link Register
        "BX  LR                      \n" // Quitte l'exception -> Lance TaskBlink
    );
}

// SysTick_Handler()
__attribute__((naked)) void SysTick_Handler(void) {
    __asm volatile (
        // ── SAUVEGARDE DU CONTEXTE DE LA TÂCHE COURANTE ──
        "PUSH {R4-R7}                \n" // Sauvegarde immédiate des registres bas R4-R7
        "MOV  R4, R8                 \n" // Déplace les registres hauts vers les registres bas
        "MOV  R5, R9                 \n"
        "MOV  R6, R10                \n"
        "MOV  R7, R11                \n"
        "PUSH {R4-R7}                \n" // Sauvegarde R8-R11 (sous forme déguisée) sur la pile

        "LDR  R0, =current_task      \n" // R0 = &current_task
        "LDR  R1, [R0]               \n" // R1 = index de la tâche courante
        "LDR  R2, =tcb                \n" // R2 = adresse de base du tableau tcb[]
        
        "MOV  R3, R1                 \n" // R3 = index
        "LSLS R3, R3, #2             \n" // R3 = index * 4 (Décalage Thumb valide à 2 opérandes)
        
        "ADD  R2, R2, R3             \n" // R2 = &tcb[current_task]
        "MOV  R4, SP                 \n" // Copie SP dans un registre bas valide
        "STR  R4, [R2]               \n" // tcb[current_task].sp = SP

        // ── ORDONNANCEMENT ROUND-ROBIN ──
        "ADDS R1, R1, #1             \n" // current_task++
        "MOVS R3, #3                 \n" // R3 = 3 (Nombre de tâches)
        "CMP  R1, R3                 \n" // Est-on arrivé au bout ?
        "BLT  no_wrap                \n" // Non -> Passage au chargement
        "MOVS R1, #0                 \n" // Oui -> On boucle et revient à 0
    "no_wrap:                        \n"
        "STR  R1, [R0]               \n" // Met à jour current_task en mémoire

        // ── CHARGEMENT DE LA TÂCHE SUIVANTE ──
        "LDR  R2, =tcb                \n" // R2 = adresse de base du tableau tcb[]
        "MOV  R3, R1                 \n" // R3 = nouvel index de tâche
        "LSLS R3, R3, #2             \n" // R3 = index * 4
        "ADD  R2, R2, R3             \n" // R2 = &tcb[next_task]
        "LDR  R4, [R2]               \n" // R4 = tcb[next_task].sp
        "MOV  SP, R4                 \n" // Restaure le Stack Pointer du processeur

        // ── RESTAURATION DU CONTEXTE DE LA NOUVELLE TÂCHE ──
        "POP  {R4-R7}                \n" // Récupère les valeurs originelles de R8-R11 dans R4-R7
        "MOV  R8, R4                 \n" // Transfère vers les vrais registres hauts
        "MOV  R9, R5                 \n"
        "MOV  R10, R6                \n"
        "MOV  R11, R7                \n"
        "POP  {R4-R7}                \n" // Restaure enfin les vrais registres bas R4-R7 de la tâche
        
        "BX   LR                     \n" // Retour d'exception matériel automatique !
    );
}