#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

char buffer[256];

void ee(char *msg, int n)
{

    perror(msg);
    exit(n);
}

void Usage()
{

    char msg[] = "Usage: ./p1 arg1 arg2\n";
    write(1, msg, strlen(msg));
    exit(1);
}

void handler(int sig)
{
}

int main(int argc, char *argv[])
{

    if (argc != 2 && argc != 3)
    {

        Usage();
    }

    char c;

    if (argc == 3 && strcmp(argv[2], "c") != 0 && strcmp(argv[2], "i") != 0)
        Usage();

    int n;

    sigset_t mask;
    // struct sigaction sa;
    n = atoi(argv[1]);

    if (argc == 2)
    {

        if (strcmp(argv[0], "./p1-char") == 0)
            c = 'c';

        else if (strcmp(argv[0], "./p1-integer") == 0)
            c = 'i';

        else
        {

            Usage();
        }
    }

    if (signal(SIGUSR1, handler) < 0)
        ee("signal", 1);

    sigfillset(&mask);
    sigdelset(&mask, SIGUSR1);
    sigsuspend(&mask);

    sprintf(buffer, "El proceso %d comienza\n", getpid());
    write(1, buffer, strlen(buffer));

    if (c == 'c')
    {
        for (int i = 0; i < n; i++)
        {
            char b = i;

            if (write(10, &b, sizeof(char)) < 0)
                ee("write1", 1);
        }
    }

    else
    {
        for (int i = 0; i < n; i++)
        {
            if (write(10, &i, sizeof(int)) < 0)
                ee("write2", 1);
        }
    }

    sprintf(buffer, "El proceso %d ha terminado\n", getpid());
    write(1, buffer, strlen(buffer));
}