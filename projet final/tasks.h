#ifndef TASKS_H
#define TASKS_H

#include <stdint.h>

// ─── Constantes ──────────────────────────────────────
#define COUNTER_MAX   100    // valeur max du compteur
#define ALARM_SEUIL   50    // seuil déclenchement alarme

// ─── Variables partagées (définies dans tasks.c) ─────
extern volatile int counter;      // modifiée par Task1, lue par Task3
extern volatile int led_state;    // modifiée par Task2
extern volatile int alarm_flag;   // modifiée par Task3

// ─── Prototypes des tâches ───────────────────────────
void Task1(void);   // compteur croissant
void Task2(void);   // blink simulé
void Task3(void);   // détection de seuil

#endif // TASKS_H