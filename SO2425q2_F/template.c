#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <stdio.h>
#include <termios.h>

#define MAX_BUF 8

void Usage(char *arg){
    char buf[256];
    int len;

    len = sprintf(buf, "%s: parametres invalids\n%s: Usage: %s\n", arg, arg, arg);
    write(2, buf, len);
    exit(EXIT_FAILURE);
}

/* escriu missatge d'error i acaba */
void error_and_exit(const char* msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int getcmd(char *buf, int nbuf) {
    write(2, "osh# ", 5);
    memset(buf, 0, nbuf);
    ssize_t r = read(0, buf, nbuf);
    if (r < 0) error_and_exit("read");
    if (r) buf[r-1] = 0; // treure el \n
    tcflush(0, TCIFLUSH); // neteja el buffer d'entrada
    return r;
}

void runcmd(char* cmd) {
    /* TODO */
}

int main(int argc, char **argv) {
    char buf[MAX_BUF];

    if (argc != 1) Usage(argv[0]);

    /* TODO */

    exit(EXIT_SUCCESS);
}
