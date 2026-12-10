#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <errno.h>

char buff[256];

int pids[10] = {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1};

int fillsvius = 0;

void Usage(){
    sprintf(buff, "./creator argv[1] <= 10\n");
    write(1, buff, strlen(buff));
    exit(1);
}

void trata_signal_pare(int signal){

    if(signal == SIGUSR1){

        for(int i = 0; i<10; i++){

            if(pids[i] != -1){

                if(kill(pids[i], SIGUSR1) < 0){

                    perror("kill");

                    exit(1);
    
                }

                sprintf(buff,"El padre envia SIGUSR1 al proceso(%d) con PID %d\n", i, pids[i]);

                write(1, buff, strlen(buff));
            } 
        }
    }

    else if(signal == SIGCHLD){

        pid_t pid;

        while((pid = waitpid(-1, NULL, WNOHANG)) > 0){

            fillsvius--;

            for(int i = 0; i < 10; i++){

                if(pids[i] == pid){
                    pids[i] = -1;
                    break;
                }
            }
        }
    }
}

void trata_signal(int signal1){

    if(signal1 == SIGUSR1){

        sprintf(buff, "El proces fill %d ha rebut un SIGUSR1\n",getpid());
        write(1, buff, strlen(buff));
    }
}

int main(int argc, char *argv[])
{

    if(argc != 2) Usage();

    int n = atoi(argv[1]);

    if(n < 1 || n > 10) Usage();

    int i;

    pid_t pid;

    struct sigaction sa;

    sigset_t mask;

    sigemptyset(&mask);
    sigfillset(&mask);

    if(sigprocmask(SIG_BLOCK, &mask, NULL) < 0){

        perror("sigprocmask");
        exit(1);
    }

    sa.sa_handler = &trata_signal;
    sa.sa_flags = SA_RESETHAND;
    sigemptyset(&sa.sa_mask);

    for(i = 0; i<n; i++){
        
        pid = fork();

        switch (pid) {

            case -1:

                perror("fork");
                exit(EXIT_FAILURE);

            case 0:

                if(sigaction(SIGUSR1, &sa, NULL)<0){

                    perror("sigaction");
                    exit(1);
                }

                sigemptyset(&mask);
                sigfillset(&mask);
                sigdelset(&mask, SIGUSR1);

                while(1){

                    if(sigsuspend(&mask) == -1 && errno != EINTR){
                        perror("sigsuspend");
                        exit(1);
                    }
                }

            default:

                pids[i] = pid;

                fillsvius++;                
        }
    }

    sa.sa_handler = &trata_signal_pare;
    sa.sa_flags = 0;
    sigfillset(&sa.sa_mask);

    if(sigaction(SIGUSR1, &sa, NULL)<0){

        perror("sigaction");
        exit(1);
    }

    if(sigaction(SIGCHLD, &sa, NULL)<0){

        perror("sigaction");
        exit(1);
    }
                    
    sigemptyset(&mask);
    sigfillset(&mask);
    sigdelset(&mask, SIGUSR1);
    sigdelset(&mask, SIGCHLD);

    while(fillsvius > 0){

        if(sigsuspend(&mask) == -1 && errno != EINTR){
            perror("sigsuspend");
            exit(1);
        }
    }

    exit(n);
}