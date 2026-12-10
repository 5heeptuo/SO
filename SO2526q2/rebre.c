#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>

char a = 0x00;

void traduccio(int sig){

    if(sig == SIGUSR1){

        a = a << 1;
    }

    else if(sig == SIGUSR2){

        a = a << 1;
        a = a | 0x01;
    }

    else if(sig == SIGALRM){

        write(1, &a, 1);

        a = 0x00;
    }
}

int main(){

    sigset_t mask;
    struct sigaction sa;

    sigfillset(&mask);
    sigdelset(&mask, SIGINT);
    sigprocmask(SIG_BLOCK, &mask, NULL);

    sa.sa_handler = &traduccio;
    sa.sa_flags = 0;
    sigfillset(&sa.sa_mask);

    if(sigaction(SIGUSR1,&sa,NULL)<0){

        perror("sigaction");
        exit(1);
    }

    if(sigaction(SIGUSR2,&sa,NULL)<0){

        perror("sigaction");
        exit(1);
    }

    if(sigaction(SIGALRM,&sa,NULL)<0){

        perror("sigaction");
        exit(1);
    }

    sigdelset(&mask, SIGUSR1);
    sigdelset(&mask, SIGUSR2);
    sigdelset(&mask, SIGALRM);
    

    while(1){

        sigsuspend(&mask);
    }
}