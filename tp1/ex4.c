#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>
#include <sys/wait.h>
#include <errno.h>

/* Écrire une application dans laquelle un processus père et deux processus fils s’exécutent en parallèle. 
Chaque processus fils compte les caractères tapés au clavier.  À chaque fois que son compte atteint 
un multiple de NB, il envoie un signal à son père pour lui indiquer que NB caractères de plus ont été 
lus. Un fils se termine lorsqu’il a lu NBMAX caractères. 
Le processus père affiche le nombre de caractères qui ont été lus par chaque fils au fur et à mesure 
de la réception des informations. Le père se termine lorsque ses fils se sont terminés. 
NB et NBMAX sont les paramètres de l’application. 
 
Exécutez votre programme plusieurs fois, que constatez-vous parfois ?  
Attention : Est-ce normal ? Et si oui, pourquoi ? 
 
Exemple d’exécution : ./exo4 2 6 
 Les  fils  envoient  la  mise  à  jour  au  père  tous  les  2  caractères  lus  –  Ici,  on  a  tapé  les  caractères 
12ab<entrée>34cd<entrée>56 - et se terminent quand ils ont compté 6 caractères (chacun) */ 

//variables globales?
int NB, NBMAX;
pid_t pidFils[2];
volatile sig_atomic_t lus0 = 0;
volatile sig_atomic_t lus1 = 0;

void handlerSIGUSR(int sigNum){
    if(sigNum == SIGUSR1){
        lus0 += NB;
        printf("Pere (%d) - Fils 0 : nombre de caracteres = %d\n", getpid(), lus0);
    }else if(sigNum ==SIGUSR2){
        lus1 += NB;
        printf("Pere (%d) - Fils 1 : nombre de caracteres = %d\n", getpid(), lus1);
    }
}

void fils(int rang){
    //comptage de caracteres tapés au clavier
    char c;
    int count = 0;
    while(count < NBMAX){
        //scanf("%c",&c);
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
            //envoie un signal au pere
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
    if(argc != 3 ){
        fprintf(stderr,"Nombre incorrecte d'arguments\n");
        fprintf(stderr,"Usage: %s <NB chars> <NBMAX chars>\n", argv[0]);
        exit(1);
    }

    NB = atoi(argv[1]);
    NBMAX = atoi(argv[2]);
    if(NB <= 0 || NBMAX <= 0){
        fprintf(stderr, "NB et NBMAX doivent être positifs\n");
        exit(1);
    }
    

    //protection du pere contre SIGUSR1 et SIGUSR2
    struct sigaction action = {0};
    action.sa_handler = handlerSIGUSR;
    action.sa_flags = SA_RESTART;
    
    sigaction(SIGUSR1,&action,NULL);
    sigaction(SIGUSR2,&action,NULL);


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
    while(filsTerminees < 2){
        pid_t pid = wait(NULL);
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