// @author Khalid Kayyem (101277502), Pulcherie Mbaye (101302394)
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <time.h>
#include "common_101277502_101302394.h"

static void msleep(int ms){ struct timespec ts={ms/1000,(ms%1000)*1000000L}; nanosleep(&ts,NULL); }

int main(void){
    key_t shm_key=ftok(".",0x51), sem_key=ftok(".",0x52);
    int shmid=shmget(shm_key,sizeof(shm_data_t),IPC_CREAT|0666);
    int semid=semget(sem_key,1,IPC_CREAT|0666);
    sem_setval(semid,1);

    shm_data_t *sh=(shm_data_t*)shmat(shmid,NULL,0);
    sh->multiple=3; sh->counter=0; sh->start_flag=0; sh->done=0;

    pid_t pid=fork();
    if(pid==0){
        char a[32],b[32]; snprintf(a,sizeof(a),"%d",shmid); snprintf(b,sizeof(b),"%d",semid);
        execl("./proc2_101277502_101302394","proc2_101277502_101302394",a,b,(char*)NULL);
        _exit(127);
    }

    int cycle=0, x=0;
    while(1){
        x++; cycle++;
        sem_down(semid);
        sh->counter=x;
        if(sh->counter>100) sh->start_flag=1;
        int m=sh->multiple, done=sh->done;
        sem_up(semid);
        if(done) break;
        if(x%m==0){
            printf("P1 cycle %d: %d is a multiple of %d\n",cycle,x,m);
            fflush(stdout);
            msleep(120);
        } else msleep(20);
        if(x>500){
            sem_down(semid); sh->done=1; sem_up(semid);
            break;
        }
    }
    int st=0; waitpid(pid,&st,0);
    shmdt(sh); shmctl(shmid,IPC_RMID,NULL); semctl(semid,0,IPC_RMID);
    return 0;
}
