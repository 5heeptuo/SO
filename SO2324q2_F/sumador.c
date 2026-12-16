#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>
#include <signal.h>
#include <sys/wait.h>

char buf[256];

void ee(char *msg, int n)
{

    perror(msg);
    exit(n);
}

void alarma(int sig)
{
}

void Usage()
{

    char msg[] = "Error: ús: ./sumador <numero>\n";
    write(STDERR_FILENO, msg, strlen(msg));
    exit(1);
}

int main(int argc, char *argv[])
{

    if (argc != 2)
    {

        Usage();
    }

    int pid, p[2], aux, ret, *v, fd, w, wstatus;

    if (pipe(p) < 0)
        ee("pipe", 1);

    sigset_t mask;
    sigfillset(&mask);
    sigprocmask(SIG_BLOCK, &mask, NULL);

    pid = fork();

    if (pid < 0)
        ee("fork", 1);

    if (pid == 0)
    {

        close(p[0]);
        dup2(p[1], STDOUT_FILENO);
        close(p[1]);

        execlp("./initvector", "initvector", argv[1], (char *)NULL);

        ee("./initvector", 1);
    }

    if (mkfifo("MIPIPE", 0644) < 0 && errno != EEXIST)
        ee("mkfifo", 1);

    pid = fork();

    if (pid < 0)
        ee("fork", 1);

    if (pid == 0)
    {
        fd = open("MIPIPE", O_RDONLY);

        dup2(fd, STDIN_FILENO);
        close(fd);

        execlp("wc", "wc", "-l", (char *)NULL);

        ee("wc", 1);
    }

    ret = read(p[0], &aux, sizeof(int));

    if (ret < 0)
        ee("read", 1);

    v = malloc(2 * sizeof(int));

    if (v == NULL)
        ee("malloc", 1);

    sigemptyset(&mask);
    sigfillset(&mask);
    sigdelset(&mask, SIGALRM);

    struct sigaction sa;

    sa.sa_handler = &alarma;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);

    if (sigaction(SIGALRM, &sa, NULL) < 0)
        ee("sigaction", 1);

    char b1[16], b2[16];

    fd = open("MIPIPE", O_WRONLY);

    for (int i = 0; i < aux / 2; i++)
    {
        ret = read(p[0], v, 2 * sizeof(int));

        if (ret < 0)
            ee("read", 1);

        pid = fork();

        if (pid < 0)
            ee("fork", 1);

        if (pid == 0)
        {
            dup2(fd, STDOUT_FILENO);
            close(fd);

            sprintf(b1, "%d", v[0]);
            sprintf(b2, "%d", v[1]);

            execlp("expr", "expr", b1, "+", b2, (char *)NULL);

            ee("expr", 1);
        }

        w = waitpid(pid, &wstatus, 0);

        if (w == -1)
        {
            perror("waitpid");
            exit(EXIT_FAILURE);
        }

        if (WIFEXITED(wstatus))
        {

            sprintf(buf, "El procés %d ha finalitzat voluntàriament\n", w);
            write(STDERR_FILENO, buf, strlen(buf));
        }

        else if (WIFSIGNALED(wstatus))
        {
            sprintf(buf, "El procés %d ha finalitzat involuntàriament\n", w);
            write(STDERR_FILENO, buf, strlen(buf));
        }

        alarm(1);
        sigsuspend(&mask);
    }

    close(p[0]);
    close(fd);

    w = waitpid(-1, &wstatus, 0);
    if (w == -1)
    {
        perror("waitpid");
        exit(EXIT_FAILURE);
    }

    w = waitpid(-1, &wstatus, 0);
    if (w == -1)
    {
        perror("waitpid");
        exit(EXIT_FAILURE);
    }

    write(2, "El procés pare acaba\n", strlen("El procés pare acaba\n"));

    return 0;
}