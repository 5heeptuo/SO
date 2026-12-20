#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void Usage(){

    printf("Usage: ./jerarquia_basica 0 < int <= 10\n");

    exit(1);
}


int main(int argc, char *argv[])
{
    int status;
    pid_t pid;

    if(argc != 2) Usage();

    int n = atoi(argv[1]);

    if(n > 10 || n < 1) Usage();

    for(int i = 1; i<=n; i++){
        
        pid = fork();

        switch (pid) {

        case -1:
            perror("fork");
            exit(EXIT_FAILURE);

        case 0:
            
            printf("Soy el hijo %d y me han creado %d posición\n", getpid(), i);
            exit(i);
        
        default:
            
            break;
        }
    }

    while(n>0){

        if((pid = waitpid(-1, &status, 0)) > 0){

            if(WIFEXITED(status)){

                printf("El hijo %d ha muerto por exit con parametro %d\n", pid, WEXITSTATUS(status));

            }

            else{

                perror("waitpid");

                exit(1);
            }
        }

        else{

            perror("waitpid");

            exit(1);
        }

        n--;
    }

    return 0;
}