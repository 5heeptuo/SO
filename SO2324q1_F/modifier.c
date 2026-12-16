#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <fcntl.h>

void ee(char *msg, int n)
{

    perror(msg);
    exit(n);
}

void Usage()
{

    char msg[] = "Usage: ./modifier <file> num1 num2 num...\n";
    write(1, msg, strlen(msg));
    exit(1);
}

int main(int argc, char *argv[])
{

    if (argc < 3)
    {

        Usage();
    }

    int n, ret, file, a, file2, l;

    char buf[256];

    sprintf(buf, "%s.out", argv[1]);

    file = open(buf, O_RDONLY);

    if(file < 0) ee("open", 1);

    file2 = open(argv[1], O_RDWR);

    if(file2 < 0) ee("open", 1);

    for (int i = 2; i < argc; i++)
    {
        n = atoi(argv[i]);

        l = lseek(file, (n - 1)*sizeof(int), SEEK_SET);

        if(l < 0) ee("lseek", 1);

        ret = read(file, &a, sizeof(int));

        if(ret < 0) ee("read", 1);

        if(ret != sizeof(int)){

            sprintf(buf, "El salt de línia %d no està en el rang d'aquest fitxer\n", n);
            write(2, buf, strlen(buf));
        }

        else{

            l = lseek(file2, a, SEEK_SET);

            if(l < 0) ee("lseek", 1);

            write(file2, "-", sizeof(char));
        }

    }

    if(close(file2) < 0) ee("close", 1);
    if(close(file) < 0) ee("close", 1);

    return 0;
}