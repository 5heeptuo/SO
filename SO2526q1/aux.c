
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <signal.h>
#include <errno.h>

char buff[256];

volatile sig_atomic_t alarma = 0;
volatile sig_atomic_t final = 0;

void errorExit(const char *msg){
    perror(msg);
    exit(1);
}

void Usage(){
    sprintf(buff, "Usage: ./scheduler <T>, 1 <= T <= 60\n");
    write(1, buff, strlen(buff));
}

void trata_alarm(int signal){
    alarma = 1;
}

void trata_usr2(int signal){
    final = 1;
}

// Espera pasiva de un segundo
void esperarSegundo(sigset_t *mask){

    alarma = 0;
    alarm(1);

    while(!alarma){
        if(sigsuspend(mask) == -1 && errno != EINTR){
            errorExit("Error sigsuspend");
        }
    }
}

// Esperar la finalizacion de un hijo
void esperarHijo(pid_t pid){

    pid_t resultado;

    do{
        resultado = waitpid(pid, NULL, 0);
    }while(resultado == -1 && errno == EINTR);

    if(resultado == -1){
        errorExit("Error waitpid");
    }
}

int main(int argc, char *argv[]){

    int pid;

    if(argc != 2){
        Usage();
        exit(1);
    }

    char *fin;
    long valor = strtol(argv[1], &fin, 10);

    if(*argv[1] == '\0' || *fin != '\0' ||
       valor > 60 || valor < 1){
        Usage();
        exit(1);
    }

    int n = (int)valor;

    sigset_t mask;
    sigset_t oldmask;
    sigset_t waitmask;

    struct sigaction sa;

    // Bloquear SIGALRM
    sigemptyset(&mask);
    sigaddset(&mask, SIGALRM);

    if(sigprocmask(SIG_BLOCK, &mask, &oldmask) < 0){
        errorExit("Error sigprocmask");
    }

    // Programar SIGALRM
    sa.sa_handler = trata_alarm;
    sa.sa_flags = SA_RESTART;
    sigemptyset(&sa.sa_mask);

    if(sigaction(SIGALRM, &sa, NULL) < 0){
        errorExit("Error sigaction");
    }

    // Mascara para esperar SIGALRM
    waitmask = oldmask;
    sigdelset(&waitmask, SIGALRM);

    // Crear 3 procesos secuencialmente
    for(int i = 0; i < 3; i++){

        pid = fork();

        switch(pid){

            case -1:

                errorExit("Error en fork");
                break;

            case 0: {

                // HIJO A PLANIFICAR

                sigset_t mask2;
                struct sigaction sa2;

                // Bloquear SIGUSR2
                sigemptyset(&mask2);
                sigaddset(&mask2, SIGUSR2);

                if(sigprocmask(SIG_BLOCK, &mask2, NULL) < 0){
                    errorExit("Error sigprocmask");
                }

                // Programar SIGUSR2
                sa2.sa_handler = trata_usr2;
                sa2.sa_flags = SA_RESTART;
                sigemptyset(&sa2.sa_mask);

                if(sigaction(SIGUSR2, &sa2, NULL) < 0){
                    errorExit("Error sigaction");
                }

                // Desbloquear SIGUSR2
                if(sigprocmask(SIG_UNBLOCK, &mask2, NULL) < 0){
                    errorExit("Error sigprocmask");
                }

                // El hijo se para a si mismo
                if(kill(getpid(), SIGSTOP) < 0){
                    errorExit("Error SIGSTOP");
                }

                // Espera activa hasta SIGUSR2
                while(!final){
                }

                exit(0);
            }

            default:
                break;
        }

        // PADRE: crear proceso adicional

        int pid2 = fork();

        switch(pid2){

            case -1:

                errorExit("Error fork 2");
                break;

            case 0: {

                // HIJO ADICIONAL

                sigset_t empty;
                sigemptyset(&empty);

                // Desbloquear todos los signals
                if(sigprocmask(SIG_SETMASK, &empty, NULL) < 0){
                    errorExit("Error sigprocmask");
                }

                // Convertir el PID a cadena
                char pidString[32];
                sprintf(pidString, "%d", pid);

                // Ejecutar Npidstat
                execl("./Npidstat", "Npidstat",
                      argv[1], pidString, (char *)NULL);

                errorExit("Error execl");
                break;
            }

            default:
                break;
        }

        // PADRE: esperar a que el hijo este parado

        int status;
        pid_t resultado;

        do{
            resultado = waitpid(pid, &status, WUNTRACED);
        }while(resultado == -1 && errno == EINTR);

        if(resultado < 0){
            errorExit("Error waitpid");
        }

        if(!WIFSTOPPED(status)){
            fprintf(stderr, "El hijo no esta parado\n");
            exit(1);
        }

        // Planificar durante n segundos
        for(int j = 0; j < n; j++){

            // Reanudar el proceso
            if(kill(pid, SIGCONT) < 0){
                errorExit("Error SIGCONT");
            }

            // Esperar un segundo sin consumir CPU
            esperarSegundo(&waitmask);

            // Parar el proceso
            if(kill(pid, SIGSTOP) < 0){
                errorExit("Error SIGSTOP");
            }
        }

        // Esperar un segundo adicional
        esperarSegundo(&waitmask);

        // Enviar SIGUSR2
        if(kill(pid, SIGUSR2) < 0){
            errorExit("Error SIGUSR2");
        }

        // Reanudar para que pueda finalizar
        if(kill(pid, SIGCONT) < 0){
            errorExit("Error SIGCONT");
        }

        // Esperar pasivamente a los dos hijos
        esperarHijo(pid);
        esperarHijo(pid2);
    }

    // Restaurar mascara original
    if(sigprocmask(SIG_SETMASK, &oldmask, NULL) < 0){
        errorExit("Error sigprocmask");
    }

    return 0;
}
