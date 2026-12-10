#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>


char buff[256];


void Usage(){

    sprintf(buff, "./contain <file> <cadena>\n");
    write(1, buff, strlen(buff));
    exit(1);
}

int main(int argc, char *argv[])
{
    int wstatus;
    pid_t cpid, w;

    if(argc != 3) Usage();

    cpid = fork();
    if (cpid == -1)
    {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (cpid == 0)
    { /* Code executed by child */

        execlp("grep", "grep", "-q", argv[2], argv[1], (char*)NULL);

        perror("exclp");

        exit(1);

    }

    else
    { /* Code executed by parent */
        do
        {
            w = waitpid(cpid, &wstatus, 0);
            if (w == -1)
            {
                perror("waitpid");
                exit(EXIT_FAILURE);
            }

            if (WIFEXITED(wstatus))
            {
                if(!WEXITSTATUS(wstatus))
                printf("El fichero %s contiene %s\n", argv[1], argv[2]);

                else 
                printf("El fichero %s NO contiene %s\n", argv[1], argv[2]);
            }
            
            else if (WIFSIGNALED(wstatus))
            {
                printf("killed by signal %d\n", WTERMSIG(wstatus));
            }

        } while (!WIFEXITED(wstatus) && !WIFSIGNALED(wstatus));
        exit(EXIT_SUCCESS);
    }
}