#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <errno.h>


int main(int argc, char *argv[]){

    int fd[2], pid, status, num, fifo;

    if (argc != 2)
    {

        char msg[] = "Usage: ./catbuf <N> 4 <= N <= 8\n";

        write(1, msg, strlen(msg));
        exit(1);
    }

    //umask(0);

    if(pipe(fd) < 0){

        perror("pipe");
        exit(1);
    }

    if(mkfifo("ff", O_RDONLY | O_WRONLY)){

        if(errno != EEXIST){

            perror("mkfifo");
            exit(1);
        }
    }

    struct stat st;

    if(stat("ff", &st) < 0 || !S_ISFIFO(st.st_mode)){

        write(1, "Invalid FIFO\n", strlen("Invalid FIFO\n"));
        exit(1);
    }

    pid = fork();

    if(pid < 0){

        perror("fork 1");

        exit(1);
    }

    if(pid == 0){

        close(fd[0]);

        signal(SIGPIPE, SIG_IGN);

        while(1){

            num = rand() % 26 + 97;

            if(write(fd[1], &num, sizeof(int)) < 0){

                if(errno == EPIPE){

                    close(fd[1]);

                    exit(11);
                }

                perror("write");
                exit(1);
            }
        }


    }

    pid = fork();

    if(pid < 0){

        perror("fork 2");

        exit(1);
    }    

    if(pid == 0){


        close(fd[1]);

        signal(SIGALRM, SIG_DFL);

        alarm(1);

        if(dup2(fd[0], 0) < 0){

            perror("dup2");
            exit(1);
        }

        close(fd[0]);

        fifo = open("ff", O_WRONLY);

        if(fifo < 0){

            perror("open fifo");
            exit(1);
        }

        if(dup2(fifo, 1) < 0){

            perror("dup2 fifo");
            exit(1);
        }

        close(fifo);

        execlp("./catbuf", "catbuf", "5", (char *) NULL);

        perror("execlp");

        exit(1);
    }




}