#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <stdio.h>
#include <termios.h>
#include <fcntl.h>
#include <sys/stat.h>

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

    int status;
    w = waitpid(pid, &status, 0);

    if (w < 0)
    {

        perror("waitpid");
        exit(1);
    }
}

int main(int argc, char **argv)
{
    char buf[MAX_BUF];
    char (*adress)[MAX_BUF] = NULL;
    char (*p)[MAX_BUF];
    int n = 0;
    int fd;

    if (argc != 1)
        Usage(argv[0]);

    if ((fd = open(".osh_historic", O_RDWR | O_CREAT, 0644)) < 0)
    {

        perror("open");
        exit(1);
    }

    int r;

    int j = 0;
    char c;

    while ((r = read(fd, &c, 1)) > 0)
    {
        if (c == '\n')
        {
            buf[j] = '\0';

            p = realloc(adress, (n + 1) * sizeof(buf));

            if (p == NULL)
                error_and_exit("realloc");

            adress = p;
            strcpy(adress[n++], buf);

            j = 0;
        }
        else if (j < MAX_BUF - 1)
        {
            buf[j++] = c;
        }
    }

    if (r < 0)
        error_and_exit("read");

    while (getcmd(buf, sizeof(buf)) > 0)
    {

        if (strcmp(buf, "ei") == 0)
        {
            lseek(fd, 0, SEEK_SET);

            if (ftruncate(fd, 0) < 0)
                error_and_exit("ftruncate");

            for (int i = 0; i < n; i++)
            {
                write(fd, adress[i], strlen(adress[i]));
                write(fd, "\n", 1);
            }
            break;
        }

        if (buf[0] == '\0')
            continue;

        if (strcmp(buf, "hi") == 0)
        {

            int start = 0;

            if (n > 8)
                start = n - 8;

            for (int i = start; i < n; i++)
            {
                write(1, adress[i], strlen(adress[i]));
                write(1, "\n", 1);
            }
        }

        else
        {

            p = realloc(adress, (n + 1) * sizeof(buf));

            if (p == NULL)
                error_and_exit("realloc");

            adress = p;

            strcpy(adress[n++], buf);
        }
    }

    free(adress);
    close(fd);

    exit(EXIT_SUCCESS);
}
