#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

char buff[256];

char arxiu[256];

int n2;

int n;

void Usage(){

    printf("Usage: ./cabeza_cola numero_lineas segundos f1 f2 ...\n");
    exit(1);
}

void alarma(int signal){

}

void ht(int signal){

    int pid;

    if(signal == SIGUSR1){

        pid = fork();

        if(pid == 0){

            sprintf(buff,"%d", n);

            execlp("head","head","-n", buff, arxiu, (char*)NULL);

            perror("execlp");
            exit(1);
        }
    }

    else if(signal == SIGUSR2){

        pid = fork();

        if(pid == 0){

            sprintf(buff,"%d", 2*n);

            execlp("tail","tail","-n", buff, arxiu, (char*)NULL);

            perror("execlp");
            exit(1);
        }

    }
            
}


int main(int argc, char *argv[])
{
    int status;
    pid_t pid;

    sigset_t mask;
    sigset_t mask1;

    struct sigaction sa;

    if(argc < 5) Usage();

    n = atoi(argv[1]);

    n2 = atoi(argv[2]);

    int aux = argc-3;

    if(aux % 2 != 0 || aux > 10) Usage();

    sigemptyset(&mask);
    sigfillset(&mask);
    sigprocmask(SIG_BLOCK, &mask, NULL);

    sa.sa_handler = &ht;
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

    sa.sa_handler = &alarma;
    sa.sa_flags = 0;
    sigfillset(&sa.sa_mask);

    if(sigaction(SIGALRM,&sa,NULL)<0){

        perror("sigaction");
        exit(1);
    }

    sigfillset(&mask1);
    sigdelset(&mask1, SIGALRM);

    sigdelset(&mask, SIGUSR1);
    sigdelset(&mask, SIGUSR2);

    for(int i = 1; i<=aux; i++){

        alarm(n2);

        sigsuspend(&mask1);

        sprintf(arxiu, "%s", argv[i+2]);

        sigsuspend(&mask);

    }

    while(aux > 0){

        pid = waitpid(-1, &status, 0);

        if(pid == -1){
            perror("waitpid");
            exit(1);
        }

        if(WIFEXITED(status)){
            printf("El hijo %d ha muerto por exit con parametro %d\n",
                pid, WEXITSTATUS(status));
        }

        aux--;
    }

    return 0;
}

