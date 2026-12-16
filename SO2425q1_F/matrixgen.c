#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>
#include <string.h>

void Usage(){

    char msg[] = "Usage: ./matrixgen nf nc file\n";
    
    write(1, msg, strlen(msg));

    exit(1);
}

int main(int argc, char *argv[]){

    if(argc != 3 && argc != 4){

        Usage();
    }

    int n, m, *adress, file;

    n = atoi(argv[1]);
    m = atoi(argv[2]);

    if(n <= 0 || m <= 0){

        Usage();
    }

    adress = malloc(n*m*sizeof(int));

    if(adress == NULL){

        perror("malloc");
        exit(1);
    }

    for(int i = 0; i<n*m; i++){

        adress[i] = i;
    }

    if(argv[3] != (char *)NULL){

        file = open(argv[3], O_WRONLY | O_TRUNC | O_CREAT, 0644);

        if(file < 0){

            perror("open");
            exit(1);
        }

        write(file, adress, n*m*sizeof(int));

    }

    close(file);
    free(adress);

    return 0;



}