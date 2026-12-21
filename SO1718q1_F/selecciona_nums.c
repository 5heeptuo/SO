#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <sys/wait.h>

void Usage(){

    char *msg = "Usage: ./selecciona_nums file file\n";
    write(1, msg, strlen(msg));
    exit(1);

}

void ee(char *msg, int n)
{
    perror(msg);
    exit(1);
}


int main(int argc, char *argv[]){

    if(argc != 3) Usage();

    
}