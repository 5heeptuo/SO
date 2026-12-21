#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>


void Usage(){

    char *msg = "Usage: ./iniciales arg1\n";
    write(1, msg, strlen(msg));
    exit(1);

}

void ee(char *msg, int n)
{
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]){

    if(argc != 2) Usage();

    int file1, file2, ret;
    char buffer[128];
    sprintf(buffer,"%s.iniciales.txt" , argv[1]);

    file1 = open(buffer, O_CREAT | O_TRUNC | O_WRONLY, 0660);

    if(file1 < 0) ee("open", 1);

    file2 = open(argv[1], O_RDONLY);

    if(file2 < 0) ee("open", 1);

    while((ret = read(file2, &buffer, sizeof(buffer))) > 0){

        char *c;

        c = buffer;

        for(int i = 0; i<128; i++){

            if(i == 0){

                write(file1, c, sizeof(char));
            }

            else{

                if(c[i] == ' '){

                    write(file1, &c[i + 1], sizeof(char));
                }
            }
        }
    }

    close(file1);
    close(file2);

    return 0;
}