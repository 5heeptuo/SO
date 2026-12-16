#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/stat.h>

void ee(char *msg, int n)
{

    perror(msg);
    exit(n);
}

void Usage()
{

    char msg[] = "Usage: ./multiparser <file1> <file2> <file3> <file4>...\n";
    write(1, msg, strlen(msg));
    exit(1);
}

void tratar(int sig)
{
}

int main(int argc, char *argv[])
{

    if (argc < 2)
        Usage();

    int pid, n, w, p[2], file, ff;
    char buf[256];
    sigset_t mask;

    n = argc - 1;

    pipe(p);

    struct sigaction sa;
    sa.sa_handler = &tratar;
    sa.sa_flags = 0;
    sigfillset(&sa.sa_mask);

    if (sigaction(SIGALRM, &sa, NULL) < 0)
        ee("sigaction", 1);

    ff = mkfifo("ff", 0666);

    if (ff < 0)
        ee("mkfifo", 1);
        
    for (int i = 1; i <= n; i++)
    {

        pid = fork();

        if (pid < 0)
            ee("fork", 1);

        if (pid == 0)
        {
            open("ff", O_RDONLY);

            sprintf(buf, "Proces child %d despertat\n", i);
            write(1, buf, strlen(buf));

            sprintf(buf, "%s.out", argv[i]);

            file = open(buf, O_CREAT | O_WRONLY, 0640);

            dup2(file, STDOUT_FILENO);
            close(p[1]);
            dup2(p[0], STDIN_FILENO);
            close(p[0]);

            close(file);

            execlp("./parser", "parser", argv[i], (char *)NULL);

            ee("./parser", 1);
        }

        sigemptyset(&mask);
        sigfillset(&mask);
        sigdelset(&mask, SIGALRM);

        alarm(1);
        sigsuspend(&mask);

        sprintf(buf, "Proces principal despertant proces child %d\n", i);
        write(1, buf, strlen(buf));

        file = open("ff", O_WRONLY);

        close(file);

        w = waitpid(pid, NULL, 0);

        if (w < 0)
            ee("waitpid", 1);
    }

    close(p[1]);
    close(p[0]);

    sprintf(buf, "Final del proces principal\n");
    write(1, buf, strlen(buf));

    return 0;
}