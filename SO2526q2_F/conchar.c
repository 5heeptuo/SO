#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <fcntl.h>

pthread_mutex_t mutex;
char c;
int cont = 0;

int fd, mida, paragraf, num;

void Usage()
{

    char msg[] = "./conchar 1 < NUM < 5 FILE c\n";

    write(1, msg, strlen(msg));

    exit(1);
}

void *func(void *arg)
{

    int n = 0;
    char a;

    int ret;

    int ini = *(int *)arg * paragraf;
    int fi = ini + paragraf;

    if (*(int *)arg == num - 1)
    {
        fi = mida;
    }

    while (ini < fi && (ret = pread(fd, &a, sizeof(char), ini)) > 0)
    {

        if (a == c)
        {

            n++;
        }

        ini++;
    }

    if (ret < 0)
    {

        perror("pread");
        exit(1);
    }
    pthread_mutex_lock(&mutex);
    cont += n;
    pthread_mutex_unlock(&mutex);
    return NULL;
}

int main(int argc, char *argv[])
{

    char buff[256];

    if (argc != 4)
    {

        Usage();
    }

    num = atoi(argv[1]);

    c = *argv[3];

    if (num <= 1 || num >= 5)
    {

        Usage();
    }

    pthread_t *pthreads;

    fd = open(argv[2], O_RDONLY);

    mida = lseek(fd, 0, SEEK_END);

    paragraf = mida / num;

    pthreads = malloc(num * sizeof(pthread_t));

    int *o;

    o = malloc(num * sizeof(int));

    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < num; i++)
    {
        o[i] = i;

        pthread_create(&pthreads[i], NULL, func, &o[i]);
    }

    for (int i = 0; i < num; i++)
    {

        pthread_join(pthreads[i], NULL);
    }

    pthread_mutex_unlock(&mutex);

    free(pthreads);
    free(o);

    sprintf(buff, "El carácter '%c' aparece %d veces en el fichero %s\n", c, cont, argv[2]);

    write(1, buff, strlen(buff));

    return 0;
}