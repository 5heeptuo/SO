
#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <signal.h>
#include <sys/resource.h>
#include <time.h>

char buff[256];

volatile sig_atomic_t final = 0;

void errorExit(char *msg){
    perror(msg);
    exit(1);
}

// Funcion para obtener el tiempo de CPU en microsegundos
time_t get_cpu_usage(void){

    struct rusage usage;

    if(getrusage(RUSAGE_SELF, &usage) < 0){
        errorExit("Error getrusage");
    }

    time_t tiempo =
        usage.ru_utime.tv_sec * 1000000L +
        usage.ru_utime.tv_usec +
        usage.ru_stime.tv_sec * 1000000L +
        usage.ru_stime.tv_usec;

    return tiempo;
}

void Usage(){

    sprintf(buff, "./scheduler_plus 0 < arg1 <= 60\n");
    write(1, buff, strlen(buff));
}

// Tratamiento de las señales
void trata_sigurs2(int signal){

    if(signal == SIGUSR2){
        final = 1;
    }
}

int main(int argc, char *argv[]){

    int pid;
    int pid2;
    sigset_t mask;

    if(argc != 2){
        Usage();
        exit(1);
    }

    int n = atoi(argv[1]);

    if(n > 60 || n < 1){
        Usage();
        exit(1);
    }

    for(int i = 0; i < 3; i++){

        pid = fork();

        switch(pid){

            case -1:
                errorExit("Error en fork");
                break;

            case 0: {

                sigfillset(&mask);

                if(sigprocmask(SIG_BLOCK, &mask, NULL) < 0)
                    errorExit("Error sigprocmask");

                struct sigaction sa;

                sa.sa_handler = &trata_sigurs2;
                sa.sa_flags = 0;
                sa.sa_mask = mask;

                if(sigaction(SIGUSR2, &sa, NULL) < 0){
                    errorExit("Error en sigaction");
                }

                sigemptyset(&mask);

                sigaddset(&mask, SIGUSR2);
                sigaddset(&mask, SIGCONT);

                if(sigprocmask(SIG_UNBLOCK, &mask, NULL) < 0)
                    errorExit("Error sigprocmask");

                // El hijo se detiene inicialmente
                if(kill(getpid(), SIGSTOP) < 0)
                    errorExit("Error SIGSTOP");

                // EJERCICIO 3: tiempo inicial de CPU
                time_t inicio = get_cpu_usage();

                // Espera activa hasta recibir SIGUSR2
                while(!final);

                // EJERCICIO 3: tiempo consumido
                time_t tiempo = get_cpu_usage() - inicio;

                if(tiempo > 2000000L){

                    // Finalizacion por señal SIGKILL
                    if(kill(getpid(), SIGKILL) < 0)
                        errorExit("Error SIGKILL");

                    _exit(1);
                }
                else{

                    // Finalizacion por exit, redondeando segundos
                    exit((int)((tiempo + 500000L) / 1000000L));
                }
            }

            default:
                break;
        }

        /* PROCESO ADICIONAL: Npidstat */
        /* ====================================== */

        pid2 = fork();

        switch(pid2){

            case -1:
                errorExit("Error fork 2");
                break;

            case 0: {

                sigset_t empty;
                sigemptyset(&empty);

                if(sigprocmask(SIG_SETMASK, &empty, NULL) < 0){
                    errorExit("Error sigprocmask");
                }

                sprintf(buff, "%d", pid);

                execlp("./Npidstat", "Npidstat",
                       argv[1], buff, (char *)NULL);

                errorExit("Error execlp");
                break;
            }

            default:
                break;
        }

        int status;

        // Esperar hasta que el hijo este parado
        if(waitpid(pid, &status, WUNTRACED) < 0){
            errorExit("Error waitpid");
        }

        if(!WIFSTOPPED(status)){
            fprintf(stderr, "El hijo no esta parado\n");
            exit(1);
        }

        // Configurar SIGALRM en el padre
        struct sigaction sa;

        sigfillset(&mask);

        if(sigprocmask(SIG_BLOCK, &mask, NULL) < 0)
            errorExit("Error sigprocmask");

        sa.sa_handler = &trata_sigurs2;
        sa.sa_flags = 0;
        sa.sa_mask = mask;

        if(sigaction(SIGALRM, &sa, NULL) < 0){
            errorExit("Error en sigaction");
        }

        sigfillset(&mask);
        sigdelset(&mask, SIGALRM);

        // Planificacion del proceso
        for(int j = 0; j < n; j++){

            if(kill(pid, SIGCONT) < 0){
                errorExit("Error en SIGCONT");
            }

            alarm(1);
            sigsuspend(&mask);

            if(kill(pid, SIGSTOP) < 0){
                errorExit("Error en SIGSTOP");
            }
        }

        // Esperar un segundo adicional
        alarm(1);
        sigsuspend(&mask);

        // Avisar al hijo para terminar
        if(kill(pid, SIGUSR2) < 0){
            errorExit("Error SIGUSR2");
        }

        // Continuar el hijo para procesar SIGUSR2
        if(kill(pid, SIGCONT) < 0){
            errorExit("Error SIGCONT");
        }

        // EJERCICIO 3: esperar al hijo planificado
        if(waitpid(pid, &status, 0) < 0){
            errorExit("Error waitpid");
        }

        // Esperar al proceso adicional Npidstat
        int status2;

        if(waitpid(pid2, &status2, 0) < 0){
            errorExit("Error waitpid");
        }

        // EJERCICIO 3: mostrar estado de finalizacion
        if(WIFEXITED(status)){

            printf("El proceso %d ha acabado por exit con codigo %d\n",
                   pid, WEXITSTATUS(status));
        }
        else if(WIFSIGNALED(status)){

            printf("El proceso %d ha acabado por signal con numero %d\n",
                   pid, WTERMSIG(status));
        }

        fflush(stdout);
    }

    return 0;
}
