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

    char msg[] = "Usage: ./parser <file> or void\n";
    write(1, msg, strlen(msg));
    exit(1);
}

int main(int argc, char *argv[])
{

    if (argc > 2)
    {

        Usage();
    }

    int file, ret, *p, *p1, i;
    p1 = NULL;
    char c;
    off_t pos = 0;
    char buf[256];

    i = 0;
    file = 0;

    if (argc == 2)
    {

        file = open(argv[1], O_RDONLY);
    }

    if (file < 0)
        ee("open", 1);

    while ((ret = read(file, &c, sizeof(char))) > 0)
    {
        if (c == '\n')
        {

            p = realloc(p1, (i + 1) * sizeof(int));

            if (p == NULL)
                ee("realloc", 1);

            p1 = p;

            p[i++] = pos;
        }

        pos += sizeof(char);
    }

    if (ret < 0)
    {

        if (errno != EINTR)
        {

            ee("read", 1);
        }
    }

    write(4, p, i*sizeof(int));

    sprintf(buf, "El text te %d salts de línia i shan utilitzat %lu Bytes del heap\n", i, i*sizeof(int));
    write(2, buf, strlen(buf));

    if(argc == 2) close(file);

    free(p1);

    return 0;
}