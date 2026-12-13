#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/mman.h>

void Usage()
{

    char msg[] = "./gen_moves num_jugadas fichero_jugadas\n";
    write(1, msg, strlen(msg));

    exit(1);
}

int main(int argc, char *argv[]){

    if(argc != 3){

        Usage();
    }

    int n, p[2], fd, *adress, pid, ret;

    n = atoi(argv[1]);

    if(n % 3 != 0){

        Usage();
    }

    pipe(p);

    fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0600);

    adress = malloc(n*sizeof(int));


    for(int i = 0; i<3; i++){

        pid = fork();

        if(pid < 0){

            perror("fork");
            exit(1);
        }

        if(pid == 0){

            close(fd);
            close(p[0]);

            char c;

            if(i == 0){

                c = 'R';
            }

            else if(i == 1){

                c = 'P';
            }

            else{

                c = 'S';
            }

            for(int j = 0; j<n/3; j++){

                write(p[1], &c, 1);
            }

            close(p[1]);

            exit(0);
        }
    }


    close(p[1]);

    char a;
    int aux;
    int i = 0;
    while((ret = read(p[0], &a, sizeof(char))) > 0){

        if(a == 'R'){

            aux = 1;
        }

        else if(a == 'P'){

            aux = 2;
        }

        else{

            aux = 3;
        }

        adress[i] = aux;
        i++;
    }

    if(ret < 0){

        perror("read");
        exit(1);
    }

    write(fd, adress, n*sizeof(int));

    close(fd);
    close(p[0]);

    int w;

    for(int i = 0; i<3; i++){

        w = waitpid(-1, NULL, 0);

        if(w < 0){

            perror("waitpid");

            exit(1);
        }
        
    }

    free(adress);

    return 0;
}