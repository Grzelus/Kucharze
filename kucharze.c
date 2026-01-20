#include "kucharze.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <time.h>

void sem_op(int sem_id, int sem_num, int op) {
  struct sembuf buf;
  buf.sem_num = sem_num;
  buf.sem_op = op;
  buf.sem_flg = 0;
  if (semop(sem_id, &buf, 1) == -1) {
    perror("Dzialanie na semaforze");
    exit(1);
  }
}

void myslenie(int id) {
  printf("Kucharz numer %d: Mysle...\n", id);
  usleep(rand() % 1000000);
}

void jest_glodny(int id, int sem_id) {
  printf("Kucharz numer %d: Czekam na widelce...\n", id);
  int widelec_1 = id;
  int widelec_2 = (id + 1) % LICZBA_KUCHARZY;

  sem_op(sem_id, 5, -1);

  sem_op(sem_id, widelec_1, -1);
  sem_op(sem_id, widelec_2, -1);

  sem_op(sem_id, 5, 1);

  printf("Kucharz numer %d: Mam widelce.\n", id);
}

void koniec_posilku(int id, int sem_id) {
  int widelec_1 = id;
  int widelec_2 = (id + 1) % LICZBA_KUCHARZY;

  sem_op(sem_id, widelec_1, 1);
  sem_op(sem_id, widelec_2, 1);

  printf("Kucharz numer %d: Skonczylem posilek.\n", id);
}

void przy_stole(int id, int msg_id, int shm_id, int sem_id) {
  (void)sem_id;
  printf("Kucharz numer %d: Jestem przy stole.\n", id);
  int *aktualna_waga_stolu = (int *)shmat(shm_id, NULL, 0);
  if (aktualna_waga_stolu == (void *)-1) {
    perror("przylaczenie pamieci wspoldzielonej");
    exit(1);
  }

  struct msqid_ds buf;
  msgctl(msg_id, IPC_STAT, &buf);

  int zadanie = rand() % 2;

  if (buf.msg_qnum == 0) {
    zadanie = 0;
  } else if (buf.msg_qnum >= POJEMNOSC_STOLU) {
    zadanie = 1;
  } else if (*aktualna_waga_stolu >= DOPUSZCZALNE_OBCIAZENIE) {
    zadanie = 1;
  }

  if (zadanie == 0) {
    int waga_porcji = (rand() % MAX_WAGA_PORCJI) + 1;
    if (buf.msg_qnum < POJEMNOSC_STOLU &&
        (*aktualna_waga_stolu + waga_porcji <= DOPUSZCZALNE_OBCIAZENIE)) {
      porcja p;
      p.mtype = 1;
      p.waga = waga_porcji;
      if (msgsnd(msg_id, &p, sizeof(int), 0) == -1) {
        perror("Wstawienie porcji na stol");
        exit(1);
      } else {
        *aktualna_waga_stolu += waga_porcji;
        printf("Kucharz numer %d: Ugotowałem porcję (waga: %d). Stół: %ld/%d "
               "szt, %d/%d wag.\n",
               id, waga_porcji, buf.msg_qnum + 1, POJEMNOSC_STOLU,
               *aktualna_waga_stolu, DOPUSZCZALNE_OBCIAZENIE);
      }
    } else {
      printf("Kucharz numer %d: Chcialem gotowac, ale brak miejsce mi "
             "przeszkodzil\n", id);
    }
  } else {
    porcja p;
    if (msgrcv(msg_id, &p, sizeof(int), 1, IPC_NOWAIT) != -1) {
      *aktualna_waga_stolu -= p.waga;
      printf("Zjadlem porcje o wadze %d.\n", p.waga);
    } else {
      printf("Chcialem zjesc, ale stol byl pusty\n");
    }
  }

  shmdt(aktualna_waga_stolu);
  sleep(1);
}

int main() {
  int sem_id = semget(KEY_SEM, 6, IPC_CREAT | 0600);

  for (int i = 0; i < 6; i++) {
    semctl(sem_id, i, SETVAL, 1);
  }

  int msg_id = msgget(KEY_MSG, IPC_CREAT | 0600);
  msgctl(msg_id, IPC_RMID, NULL);
  msg_id = msgget(KEY_MSG, IPC_CREAT | 0600);

  int shm_id = shmget(KEY_SHM, sizeof(int), IPC_CREAT | 0600);
  int *aktualna_waga_stolu = (int *)shmat(shm_id, NULL, 0);

  if (aktualna_waga_stolu != (void *)-1) {
    *aktualna_waga_stolu = 0;
    shmdt(aktualna_waga_stolu);
  }

  pid_t pids[LICZBA_KUCHARZY];

  for (int i = 0; i < LICZBA_KUCHARZY; i++) {
    pids[i] = fork();
    if (pids[i] == 0) {
        srand(getpid());
      while (1) {
        myslenie(i);
        jest_glodny(i, sem_id);
        przy_stole(i, msg_id, shm_id, sem_id);
        koniec_posilku(i, sem_id);
      }
      exit(0);
    }
  }

  for (int i = 0; i < LICZBA_KUCHARZY; i++) {
    wait(NULL);
  }
  
  return 0;
}