#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <sys/wait.h>

int fills = 0;
char buffer[256];
int *pids, count;

typedef struct
{
    int status;
    int valor;
} Info;

Info *res;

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
    int w, wstatus, i;

    if (sig == SIGCHLD)
    {

        while ((w = waitpid(-1, &wstatus, WNOHANG)) > 0)
        {
            i = 0;

            while (i < count && w != pids[i])
            {
                i++;
            }

            if (WIFEXITED(wstatus))
            {
                res[i].status = 0;
                res[i].valor = WEXITSTATUS(wstatus);
            }

            else if (WIFSIGNALED(wstatus))
            {
                res[i].status = 1;
                res[i].valor = WTERMSIG(wstatus);
            }

            fills--;
        }
    }
}

int main(int argc, char *argv[])
{

    if (argc != 3 && argc != 4)
        Usage();

    int interval, cpid;
    char buf[256];
    char buf2[256];

    interval = atoi(argv[1]);

    count = atoi(argv[2]);

    pids = malloc(count * sizeof(pid_t));

    if(pids == NULL) ee("malloc", 1);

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

    fills = count;

    sigset_t mask;

    sigfillset(&mask);

    if (sigprocmask(SIG_BLOCK, &mask, NULL) < 0)
        ee("sigprocmask", 1);

    struct sigaction sa;

    sa.sa_handler = handler;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);

    if (sigaction(SIGALRM, &sa, NULL) < 0)
        ee("sigaction", 1);

    if (sigaction(SIGCHLD, &sa, NULL) < 0)
        ee("sigaction", 1);

    //-------------block tot signal-------------

    for (int i = 0; i < count; i++)
    {

        cpid = fork();

        pids[i] = cpid;

        if (cpid < 0)
            ee("fork", 1);

        if (cpid == 0)
        {
            sa.sa_handler = handler;
            sa.sa_flags = 0;
            sigemptyset(&sa.sa_mask);

            if (sigaction(SIGUSR1, &sa, NULL) < 0)
                ee("sigaction", 1);

            if (i == 0)
            {
                sigfillset(&mask);
                sigdelset(&mask, SIGUSR1);
                sigdelset(&mask, SIGUSR2);

                sigsuspend(&mask);
            }

            else
            {
                sigfillset(&mask);
                sigdelset(&mask, SIGUSR1);
                sigdelset(&mask, SIGUSR2);

                sigsuspend(&mask);

                sigdelset(&mask, SIGALRM);
                sigaddset(&mask, SIGUSR1);
                sigaddset(&mask, SIGUSR2);

                alarm(interval * i);

                sigsuspend(&mask);
            }

            sprintf(buf, "INDEX: %d, PID: %d\n", i, getpid());
            write(1, buf, strlen(buf));

            execlp("top", "top", "-b", "-n", "1", "-p", buf2, (char *)NULL);

            ee("top", 1);
        }
    }

    for (int i = 0; i < count; i++)
    {

        if (i % 2 == 0)
        {

            if (kill(pids[i], SIGUSR2) < 0)
                ee("kill", 1);
        }

        else
        {

            if (kill(pids[i], SIGUSR1) < 0)
                ee("kill", 1);
        }
    }

    sigemptyset(&mask);

    sigaddset(&mask, SIGCHLD);
    res = sbrk(count * sizeof(Info));

    if(res == (void *)-1) ee("sbrk", 1);

    if (sigprocmask(SIG_UNBLOCK, &mask, NULL) < 0)
        ee("sigprocmask", 1);

    while (fills > 0)
        ;

    write(1, "SUMMARY\n", 8);

    for (int i = 0; i < count; i++)
    {

        if (res[i].status == 0)
        {

            sprintf(buffer, "El proceso con índice %d y PID %d ha acabado por exit con código %d\n", i, pids[i], res[i].valor);
            write(1, buffer, strlen(buffer));
        }

        else
        {

            sprintf(buffer, "El proceso con índice %d y PID %d ha acabado por signal %d\n", i, pids[i], res[i].valor);
            write(1, buffer, strlen(buffer));
        }
    }

    free(pids);

    if(sbrk(-(count * sizeof(Info))) < 0) ee("sbrk en alliberar", 1);

    return 0;

}