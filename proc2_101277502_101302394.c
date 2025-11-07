// @author Khalid Kayyem (101277502), Pulcherie Mbaye (101302394)
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <time.h>
#include "common_101277502_101302394.h"

static void msleep(int ms){ struct timespec ts={ms/1000,(ms%1000)*1000000L}; nanosleep(&ts,NULL); }

int main(int argc,char**argv){
    if(argc<3) return 2;
    int shmid=atoi(argv[1]), semid=atoi(argv[2]);
    shm_data_t* sh=(shm_data_t*)shmat(shmid,NULL,0);
    while(1){ sem_down(semid); int go=sh->start_flag; sem_up(semid); if(go) break; msleep(50); }
    int d=0;
    while(1){
        d--;
        sem_down(semid);
        int cur=sh->counter, m=sh->multiple, done=sh->done;
        if(cur%m==0){ printf("P2 sees %d (x%d), d=%d\n",cur,m,d); fflush(stdout); }
        if(d<-500) done=1;
        if(done) sh->done=1;
        sem_up(semid);
        if(done) break;
        msleep(80);
    }
    shmdt(sh);
    return 0;
}