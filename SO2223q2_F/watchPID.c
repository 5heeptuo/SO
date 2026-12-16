#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

void ee(char *msg, int n)
{

    perror(msg);
    exit(n);
}

void Usage()
{

    char msg[] = "Usage: ./watchPID interval count PID\n";
    write(1, msg, strlen(msg));
    exit(1);
}

int main(int argc, char *argv[]){

    if(argc != 4 ) Usage();

    int n, m, pid;

    n = atoi(argv[1]);

    m = atoi(argv[2]);

    pid = atoi(argv[3]);

    



}