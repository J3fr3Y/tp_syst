#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>


/*
Écrire une application dans laquelle l’activité principale crée NA activités parallèles.
Chaque activité parallèle affiche un message l’identifiant NF fois avant de se terminer en retournant
à son créateur son rang de création.
L’activité principale devra afficher les informations retournées au fur et à mesure que les activités
parallèles se terminent.

L’application sera paramétrée par les valeurs de NA et de NF.

Entre deux envois, une activité parallèle utilisera usleep() pour attendre un certain délai compris
entre 0 et 100 ms.
Version 1. Les activités parallèles sont des processus.
Exemples d’exécution : ./exo1v1 2 4
2 processus affichant chacun 4 fois
*/


//int NA, NF; //variables globales
void fils(int rang, int NF, int temps){
    int delai = 0;
    for(int i = 0 ; i < NF;i++){
        delai += temps;
        printf("Activite rang %d : identifiant = %d (delai = %d)\n", rang, getpid(), delai);
        usleep(temps);
    }
    exit(rang);
}


int main(int argc, char *argv[]){
    if(argc != 3){
        fprintf(stderr,"Usage:%s <NA attente en µseconds> <NF fois affichage>\n", argv[0]);
        exit(1);
    }

    int NA, NF;
    NA = atoi(argv[1]);
    NF = atoi(argv[2]);
    if(NA <= 0 || NF <= 0){
        fprintf(stderr,"NA et NF doivent être des entiers strictement positifs\n");
        exit(1);
    }

    //creation des fils
    for(int i = 0; i < NA; i++){
        switch(fork()){
            case -1:
                perror("ERROR fork");
                exit(1);
            
            case 0:
                fils(i,NF,4);

            default:
                break;
        }
    }

    //attente des fils
    pid_t pidFils;
    int valRetour;
    for(int i = 0; i < NA; i++){
        pidFils = wait(&valRetour);
        printf("Valeur retourne par le fils %d = %d\n", pidFils, WEXITSTATUS(valRetour));
    }
    return 0;
}


