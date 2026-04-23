#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>
#include <sys/wait.h>

/*
Écrire une application dans laquelle le processus principal se protège contre le signal SIGINT avant 
de remplacer son code (par recouvrement ou commutation d’image – voir rappels de cours) par celui 
de l’exécutable boucler créé à l’exercice 0. 
Cette application sera paramétrée par le nombre de messages à afficher et leur périodicité. 
Exécuter cette application pour vérifier ce qu’il se passe lorsqu’on envoie le signal SIGINT – par appui 
des touches Ctrl-C au clavier – après la commutation d’image. 

Exemple d’exécution : ./exo3 2 10 
 Afficher 10 fois toutes les 2 secondes 
*/  

int main(int argc, char * argv[]){
    if(argc != 3){
        fprintf(stderr,"Nombre incorrecte d'arguments\n");
        fprintf(stderr,"Usage: %s <Nb messsage> <Nb secondes>\n",argv[0]);
        exit(1);
    }

    int NBS = atoi(argv[1]);
    int NBF = atoi(argv[2]);
 

    if(NBS <= 0 || NBF <= 0){
        fprintf(stderr,"NBS et NBF doivent etres des entiers positifs\n");
        exit(1);
    }

    //on se protege contre sigint
    struct sigaction action= {0};
    action.sa_handler = SIG_IGN;

    sigaction(SIGINT, &action, NULL);
    
    printf("Processus de pid %d : Je suis protege contre SIGINT\n", getpid());
    char arg1[32];
    sprintf(arg1,"%d",NBS);
    char arg2[32];
    sprintf(arg2,"%d",NBF);
    printf("Je vais devenir l'executable boucler pour afficher %d tous les %d secondes\n",NBF,NBS);
    
    //exec hérite du sigaction -> LE SIGNAL EST AUSSI IGNORÉ
    execl("./boucler","boucler",arg1, arg2,NULL);
    perror("ERROR execl");
    exit(1);
    
    return 0;
}