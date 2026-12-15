#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <stdio.h>
#include <termios.h>

#define MAX_BUF 8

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

int getcmd(char *buf, int nbuf)
{
    write(2, "osh# ", 5);
    memset(buf, 0, nbuf);
    ssize_t r = read(0, buf, nbuf);
    if (r < 0)
        error_and_exit("read");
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

void runpipe(char *cmd1, char *cmd2){

    int pid, w, p[2];

    pipe(p);

    pid = fork();

    if (pid < 0)
    {

        perror("fork");
        exit(1);
    }

    if (pid == 0)
    {
        dup2(p[1], STDOUT_FILENO);
        close(p[0]);
        close(p[1]);
        execlp(cmd1, cmd1, (char *)NULL);

        perror(cmd1);

        exit(1);
    }

    pid = fork();

    if (pid < 0)
    {

        perror("fork");
        exit(1);
    }

    if (pid == 0)
    {

        dup2(p[0], STDIN_FILENO);
        close(p[1]);
        close(p[0]);
        execlp(cmd2, cmd2, (char *)NULL);

        perror(cmd2);

        exit(1);
    }
    close(p[1]);
    close(p[0]);
    w = waitpid(-1, NULL, 0);

    if (w < 0)
    {

        perror("waitpid");
        exit(1);
    }

    w = waitpid(-1, NULL, 0);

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

    while (getcmd(buf, sizeof(buf)) > 0)
    {

        if (strcmp(buf, "ei") == 0)
        {

            exit(0);
        }

        char *p = strchr(buf, '|');

        if (buf[0] == '\0')
            continue;

        if (p != NULL)
        {
            *p = '\0';
            runpipe(buf, p + 1);
        }

        else{

            runcmd(buf);
        }



    }

    exit(EXIT_SUCCESS);
}
