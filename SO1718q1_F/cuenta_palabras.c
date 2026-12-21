#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <sys/wait.h>

void Usage(){

    char *msg = "Usage: ./cuanta_palabras arg1\n";
    write(1, msg, strlen(msg));
    exit(1);

}

void ee(char *msg, int n)
{
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]){


    if(argc != 2) Usage();

    int pid, p[2], ret, count;
    char c;
    count = 0;
    if(pipe(p) < 0) ee("pipe", 1);

    pid = fork();

    if(pid < 0) ee("fork", 1);

    if(pid == 0){

        close(p[0]);
        dup2(p[1], STDOUT_FILENO);
        close(p[1]);

        execlp("./iniciales_v2", "iniciales_v2", argv[1], (char *)NULL);

        ee("./iniciales_v2", 1);
    }

    close(p[1]);

    while((ret = read(p[0], &c, sizeof(char))) > 0){

        count++;

    }

    if(ret < 0 && errno != EINTR){

        ee("read", 1);
    }
    
    close(p[0]);

    if(waitpid(pid, NULL, 0) < 0) ee("waitpid", 1);

    printf("%d\n", count);

    return 0;

}