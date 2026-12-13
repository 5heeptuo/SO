#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{

    int p[2];
    int pid, ret, num, fd, file;

    if(pipe(p) < 0){

        perror("pipe");
        exit(1);
    }

    if (mkfifo("ff", 0660) < 0)
    {
        if (errno != EEXIST)
        {
            perror("mkfifo");
            exit(1);
        }
    }

    pid = fork();

    if (pid < 0)
    {

        perror("fork 1");

        exit(1);
    }

    if (pid == 0)
    {

        close(p[0]);

        if (signal(SIGPIPE, SIG_IGN) < 0)
        {

            perror("signal");
            exit(1);
        }

        while (1)
        {

            num = rand() % 26 + 97;

            if (write(p[1], &num, sizeof(int)) < 0)
            {
                if (errno == EPIPE)
                {

                    close(p[1]);

                    exit(11);
                }
                perror("write");
                exit(1);
            }


        }
    }

    pid = fork();

    if (pid < 0)
    {

        perror("fork 2");

        exit(1);
    }

    if (pid == 0)
    {

        close(p[1]);

        alarm(1);

        if ((fd = open("ff", O_WRONLY)) < 0)
        {

            perror("open");
            exit(1);
        }


        dup2(p[0],0);
        dup2(fd, 1);

        close(fd);
        close(p[0]);

        execlp("./catbuf", "catbuf", "5", (char *)NULL);

        perror("EXECLP");
        exit(1);
    }

    pid = fork();

    if (pid < 0)
    {

        perror("fork 3");
        exit(1);
    }

    if (pid == 0)
    {

        close(p[0]);
        close(p[1]);

        fd = open("ff", O_RDONLY);

        char a;

        file = open(argv[1], O_WRONLY | O_CREAT | O_TRUNC, 0600);

        if (file == -1)
        {
            perror("open");
            exit(1);
        }

        while ((ret = read(fd, &num, sizeof(int))) > 0)
        {

            a = (char)num;

            write(file, &a, sizeof(char));
        }

        close(file);
        close(fd);
        exit(33);
    }

    close(p[0]);
    close(p[1]);

    int w, wstatus;
    for (int i = 0; i < 3; i++)
    {
        w = waitpid(-1, &wstatus, 0);
        if (w == -1)
        {
            perror("waitpid");
            exit(EXIT_FAILURE);
        }

        if (WIFEXITED(wstatus))
        {
            printf("Proceso %d ha terminado por exit con código %d\n", w, WEXITSTATUS(wstatus));
        }
        else if (WIFSIGNALED(wstatus))
        {
            printf("Proceso %d ha terminado por signal %d\n", w, WTERMSIG(wstatus));
        }
        else if (WIFSTOPPED(wstatus))
        {
            printf("stopped by signal %d\n", WSTOPSIG(wstatus));
        }
        else if (WIFCONTINUED(wstatus))
        {
            printf("continued\n");
        }
    }

    exit(EXIT_SUCCESS);
}