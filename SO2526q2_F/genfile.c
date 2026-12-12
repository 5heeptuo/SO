#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{

    int fd[2], pid, status, num, fifo, file, ret;
    char c;
    char buffer[128];

    if (argc != 2)
    {

        char msg[] = "Usage: ./catbuf <N> 4 <= N <= 8\n";

        write(1, msg, strlen(msg));
        exit(1);
    }

    // umask(0);

    if (pipe(fd) < 0)
    {

        perror("pipe");
        exit(1);
    }

    if (mkfifo("ff", O_RDONLY | O_WRONLY))
    {

        if (errno != EEXIST)
        {

            perror("mkfifo");
            exit(1);
        }
    }

    struct stat st;

    if (stat("ff", &st) < 0 || !S_ISFIFO(st.st_mode))
    {

        write(1, "Invalid FIFO\n", strlen("Invalid FIFO\n"));
        exit(1);
    }

    pid = fork();

    if (pid < 0)
    {

        perror("fork 1");

        exit(1);
    }

    if (pid == 0)
    {

        close(fd[0]);

        signal(SIGPIPE, SIG_IGN);

        while (1)
        {

            num = rand() % 26 + 97;

            if (write(fd[1], &num, sizeof(int)) < 0)
            {

                if (errno == EPIPE)
                {

                    close(fd[1]);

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

        close(fd[1]);

        signal(SIGALRM, SIG_DFL);

        alarm(1);

        if (dup2(fd[0], 0) < 0)
        {

            perror("dup2");
            exit(1);
        }

        close(fd[0]);

        fifo = open("ff", O_WRONLY);

        if (fifo < 0)
        {

            perror("open fifo");
            exit(1);
        }

        if (dup2(fifo, 1) < 0)
        {

            perror("dup2 fifo");
            exit(1);
        }

        close(fifo);

        execlp("./catbuf", "catbuf", "5", (char *)NULL);

        perror("execlp");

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

        close(fd[0]);
        close(fd[1]);

        fifo = open("ff", O_RDONLY);

        if (fifo < 0)
        {

            perror("open fifo");
            exit(1);
        }

        file = open(argv[1], O_WRONLY | O_CREAT | O_TRUNC, 0600);

        if (file < 0)
        {

            perror("open file");
            exit(1);
        }

        while ((ret = read(fifo, &num, sizeof(int))) > 0)
        {

            if (ret != sizeof(int))
            {

                write(1, "Error integer\n", strlen("Error integer\n"));
                exit(1);
            }

            c = (char)num;

            if (write(file, &c, sizeof(char)) != sizeof(char))
            {

                perror("write");

                exit(1);
            }
        }

        if (ret < 0)
        {

            perror("read");
            exit(1);
        }

        close(fifo);
        close(file);

        exit(33);
    }

    close(fd[0]);
    close(fd[1]);

    for (int i = 0; i < 3; i++)
    {

        pid = waitpid(-1, &status, 0);

        if (pid < 0)
        {

            perror("waitpid");
            exit(1);
        }

        if (WIFEXITED(status))
        {

            // WEXITSTATUS(status)：获取退出码
            // 例如第一个子进程返回11
            // 第三个子进程返回33
            sprintf(buffer, "proceso %d acabado con exito con codigo %d\n", pid, WEXITSTATUS(status));

            // 将信息输出到屏幕
            write(1, buffer, strlen(buffer));
        }

        else if (WIFSIGNALED(status))
        {

            // WTERMSIG(status)：获取导致进程结束的信号编号
            // 例如第二个子进程因为SIGALRM(14)结束
            sprintf(buffer, "proceso %d acabado por signal %d\n", pid, WTERMSIG(status));

            // 将信息输出到屏幕
            write(1, buffer, strlen(buffer));
        }
    }

    return 0;
}