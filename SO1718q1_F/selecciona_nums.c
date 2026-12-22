#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

void Usage()
{

    char *msg = "Usage: ./selecciona_nums file file\n";
    write(1, msg, strlen(msg));
    exit(1);
}

void ee(char *msg, int n)
{
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[])
{

    if (argc != 3)
        Usage();

    int file1, file2, ret, v[2], first;
    char buffer[256];

    first = 1;

    file1 = open(argv[1], O_RDONLY);

    if (file1 < 0)
        ee("open file 1", 1);

    file2 = open(argv[2], O_RDONLY);

    if (file2 < 0)
        ee("open file 2", 1);

    off_t size;

    size = lseek(file1, 0, SEEK_END);

    if (size < 0)
        ee("lseek", 1);

    size = size / sizeof(int);

    while ((ret = read(file2, &v, 2 * sizeof(int))) > 0)
    {

        int a, b, aux;

        a = v[0];
        b = v[1];

        if (a < 0 || b < 0 || a >= size || b > size - a)
        {

            sprintf(buffer, "Error: par incorrecto (%d,%d)\n", a, b);

            write(2, buffer, strlen(buffer));

            continue;
        }

        if (lseek(file1, a * sizeof(int), SEEK_SET) < 0)
            continue;

        for (int i = 0; i < b; i++)
        {

            ret = read(file1, &aux, sizeof(int));

            if (ret < 0)
                ee("read", 1);

            if (ret != sizeof(int))
            {

                char msg[] = "\nError: lectura incompleta\n";
                write(2, msg, strlen(msg));
                break;
            }

            if (first)
            {

                sprintf(buffer, "%d", aux);
                first = 0;
            }

            else
            {

                sprintf(buffer, " %d", aux);
            }

            ret = write(1, buffer, strlen(buffer));

            if (ret < 0)
                ee("write", 1);
        }
    }

    ret = write(1, "\n", 1);

    if (ret < 0)
        ee("write", 1);

    if (ret < 0 && errno != EINTR)
        ee("read", 1);

    if (close(file1) < 0)
        ee("close file 1", 1);
    if (close(file2) < 0)
        ee("close file 2", 1);

    return 0;
}