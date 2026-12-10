#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <signal.h>

char buff[256];

void errorExit(char *msg){
    perror(msg);
    exit(1);
}


void Usage(){

    sprintf(buff, "./Npidstat 0 < arg1 <= 60 <PID>\n");
    write(1, buff, strlen(buff));
}


int main(int argc, char *argv[]){

    if(argc != 3){

        Usage();
        exit(1);
    }

    int pid;

    int n = atoi(argv[1]);

    if(n > 60 || n < 1){

        Usage();

        exit(1);
    }

    pid = fork();

    switch (pid)
    {
        case -1:

            errorExit("Error en fork");
            
        case 0:
            
            execlp("pidstat", "pidstat", "-h", "-u", "-p", argv[2], "1", argv[1], (char*)NULL);

            errorExit("Error en execlp");

        default:

            while((pid = waitpid(-1, NULL, WNOHANG)) == 0){

                if(pid < 0){

                    errorExit("Error en waitpid");
                }
            }
    }

    return 0;
}
    