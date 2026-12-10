#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>

int main(int argc, char *argv[])
{

    int n, size, *adress, ret;

    if (argc != 2)
    {

        char msg[] = "Usage: ./catbuf <N> 4 <= N <= 8\n";

        write(1, msg, strlen(msg));
        exit(1);
    }

    n = atoi(argv[1]);

    if (n < 4 || n > 8)
    {

        char msg[] = "Usage: ./catbuf <N> 4 <= N <= 8\n";

        write(1, msg, strlen(msg));
        exit(1);
    }

    size = n * sizeof(int);

    /*Memoria dinamica Anonim Privat R W*/

    adress = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);

    if (adress == MAP_FAILED)
    {

        perror("mmap");
        exit(1);
    }

    /*ret retorna els B llegit de read ret > 0 succes ret = 0 end of the file ret = -1 failed*/

    while ((ret = read(0, adress, size)) > 0)
    {

        if (write(1, adress, ret) != ret)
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

    if (munmap(adress, size) < 0)
    {
        perror("munmap");
        exit(1);
    }

    return 0;
}