#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/wait.h>
#include <signal.h>

int permis1 = 0;
int permis2 = 0;
char pdd[256];
int pids[2];
int rank = 0;

void ee(char msg[], int n)
{
    perror(msg);
    exit(n);
}

void Usage()
{

    char msg[] = "Usage: ./matrixcomp file\n";

    write(1, msg, strlen(msg));

    exit(1);
}

void fill(int sig)
{

    if (sig == SIGUSR1)
    {
        permis1 = 1;
    }

    if (sig == SIGUSR2)
    {
        permis2 = 1;
    }
}

void pare_fill1(int sig)
{

    if (sig == SIGUSR1)
    {

        if (kill(pids[0], SIGUSR1) < 0)
            ee("kill", 1);
    }
}

void pare_fill2(int sig)
{

    if (sig == SIGUSR2)
    {

        if (kill(pids[1], SIGUSR2) < 0)
            ee("kill", 1);
    }
}

void pare(int sig)
{
}

int main(int argc, char *argv[])
{

    if (argc != 2)
    {
        Usage();
    }

    int pid, num;

    sigset_t mask;
    sigemptyset(&mask);
    sigaddset(&mask, SIGUSR1);
    sigaddset(&mask, SIGUSR2);

    if (sigprocmask(SIG_BLOCK, &mask, NULL) < 0)
        ee("sigprokmask", 1);

    struct sigaction sa;

    sa.sa_handler = &pare_fill1;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);
    sigaddset(&sa.sa_mask, SIGUSR1);
    sigaddset(&sa.sa_mask, SIGUSR2);

    if (sigaction(SIGUSR1, &sa, NULL) < 0)
        ee("sigaction", 1);

    sa.sa_handler = &pare_fill2;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);
    sigaddset(&sa.sa_mask, SIGUSR1);
    sigaddset(&sa.sa_mask, SIGUSR2);

    if (sigaction(SIGUSR2, &sa, NULL) < 0)
        ee("sigaction", 1);

    sa.sa_handler = &pare;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);

    if (sigaction(SIGALRM, &sa, NULL) < 0)
        ee("sigaction", 1);

    if (sigaction(SIGCHLD, &sa, NULL) < 0)
        ee("sigaction", 1);

    sigemptyset(&mask);
    sigaddset(&mask, SIGUSR1);
    sigaddset(&mask, SIGUSR2);
    sigaddset(&mask, SIGALRM);
    sigaddset(&mask, SIGCHLD);

    if (sigprocmask(SIG_BLOCK, &mask, NULL) < 0)
        ee("sigprocmask", 1);

    pid = fork();

    pids[0] = pid;

    if (pid < 0)
        ee("fork", 1);

    if (pid == 0)
    {

        sa.sa_handler = &fill;
        sa.sa_flags = 0;
        sigemptyset(&sa.sa_mask);

        if (sigaction(SIGUSR1, &sa, NULL) < 0)
            ee("sigaction", 1);

        off_t ofset = 0;
        int res1 = 0;

        sigprocmask(SIG_UNBLOCK, &mask, NULL);
        int file = open(argv[1], O_RDONLY);

        if (file < 0)
            ee("open", 1);

        for (int i = 0; i < 5; i++)
        {
            if (kill(getppid(), SIGUSR1) < 0)
                ee("kill", 1);

            while (!permis1)
                ;

            if (lseek(file, ofset, SEEK_SET) < 0)
                ee("lseek", 1);

            if (read(file, &num, sizeof(int)) != sizeof(int))
                ee("read", 1);

            res1 += num;

            ofset += 6 * sizeof(int);

            permis1 = 0;
        }
        close(file);
        if (kill(getppid(), SIGALRM) < 0)
            ee("kill", 1);
        exit(res1);
    }

    pid = fork();
    pids[1] = pid;

    if (pid < 0)
        ee("fork", 1);

    if (pid == 0)
    {

        sa.sa_handler = &fill;
        sa.sa_flags = 0;
        sigemptyset(&sa.sa_mask);

        if (sigaction(SIGUSR2, &sa, NULL) < 0)
            ee("sigaction", 1);

        off_t ofset = 20 * sizeof(int);
        int res2 = 0;

        int file = open(argv[1], O_RDONLY);

        if (file < 0)
            ee("open", 1);

        sigprocmask(SIG_UNBLOCK, &mask, NULL);

        for (int i = 0; i < 5; i++)
        {
            if (kill(getppid(), SIGUSR2) < 0)
                ee("kill", 1);

            while (!permis2)
                ;

            if (lseek(file, ofset, SEEK_SET) < 0)
                ee("lseek", 1);

            if (read(file, &num, sizeof(int)) != sizeof(int))
                ee("read", 1);

            res2 += num;

            ofset -= 4 * sizeof(int);

            permis2 = 0;
        }
        
        close(file);

        if (kill(getppid(), SIGALRM) < 0)
            ee("kill", 1);

        exit(res2);
    }

    sigemptyset(&mask);

    sigfillset(&mask);

    sigdelset(&mask, SIGUSR1);
    sigdelset(&mask, SIGUSR2);
    sigdelset(&mask, SIGALRM);
    sigdelset(&mask, SIGCHLD);

    int w, wstatus;

    while (rank < 2)
    {
        w = waitpid(-1, &wstatus, WNOHANG);

        if (w < 0)
            ee("waitpid", 1);

        if (w == 0)
        {
            sigsuspend(&mask);
        }
        else
        {
            if (WIFEXITED(wstatus))
            {
                if (rank == 0)
                {
                    printf("First: PID %d with sum = %d\n",
                           w, WEXITSTATUS(wstatus));
                }
                else
                {
                    printf("Second: PID %d with sum = %d\n",
                           w, WEXITSTATUS(wstatus));
                }
            }

            rank++;
        }
    }

    return 0;
}