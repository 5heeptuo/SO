#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

char buff[256];

void Usage(){

    printf("Usage: ./cabeza_cola numero_lineas segundos f1 f2 ...\n");
    exit(1);
}


int main(int argc, char *argv[])
{
    int status;
    pid_t pid;

    if(argc < 5) Usage();

    int n = atoi(argv[1]);

    //int n2 = atoi(argv[2]);

    int aux = argc-3;

    if(aux % 2 != 0 || aux > 10) Usage();

    for(int i = 1; i<=aux; i++){
        
        pid = fork();

        switch (pid) {

        case -1:
            perror("fork");
            exit(EXIT_FAILURE);

        case 0:

            if(i % 2 != 0){

                sprintf(buff,"%d", n);

                execlp("head","head","-n", buff, argv[i+2], (char*)NULL);

                perror("execlp");
                exit(1);
            }

            else{

                sprintf(buff,"%d", 2*n);

                execlp("tail","tail","-n", buff, argv[i+2], (char*)NULL);

                perror("execlp");
                exit(1);


            }
            
        default:
            
            break;
        }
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