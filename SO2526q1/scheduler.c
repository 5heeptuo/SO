#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <signal.h>

char buff[256];

int final = 0;

void errorExit(char *msg){
    perror(msg);
    exit(1);
}


void Usage(){

    sprintf(buff, "./Npidstat 0 < arg1 <= 60\n");
    write(1, buff, strlen(buff));
}

void trata_sigurs2(int signal){

    if(signal == SIGUSR2){

        final = 1;
    }

    else if(signal == SIGALRM);
}

int main(int argc, char * argv[]){

    int pid;

    int pid2;

    sigset_t mask;

    if(argc != 2){

        Usage();

        exit(1);
    }

    int n = atoi(argv[1]);
    
    if(n>60 || n<1){

        Usage();
        exit(1);
    }

    for(int i = 0; i<3; i++){

        pid = fork();

        switch (pid)
        {
            case -1:

                errorExit("Error en fork");
        
            case 0:

                sigfillset(&mask);
                if(sigprocmask(SIG_BLOCK, &mask, NULL) < 0) errorExit("Error sigprocmask");


                struct sigaction sa;

                sa.sa_handler = &trata_sigurs2;
                sa.sa_flags = 0;
                sa.sa_mask = mask;

                if(sigaction(SIGUSR2, &sa, NULL) < 0){

                    errorExit("Error en sigaction");
                }

                sigemptyset(&mask);

                sigaddset(&mask, SIGSTOP);
                sigaddset(&mask, SIGUSR2);
                sigaddset(&mask, SIGCONT);

                if(sigprocmask(SIG_UNBLOCK, &mask, NULL) < 0) errorExit("Error sigprocmask");

                kill(getpid(), SIGSTOP);

                while(!final);

                exit(0);

            
            default:

                break;
    
        }

        /*PID 2*/
/*======================================================*/
        pid2 = fork();

        switch (pid2)
        {
        case -1:

            errorExit("Error fork 2");
        
        case 0:

            sigset_t empty;
            sigemptyset(&empty);

            
            if(sigprocmask(SIG_SETMASK, &empty, NULL) < 0){
                errorExit("Error sigprocmask");
            }

            
            sprintf(buff, "%d", pid);
            
            execlp("./Npidstat", "Npidstat", argv[1], buff, (char *)NULL);

            errorExit("Error execlp");


        default:

            break;
        }

        int status;

        if(waitpid(pid, &status, WUNTRACED) < 0){
            errorExit("Error waitpid");
        }

        if(!WIFSTOPPED(status)){
            errorExit("El hijo no esta parado");
        }

        struct sigaction sa;

        sigfillset(&mask);

        if(sigprocmask(SIG_BLOCK, &mask, NULL) < 0) errorExit("Error sigprocmask");

        sa.sa_handler = &trata_sigurs2;
        sa.sa_flags = 0;
        sa.sa_mask = mask;

        if(sigaction(SIGALRM, &sa, NULL) < 0){

            errorExit("Error en sigaction");
        }       
                    
        sigfillset(&mask);

        sigdelset(&mask, SIGALRM);

        for(int j = 0; j<n; j++){

            if(kill(pid, SIGCONT) < 0){

                errorExit("Error en SIGCONT");
            }

            alarm(1);

            sigsuspend(&mask);

            if(kill(pid, SIGSTOP) < 0){

                errorExit("Error en SIGSTOP");
            }

        }

        alarm(1);

        sigsuspend(&mask);

        if(kill(pid, SIGUSR2) < 0){

            errorExit("Error SIGUSR2");
        }

        if(kill(pid, SIGCONT) < 0){

            errorExit("Error SIGCONT");
        }

        if(waitpid(pid, &status, 0) < 0){
            errorExit("Error waitpid");
        }

        if(waitpid(pid2, &status, 0) < 0){
            errorExit("Error waitpid");
        }

    }
}