#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>

char buff[256];
int count = 0;

void Usage()
{

    sprintf(buff, "./contain <file1> <file2>...<file(n)> <cadena>\n");
    write(1, buff, strlen(buff));
    exit(1);
}

void jandler(int signal)
{

    if (signal == SIGUSR1)
    {
        count++;
    }

    else if (signal == SIGUSR2)
    {
    }
}

int main(int argc, char *argv[])
{
    int wstatus;
    pid_t cpid, w;
    
    sigset_t mask;

    struct sigaction sa;

    if (argc < 3)
        Usage();

    sigfillset(&mask);
    sigprocmask(SIG_BLOCK, &mask, NULL);

    sa.sa_flags = 0;
    sa.sa_handler = &jandler;
    sigfillset(&sa.sa_mask);

    if(sigaction(SIGUSR1, &sa, NULL)<0){
        perror("sigaction");
        exit(1);
    }

    if(sigaction(SIGUSR2, &sa, NULL)<0){
        perror("sigaction");
        exit(1);
    }

    for (int i = 1; i < argc - 1; i++)
    {

        cpid = fork();
        if (cpid == -1)
        {
            perror("fork");
            exit(EXIT_FAILURE);
        }

        if (cpid == 0)
        {

            cpid = fork();

            if (cpid == -1)
            {
                perror("fork");
                exit(EXIT_FAILURE);
            }

            if (cpid == 0)
            {

                execlp("./contains", "contains", argv[i], argv[argc - 1], (char *)NULL);

                perror("exclp");

                exit(1);
            }

            else
            {
                do
                {
                    w = waitpid(-1, &wstatus, 0);
                    if (w == -1)
                    {
                        perror("waitpid");
                        exit(EXIT_FAILURE);
                    }

                    if (WIFEXITED(wstatus))
                    {
                        if (WEXITSTATUS(wstatus))
                        {

                            if (kill(getppid(), SIGUSR1) < 0)
                            {

                                perror("kill");

                                exit(1);
                            }
                        }

                        else
                        {

                            if (kill(getppid(), SIGUSR1) < 0)
                            {

                                perror("kill");

                                exit(1);
                            }
                        }
                    }

                    else if (WIFSIGNALED(wstatus))
                    {
                        printf("killed by signal %d\n", WTERMSIG(wstatus));
                    }

                } while (!WIFEXITED(wstatus) && !WIFSIGNALED(wstatus));
                
            }
            
            exit(0);
        }

        else
        {
            sigdelset(&mask, SIGUSR1);
            sigdelset(&mask, SIGUSR2);

            sigsuspend(&mask);

            w = waitpid(-1, &wstatus, WNOHANG);

            if (w == -1)
            {
                perror("waitpid");
                exit(EXIT_FAILURE);
            }
        }
    }

    printf("Contienen: %d\n",count);
    return 0;
}