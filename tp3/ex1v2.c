#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>


/*
Écrire une application dans laquelle l’activité principale crée NA activités parallèles.
Chaque activité parallèle affiche un message l’identifiant NF fois avant de se terminer en retournant
à son créateur son rang de création.
L’activité principale devra afficher les informations retournées au fur et à mesure que les activités
parallèles se terminent.

L’application sera paramétrée par les valeurs de NA et de NF.

Version 2. Les activités parallèles sont des threads Posix.
Attention : pour apprendre à le faire, le nombre d’affichages sera fourni en paramètre de chaque
thread (ce ne sera pas une variable partagée).
Exemples d’exécution : ./exo1v2 2 5
2 threads affichant chacun 5 fois 
*/


typedef struct{
    int rang;
    int nBaffichage;
} Param;
void * afficher (void *p){
    /*variable sera accessible encore a la fin du thread,
    pour etre recupere par le main thread*/
    Param * infos = (Param *)p;
    int delai = 0;
    int rang = infos->rang;
    int nbAffichage = infos->nBaffichage;
    //int NF = (void *)
    for(int i = 0; i < nbAffichage; i++){
        printf("Thread %d : mon identificateur est %lu (delai = %d)\n", rang,(unsigned long)pthread_self(), delai+=2);
        usleep(2);
    }

    //retourne la valeur
    pthread_exit((void *) infos);
}


int main(int argc, char *argv[]){
    if(argc != 3){
        fprintf(stderr,"Usage:%s <NA threads> <NF affichage>\n", argv[0]);
        exit(1);
    }

    int NA, NF;
    NA = atoi(argv[1]);
    NF = atoi(argv[2]);
    if(NA <= 0 || NF <= 0){
        fprintf(stderr,"NA et NF doivent être des entiers strictement positifs\n");
        exit(1);
    }

    //declaration des variables nécessaires, accessibles jusqu'a la fin du main thread
    pthread_t threads[NA];
    Param params[NA];
    //creation des fils thread
    
    for(int i = 0; i < NA; i++){
        params[i].rang = i;
        params[i].nBaffichage = NF;
        if(pthread_create(&threads[i],NULL,&afficher,&params[i]) != 0){
            perror("ERROR pthread_create");
            exit(1);
        }
    }

    //on attend les threads
    Param * infosRetour = NULL;
    for(int i = 0 ; i < NA; i++){
        if(pthread_join(threads[i],(void**)&infosRetour) != 0){
            perror("ERROR pthread_join");
            exit(1);
        }
        int retour = infosRetour->rang; 
        printf("Valeur retournee par le thread %lu = %d\n",(unsigned long)threads[i], retour );
    }
    return 0;
}