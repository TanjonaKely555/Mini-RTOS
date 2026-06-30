// tasks.c — Mini-RTOS Système de surveillance
// Task1 : compteur croissant
// Task2 : blink simulé
// Task3 : détection de seuil

#include "tasks.h"

// --- Définition des variables partagées --------------
volatile int counter    = 0;   // compteur modifié par Task1
volatile int led_state  = 0;   // état LED modifié par Task2
volatile int alarm_flag = 0;   // alarme modifiée par Task3

// --- Task1 : Compteur croissant -----------------------
// Incrémente counter de 0 à COUNTER_MAX puis repart à 0
void Task1(void) {
    while(1) {
        counter++;
        if (counter >= COUNTER_MAX) {
            counter = 0;
        }
    }
}

// --- Task2 : Blink simulé ----------------------------
// Simule le clignotement d'une LED
// led_state alterne entre 0 et 1
void Task2(void) {
    while(1) {
        led_state = !led_state;
    }
}

// --- Task3 : Détection de seuil ----------------------
// Surveille counter et déclenche alarm_flag
// si counter dépasse ALARM_SEUIL
void Task3(void) {
    while(1) {
        if (counter > ALARM_SEUIL) {
            alarm_flag = 1;   // alarme déclenchée
        } else {
            alarm_flag = 0;   // situation normale
        }
    }
}