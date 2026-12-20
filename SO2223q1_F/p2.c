#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>

char buffer[256];
int bool = 0;

void ee(char *msg, int n)
{

    perror(msg);
    exit(n);
}

void Usage()
{

    char msg[] = "Usage: ./p2 arg1 arg2.......\n";
    write(1, msg, strlen(msg));
    exit(1);
}

void handler(int sig)
{

    if (sig == SIGALRM)
    {

        bool = 1;
    }
}

int main(int argc, char *argv[])
{

    if (argc < 3)
        Usage();

    int n, pid, fd, num, *p, file;
    char *c;
    sigset_t mask;
    sigaddset(&mask, SIGUSR1);

    n = (argc - 1);

    for (int i = 1; i < n; i += 2)
    {
        if (mkfifo("MYPIPE", 0660) < 0 && errno != EEXIST)
            ee("mkfifo", 1);

        fd = open("MYPIPE", O_RDWR);

        if (fd < 0)
            ee("open", 1);
        pid = fork();

        if (pid < 0)
            ee("fork", 1);

        if (pid == 0)
        {

            if (sigprocmask(SIG_BLOCK, &mask, NULL) < 0)
                ee("sigprocmask", 1);

            dup2(fd, 10);
            close(fd);

            execlp("./p1", "p1", argv[i], argv[i + 1], (char *)NULL);

            ee("./p1", 1);
        }

        else
        {

            struct sigaction sa;

            sigemptyset(&mask);
            sigaddset(&mask, SIGALRM);
            if (sigprocmask(SIG_BLOCK, &mask, NULL) < 0)
                ee("sigprocmask", 1);

            sa.sa_handler = &handler;
            sa.sa_flags = 0;
            sigemptyset(&sa.sa_mask);

            if (sigaction(SIGALRM, &sa, NULL) < 0)
                ee("sigaction", 1);

            alarm(2);

            if (sigprocmask(SIG_UNBLOCK, &mask, NULL) < 0)
                ee("sigprocmask", 1);

            while (!bool)
            {
            }

            if (kill(pid, SIGUSR1) < 0)
                ee("kill", 1);

            sprintf(buffer, "salida-%d.dat", pid);
            file = open(buffer, O_CREAT | O_WRONLY | O_TRUNC, 0660);

            if (file < 0)
                ee("file", 1);

            if (strcmp(argv[i + 1], "i") == 0)
            {

                num = atoi(argv[i]);

                p = malloc(num * sizeof(int));

                if (p == NULL)
                    ee("malloc1", 1);

                for (int j = 0; j < num; j++)
                {
                    int aux;

                    read(fd, &aux, sizeof(int));

                    p[j] = aux;
                }

                write(file, p, num * sizeof(int));

                close(file);

                free(p);
            }

            else if (strcmp(argv[i + 1], "c") == 0)
            {

                num = atoi(argv[i]);

                c = malloc(num * sizeof(char));

                if (c == NULL)
                    ee("malloc2", 1);

                for (int j = 0; j < num; j++)
                {
                    char aux;

                    read(fd, &aux, sizeof(char));
                    c[j] = aux;
                }

                write(file, c, num * sizeof(char));

                close(file);

                free(c);
            }

            bool = 0;
            close(fd);
            unlink("MYPIPE");

            waitpid(pid, NULL, 0);
        }
    }
    
    sprintf(buffer, "Final del proceso principal\n");
    write(1, buffer, strlen(buffer));

    return 0;
}
