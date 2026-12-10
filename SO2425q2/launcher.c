#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <errno.h>

char buff[256];

pid_t pid;

void Usage(){

    sprintf(buff, "./launcher argv[1]\n");
    write(1, buff, strlen(buff));
    exit(1);
}

void trata_alarm(int signal){

    if(signal == SIGALRM){

        kill(pid, SIGUSR1);

        alarm(5);
    }
}

int main(int argc, char *argv[])
{
    if(argc != 2) Usage();

    int status;
    int status2;

    struct sigaction sa;

    sigset_t mask;

    pid = fork();

    switch (pid) {

        case -1:

            perror("fork");
            exit(EXIT_FAILURE);

        case 0:

            execlp("./creator", "creator", argv[1], (char *)NULL);

            perror("Error execl creator");
            exit(1);

        default:

            break;

    }

    int pid2;

    pid2 = fork();

    switch (pid2) {

        case -1:

            perror("fork");
            exit(EXIT_FAILURE);

        case 0:

            execlp("./pstracker", "pstracker","creator", (char *)NULL);

            perror("Error execl pstracker");
            exit(1);

        default:

            break;

    }

    sigemptyset(&mask);

    sigfillset(&mask);

    if(sigprocmask(SIG_BLOCK, &mask, NULL) < 0){

        perror("sigprocmask");

        exit(1);

    }

    sa.sa_handler = &trata_alarm;
    sa.sa_flags = SA_RESTART;
    sigfillset(&sa.sa_mask);

    if(sigaction(SIGALRM, &sa, NULL)<0){

        perror("sigaction");

        exit(1);
    }

    sigemptyset(&mask);

    sigaddset(&mask, SIGALRM);

    if(sigprocmask(SIG_UNBLOCK, &mask, NULL) < 0){

        perror("sigprocmask");

        exit(1);

    }

    alarm(5);

    if(waitpid(pid, &status, 0) < 0){

        perror("waitpid");
        exit(1);
    }

    alarm(0);

    if(WIFEXITED(status)){

        printf("Ha finalitzat el proces %d que ha alliberat %d fills\n",
               pid, WEXITSTATUS(status));
    }
    else if(WIFSIGNALED(status)){

        printf("El proces %d ha acabat per signal %d\n",
               pid, WTERMSIG(status));
    }

    

    if(waitpid(pid2, &status2, 0) < 0){
        perror("waitpid2");

        exit(1);
    }

    return 0;
}