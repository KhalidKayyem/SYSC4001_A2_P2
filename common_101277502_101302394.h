// @author Khalid Kayyem (101277502), Pulcherie Mbaye (101302394)
#ifndef COMMON_STUDENT_H
#define COMMON_STUDENT_H
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>

typedef struct { int multiple; int counter; int start_flag; int done; } shm_data_t;
union semun { int val; struct semid_ds* buf; unsigned short* array; };
static inline int sem_setval(int id,int v){ union semun u; u.val=v; return semctl(id,0,SETVAL,u); }
static inline int sem_down(int id){ struct sembuf op={0,-1,0}; return semop(id,&op,1); }
static inline int sem_up(int id){ struct sembuf op={0,1,0}; return semop(id,&op,1); }
#endif