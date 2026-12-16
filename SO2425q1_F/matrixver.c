#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>
#include <string.h>
#include <sys/wait.h>

void ee(char msg[], int n){

    perror(msg);
    exit(n);
}

void Usage()
{

    char msg[] = "Usage: ./matrixver file nc\n";

    write(1, msg, strlen(msg));

    exit(1);
}

int main(int argc, char *argv[])
{

    if (argc != 3)
    {

        Usage();
    }

    int pid, n, p[2];

    n = atoi(argv[2]);

    if(n <= 0){

        Usage();
    }

    if(pipe(p) < 0) ee("pipe", 1);

    pid = fork();

    if (pid < 0) ee("fork", 1);

    if (pid == 0)
    {

        if (close(p[0]) < 0) ee("close", 1);

        if (dup2(p[1], STDOUT_FILENO) < 0) ee("dup2", 1);

        if (close(p[1]) < 0) ee("close", 1);

        execlp("cat", "cat", argv[1], (char *)NULL);

        ee("cat", 1);
    }

    pid = fork();

    if (pid < 0) ee("fork", 1);

    if(pid == 0){

        if(close(p[1]) < 0) ee("close", 1);

        if(dup2(p[0], STDIN_FILENO) < 0) ee("dup2", 1);

        if(close(p[0]) < 0) ee("close", 1);

        char buf[512];

        sprintf(buf, "-w%zu", n*sizeof(int));

        execlp("od", "od", "-t", "d4", buf, (char *)NULL);

        ee("od", 1); 
    }

    if(close(p[1]) < 0) ee("close", 1);
    if(close(p[0]) < 0) ee("close", 1);


    if(waitpid(-1, NULL, 0) < 0) ee("waitpid", 1);

    if(waitpid(-1, NULL, 0) < 0) ee("waitpid", 1);

    return 0;
}
