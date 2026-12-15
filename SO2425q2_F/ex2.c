#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <stdio.h>
#include <termios.h>
#include <signal.h>

#define MAX_BUF 8

int bool = 1;

void Usage(char *arg)
{
    char buf[256];
    int len;

    len = sprintf(buf, "%s: parametres invalids\n%s: Usage: %s\n", arg, arg, arg);
    write(2, buf, len);
    exit(EXIT_FAILURE);
}

/* escriu missatge d'error i acaba */
void error_and_exit(const char *msg)
{
    perror(msg);
    exit(EXIT_FAILURE);
}

void tractar(int sig){

    if(sig == SIGINT){

        char msg[] = "prompt interrumpido\n";
        write(1, msg, strlen(msg));

    }
}

int getcmd(char *buf, int nbuf)
{
    write(2, "osh# ", 5);
    memset(buf, 0, nbuf);
    ssize_t r = read(0, buf, nbuf);
    if (r < 0){
        if (errno == EINTR)
            return -1;
        error_and_exit("read");
    }
    if (r)
        buf[r - 1] = 0;   // treure el \n
    tcflush(0, TCIFLUSH); // neteja el buffer d'entrada
    return r;
}

void runcmd(char *cmd)
{

    int pid, w;

    pid = fork();

    if (pid < 0)
    {

        perror("fork");
        exit(1);
    }

    if (pid == 0)
    {

        execlp(cmd, cmd, (char *)NULL);

        perror("exclp");

        exit(1);
    }

    w = waitpid(pid, NULL, 0);

    if (w < 0)
    {

        perror("waitpid");
        exit(1);
    }
}

int main(int argc, char **argv)
{
    char buf[MAX_BUF];

    if (argc != 1)
        Usage(argv[0]);

    sigset_t mask;

    sigaddset(&mask, SIGINT);
    sigprocmask(SIG_BLOCK, &mask, NULL);

    struct sigaction sa;
    sa.sa_handler = &tractar;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);

    if(sigaction(SIGINT, &sa, NULL) < 0){

        perror("sigaction");
        exit(1);
    }

    sigdelset(&mask, SIGINT);

    sigprocmask(SIG_SETMASK, &mask, NULL);

    while (getcmd(buf, sizeof(buf)) != 0)
    {
        if (strcmp(buf, "ei") == 0)
        {

            exit(0);
        }

        if (buf[0] == '\0')
            continue;

        runcmd(buf);
    }

    exit(EXIT_SUCCESS);
}
