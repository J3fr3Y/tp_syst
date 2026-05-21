#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>
#include <sys/wait.h>
#include <errno.h>

/*On  veut  modifier  l’application  précédente  pour  que  le  père  affiche  la  valeur  des  compteurs  à 
intervalles de temps réguliers et non pas à chaque réception de l’information. 
Le comportement des fils reste identique. 
Le père se termine quand les compteurs des fils ont atteint la valeur limite NBL. 
L’application doit pouvoir être arrêtée par un signal SIGINT. 
 
Dans cet exercice, il est interdit d’utiliser la fonction sleep(). */ 

//variables globales?
int NB, NBMAX, NBS;
pid_t pidFils[2];
volatile sig_atomic_t lus0 = 0;
volatile sig_atomic_t lus1 = 0;

void handlerSIGUSR(int sigNum){
    if(sigNum == SIGUSR1){
        lus0 += NB;
        //printf("Pere (%d) - Fils 0 : nombre de caracteres = %d\n", pidFils[0], lus0);
    }else if(sigNum ==SIGUSR2){
        lus1 += NB;
        //printf("Pere (%d) - Fils 1 : nombre de caracteres = %d\n", pidFils[1], lus1);
    }
}

void handlerSIGALRM(int sigNum){
    if(sigNum == SIGALRM){
        time_t t;
        printf("Pere (%d) - %s Fils 0 : nombre de caracteres = %d\n", getpid(), (time(&t),ctime(&t)), lus0);
        printf("Pere (%d) - %s Fils 1 : nombre de caracteres = %d\n", getpid(), ctime(&t), lus1);
        //rearme l'alarme
        alarm(NBS);
    }
}


void fils(int rang){
    //comptage de caracteres tapés au clavier
    char c;
    int count = 0;
    while(count < NBMAX){
        ssize_t r = read(0, &c, 1);
        if(r == -1){
            if(errno == EINTR){
                continue;
            }
            perror("read");
            exit(1);
        }
        printf("Lu:%c par %d\n",c,getpid());
        count++;
        if(count % NB == 0){
            //affiche le nombre de char lus en plus
             //printf("\tFils %d (%d) : %d caracteres de plus => %d\n",rang, getpid(), NB, count);
            if(rang == 0){
                printf("\tFils %d (%d) : %d caracteres de plus => %d\n",rang, getpid(), NB, count);
                kill(getppid(),SIGUSR1);
            } else {
                printf("\tFils %d (%d) : %d caracteres de plus => %d\n",rang, getpid(), NB, count);
                kill(getppid(),SIGUSR2);
            }
        }
    }
    printf("Fils %d (%d) : Termine\n", rang, getpid());
    exit(rang);
}

int main (int argc, char ** argv){
    if(argc != 4 ){
        fprintf(stderr,"Nombre incorrecte d'arguments\n");
        fprintf(stderr,"Usage: %s <NB chars> <NBMAX chars> <NBS seciondes\n", argv[0]);
        exit(1);
    }

    NB = atoi(argv[1]);
    NBMAX = atoi(argv[2]);
    NBS = atoi(argv[3]);

    if(NB <= 0 || NBMAX <= 0 || NBS <= 0){
        fprintf(stderr, "NB, NBMAX et NBS doivent être positifs!\n");
        exit(1);
    }
    

    //protection du pere contre SIGALRM 
    struct sigaction actionAlrm = {0};
    actionAlrm.sa_handler = handlerSIGALRM;
    actionAlrm.sa_flags = SA_RESTART;

    sigaction(SIGALRM,&actionAlrm,NULL);

    //protection du pere contre SIGUSR1 et SIGUSR2
    struct sigaction actionSigusr = {0};
    actionSigusr.sa_handler = handlerSIGUSR;
    
    sigaction(SIGUSR1,&actionSigusr,NULL);
    sigaction(SIGUSR2,&actionSigusr,NULL);
    


    //creation des deux fils
    for(int i = 0; i < 2; i++){
        switch (pidFils[i] = fork())
        {
        case -1:
            perror("ERROR du fork");
            exit(1);

        case 0:
            fils(i);
        default:
            break;
        }
    }
    //process pere
    //attend la fin des deux fils
    /*for(int i = 0; i < 2; i++){
        wait(NULL);
    }*/
    //wait peu être interrompu par un signal
    int filsTerminees = 0;
    printf("Je declenche l'alarme\n");
    alarm(NBS);
    while(filsTerminees < 2){
        
        pid_t pid = wait(NULL);
        //alarm(NBS);
        if(pid == -1){
            if(errno == EINTR){
                continue;
            }
            perror("ERROR wait");
            exit(1);
        }
        filsTerminees++;
    }
    printf("\tPere (%d) - Je me termine en dernier\n",getpid());
    return 0;
}