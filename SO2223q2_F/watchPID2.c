#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <sys/wait.h>

void ee(char *msg, int n)
{

    perror(msg);
    exit(n);
}

void Usage()
{

    char msg[] = "Usage: ./watchPID interval count PID\n";
    write(1, msg, strlen(msg));
    exit(1);
}

void handler(int sig)
{
}

int main(int argc, char *argv[])
{

    if (argc != 3 && argc != 4)
        Usage();

    int interval, count, w, cpid;
    char buf[256];
    char buf2[256];

    interval = atoi(argv[1]);

    count = atoi(argv[2]);

    if (interval < 1 || interval > 5)
        Usage();
    if (count < 1 || count > 10)
        Usage();

    if (argc == 4)
    {

        sprintf(buf2, "%s", argv[3]);
    }

    else
    {

        sprintf(buf2, "%d", getpid());
    }

    sigset_t mask;
    sigaddset(&mask, SIGUSR1);
    sigaddset(&mask, SIGUSR2);

    if(sigprocmask(SIG_BLOCK, &mask, NULL) < 0) ee("sigprocmask", 1);

    sigfillset(&mask);
    if (sigprocmask(SIG_BLOCK, &mask, NULL) < 0)
        ee("sigprocmask", 1);
    struct sigaction sa;

    sa.sa_handler = handler;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);

    if (sigaction(SIGALRM, &sa, NULL) < 0)
        ee("sigaction", 1);

    for (int i = 0; i < count; i++)
    {

        cpid = fork();

        if (cpid < 0)
            ee("fork", 1);

        if (cpid == 0)
        {

            if (i != 0)
            {
                sigemptyset(&mask);
                sigfillset(&mask);
                sigdelset(&mask, SIGALRM);

                alarm(interval * i);

                sigsuspend(&mask);
            }

            sprintf(buf, "INDEX: %d, PID: %d\n", i, getpid());
            write(1, buf, strlen(buf));

            execlp("top", "top", "-b", "-n", "1", "-p", buf2, (char *)NULL);

            ee("top", 1);
        }

        else{

            if(i % 2)
        }
    }

    while ((w = waitpid(-1, NULL, 0)) > 0)
    {
    }

    if (w < 0 && errno != ECHILD)
        ee("waitpid", 1);
}