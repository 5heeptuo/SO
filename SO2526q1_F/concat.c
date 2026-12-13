#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/wait.h>

void Usage()
{

    char msg[] = "./concat dest fuente1 [fuente2 … fuenteN]\n";
    write(1, msg, strlen(msg));

    exit(1);
}

int main(int argc, char *argv[])
{

    if (argc < 3)
    {

        Usage();
    }

    int pid, fd;

    fd = open(argv[1], O_WRONLY | O_CREAT | O_APPEND, 0666);

    if (fd < 0)
    {

        perror("open");
        exit(1);
    }

    for (int i = 2; i < argc; i++)
    {

        pid = fork();

        if (pid < 0)
        {

            perror("fork");
            exit(1);
        }

        else if (pid == 0)
        {

            if (dup2(fd, STDOUT_FILENO) < 0)
            {

                perror("dup2");
                exit(1);
            }

            if (close(fd) < 0)
            {

                perror("close");
                exit(1);
            }

            execlp("cat", "cat", argv[i], (char *)NULL);

            perror("exclp");

            exit(1);
        }

        int w;

        w = waitpid(pid, NULL, 0);

        if (w < 0)
        {

            perror("waitpid");
            exit(1);
        }
    }

    if (close(fd) < 0)
    {

        perror("close");
        exit(1);
    }
    return 0;
}