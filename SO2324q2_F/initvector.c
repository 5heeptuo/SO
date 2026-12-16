#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>

void Usage(){

    char msg[] = "Error: ús: ./initvector <nombre_parell> [nom_fitxer]\n";
    write(STDERR_FILENO, msg, strlen(msg));
    exit(1);
}

int main(int argc, char *argv[]){

    if(argc != 2 && argc != 3){

        Usage();
    }

    int n, *p, file;
    n = atoi(argv[1]);

    if(n % 2 != 0){

        Usage();
    }

    p = malloc(n*sizeof(int));

    for(int i = 0; i<n; i++){

        p[i] = i;
    }

    if(argc == 3){

        file = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0640);

        if(file < 0){

            perror("open");
        }

        write(file, &n, sizeof(int));

        write(file, p, n*sizeof(int));

        if(close(file) < 0){

            perror("close");

            exit(1);
        }
        
    }

    else{

        write(1, &n, sizeof(int));

        write(1, p, n*sizeof(int));
    }

    free(p);

    return 0;

}