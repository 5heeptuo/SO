#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

void Usage(){

    char msg[] = "./catbuf <N> N > 3 N < 9\n";
    
    write(1, msg, strlen(msg));
    
    exit(1);
    
}

int main(int argc, char *argv[]){


    if(argc != 2){

        Usage();
    }
    
    int n, *adress, ret;
    n = atoi(argv[1]);

    if(n<4 || n>9){

        Usage();
    }

    adress = mmap(NULL, n*sizeof(int), PROT_READ | PROT_WRITE,  MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    if(adress == MAP_FAILED){
        perror("mmap");
        exit(1);
    }

    while((ret = read(0, adress, n * sizeof(int)))> 0){

        if(write(1, adress, ret) != ret){

            perror("write");
            exit(1);
        }
    }

    if(ret < 0){

        perror("read");
        exit(1);
    }

    if(munmap(adress, n * sizeof(int)) == -1){
        perror("munmap");
        exit(1);
    }

    return 0;

}