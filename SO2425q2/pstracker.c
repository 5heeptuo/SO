#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

char buff[256];

void Usage(){

    sprintf(buff, "./pstracker argv[1]\n");
    write(1, buff, strlen(buff));
    exit(1);
}


int main(int argc, char *argv[])
{
    pid_t pid;

    int status;

    if(argc != 2) Usage();

    while(1){
        
        pid = fork();

        switch (pid) {
            case -1:
                perror("fork");
                exit(EXIT_FAILURE);
            case 0:
            
                execlp("./comptaps.sh", "comptaps.sh", argv[1], (char*)NULL);
                
                perror("exclp");
                exit(EXIT_FAILURE);

            default:
                
                while((pid = waitpid(-1, &status, WNOHANG)) == 0){

                    if(pid<0){

                        perror("waitpid");

                        exit(1);
                    }
                }

                if(WIFEXITED(status)){

                    if(WEXITSTATUS(status) == 0){

                        sprintf(buff,"ya no quedan instancias del programa %s en ejecucion\n",argv[1]);
                        write(1, buff, strlen(buff));
                            
                        exit(0);
                    }
                }
        }
    }

    return 1;
}