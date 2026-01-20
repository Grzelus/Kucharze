#ifndef KUCHARZE_H
#define KUCHARZE_H

/* Feature test macro for usleep */
#define _POSIX_C_SOURCE 200112L

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

/* Stałe konfiguracyjne */
#define LICZBA_KUCHARZY 5
#define POJEMNOSC_STOLU 5   /* Maksymalna liczba porcji */
#define DOPUSZCZALNE_OBCIAZENIE 100 /* Maksymalna waga całkowita */
#define MAX_WAGA_PORCJI 20    /* Maksymalna waga jednej porcji */

/* Klucze IPC (można wygenerować przez ftok, tu stałe dla uproszczenia) */
#define KEY_SEM 1111
#define KEY_MSG 2222
#define KEY_SHM 3333

/* Struktura komunikatu (porcji jedzenia) */
typedef struct {
  long mtype; /* Typ komunikatu (zawsze 1) */
  int waga;   /* Waga danej porcji */
} porcja;


/* Prototypy funkcji */
void myslenie(int id);
void jest_glodny(int id, int sem_id);
void przy_stole(int id, int msg_id, int shm_id, int sem_id);
void koniec_posilku(int id, int sem_id);

#endif