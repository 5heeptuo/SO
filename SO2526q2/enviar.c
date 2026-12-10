#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>

char buff[256];

void Usage()
{

    sprintf(buff, "./enviar <PID> <msg>\n");
    write(1, buff, strlen(buff));
    exit(1);
}

void tracta(int sig)
{
}

int main(int argc, char *argv[])
{

    if (argc != 3)
        Usage();

    char *c = argv[2];

    int pid;

    pid = atoi(argv[1]);

    sigset_t mask;
    struct sigaction sa;

    sigfillset(&mask);
    sigprocmask(SIG_BLOCK, &mask, NULL);

    sa.sa_handler = &tracta;
    sa.sa_flags = 0;
    sigfillset(&sa.sa_mask);

    if (sigaction(SIGALRM, &sa, NULL) < 0)
    {

        perror("sigaction");
        exit(1);
    }

    while (*c != '\0')
    {
        char byte = *c;

        for (int i = 0; i < 8; i++)
        {

            if (byte & 0x80)
            {

                if (kill(pid, SIGUSR2) < 0)
                {

                    perror("kill");

                    exit(1);
                }
            }

            else
            {

                if (kill(pid, SIGUSR1) < 0)
                {

                    perror("kill");

                    exit(1);
                }
            }

            byte = byte << 1;
            sigdelset(&mask, SIGALRM);
            alarm(1);
            sigsuspend(&mask);
        }



        if (kill(pid, SIGALRM) < 0)
        {

            perror("kill");

            exit(1);
        }

        c++;        
        
        alarm(1);
        sigsuspend(&mask);
    }

    if (kill(pid, SIGINT) < 0)
    {

        perror("kill");

        exit(1);
    }

    return 0;
}