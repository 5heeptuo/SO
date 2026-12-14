#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <errno.h>
#include <sys/stat.h>
#include <signal.h>

int pids[2];
int w1 = 0;
int w2 = 0;
int n;

int win(int a, int b)
{
    if (a < 1 || a > 3 || b < 1 || b > 3)
        return -1;

    if (a == b)
        return 0;

    if ((a == 1 && b == 3) ||
        (a == 2 && b == 1) ||
        (a == 3 && b == 2))
        return 1;

    return 2;
}

void Usage()
{

    char msg[] = "USAGE: ./rps rondas jugadas nombre_pipe\n";
    write(1, msg, strlen(msg));

    exit(1);
}

void fill1(int sig)
{
    if (sig == SIGINT)
    {
    }

    if (sig == SIGUSR1)
    {

        n--;
    }

    if (sig == SIGUSR2)
    {

        w1++;

        n--;
    }

    if (sig == SIGALRM)
    {

        char buff[256];
        sprintf(buff, "Timeout! Guanyades pel fill %d: %d\n", pids[0], w1);

        write(1, buff, strlen(buff));

        exit(0);
    }
}

void fill2(int sig)
{
    if (sig == SIGALRM)
    {

        char buff[256];
        sprintf(buff, "Timeout! Guanyades pel fill %d: %d\n", pids[1], w2);

        write(1, buff, strlen(buff));

        exit(0);
    }
}

void pare(int sig)
{

    if (sig == SIGALRM)
    {
        char msg[] = "Timeout!\n";
        write(1, msg, strlen(msg));

        kill(pids[0], SIGALRM);
        kill(pids[1], SIGALRM);
    }
}

int main(int argc, char *argv[])
{

    if (argc != 4)
    {

        Usage();
    }

    int fd, fd2, pid, file;

    n = atoi(argv[1]);

    file = mkfifo(argv[3], 0666);

    if (file < 0)
    {

        if (errno == EEXIST)
        {

            char msg[] = "PIPE ja existeix\n";

            write(1, msg, strlen(msg));

            exit(1);
        }

        perror("mkfifo");
        exit(1);
    }

    fd = open(argv[3], O_RDWR, 0666);
    fd2 = open(argv[2], O_RDONLY, 0666);

    if (fd < 0 || fd2 < 0)
    {
        perror("open");
        exit(1);
    }

    struct sigaction sa;

    sigset_t mask;

    int mida = lseek(fd2, 0, SEEK_END);

    sigfillset(&mask);
    sigprocmask(SIG_BLOCK, &mask, NULL);
    pid = fork();
    pids[0] = pid;

    if (pid < 0)
    {

        perror("fork 1");
        exit(1);
    }

    if (pid == 0)
    {
        pids[0] = getpid();

        srand(getpid());

        sigfillset(&mask);

        sigprocmask(SIG_BLOCK, &mask, NULL);

        sa.sa_handler = &fill1;
        sa.sa_flags = 0;
        sigemptyset(&sa.sa_mask);

        if (sigaction(SIGINT, &sa, NULL) < 0)
        {

            perror("sigaction");
            exit(1);
        }

        if (sigaction(SIGUSR1, &sa, NULL) < 0)
        {

            perror("sigaction");
            exit(1);
        }

        if (sigaction(SIGUSR2, &sa, NULL) < 0)
        {

            perror("sigaction");

            exit(1);
        }

        if (sigaction(SIGALRM, &sa, NULL) < 0)
        {

            perror("sigaction");

            exit(1);
        }

        sigdelset(&mask, SIGUSR1);
        sigdelset(&mask, SIGUSR2);
        sigdelset(&mask, SIGINT);
        sigdelset(&mask, SIGALRM);

        int pos, sac;

        while (n > 0)
        {

            pos = rand() % (mida / sizeof(int));

            pread(fd2, &sac, sizeof(int), pos * sizeof(int));

            write(fd, &sac, sizeof(int));

            sigsuspend(&mask);
        }

        close(fd);
        close(fd2);

        exit(w1);
    }

    pid = fork();
    pids[1] = pid;

    if (pid < 0)
    {

        perror("fork 2");
        exit(1);
    }

    if (pid == 0)
    {
        srand(getpid());
        pids[1] = getpid();
        sigfillset(&mask);

        sigprocmask(SIG_BLOCK, &mask, NULL);

        sa.sa_handler = &fill2;
        sa.sa_flags = 0;
        sigemptyset(&mask);
        sa.sa_mask = mask;

        if (sigaction(SIGALRM, &sa, NULL) < 0)
        {

            perror("sigaction");
            exit(1);
        }

        sigdelset(&mask, SIGALRM);

        sigprocmask(SIG_SETMASK, &mask, NULL);

        int a, b, pos, r;

        while (n > 0)
        {

            read(fd, &a, sizeof(int));

            pos = rand() % (mida / sizeof(int));

            pread(fd2, &b, sizeof(int), pos * sizeof(int));

            r = win(a, b);

            if (r == 0)
            {

                kill(pids[0], SIGINT);
            }

            else if (r == 2)
            {

                kill(pids[0], SIGUSR1);

                w2++;

                n--;
            }

            else if (r == 1)
            {

                kill(pids[0], SIGUSR2);

                n--;
            }

            else if (r == -1)
            {

                perror("Error llegint jugades: codificades malament");
                kill(pids[0], SIGKILL);
                kill(pids[1], SIGKILL);
            }
        }

        close(fd);
        close(fd2);

        exit(w2);
    }

    sigfillset(&mask);

    sigprocmask(SIG_BLOCK, &mask, NULL);

    sa.sa_handler = &pare;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);

    if (sigaction(SIGALRM, &sa, NULL) < 0)
    {

        perror("sigaction");
        exit(1);
    }

    sigdelset(&mask, SIGALRM);
    sigprocmask(SIG_SETMASK, &mask, NULL);

    alarm(2);

    int w, wstatus;

    for (int i = 0; i < 2; i++)
    {
        w = waitpid(pids[i], &wstatus, WUNTRACED | WCONTINUED);
        if (w == -1)
        {
            perror("waitpid");
            exit(EXIT_FAILURE);
        }

        if (WIFEXITED(wstatus))
        {
            printf("Guanyades per fill %d: %d\n", w, WEXITSTATUS(wstatus));
        }
        else if (WIFSIGNALED(wstatus))
        {
            printf("El fill %d ha mort per signal Killed: %d\n", w, WTERMSIG(wstatus));
        }
    }

    close(fd);
    close(fd2);
    unlink(argv[3]);

    return 0;
}