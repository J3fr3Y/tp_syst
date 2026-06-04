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
    int nbFois;
}Message;


void * affichage(void * p){
    int time = 4;
    int delai = 0;
    Message * infos = (Message *) p;
    int rang = infos->rang;
    int nbFois = infos->nbFois;
    for(int i = 0; i < nbFois; i++){
        printf("Thread %d : mon identificateur est %lu (delai = %d)\n", rang, (unsigned long) pthread_self(), delai+= time);
        usleep(time);
    }
    pthread_exit((void *)infos);
}
int main(int argc, char * argv[]){
    if(argc != 3){
        fprintf(stderr,"Usage:%s <Nb threads> <Nb fois>\n", argv[0]);
        exit(1);
    }
    int NA, NF;
    //nb threads
    NA = atoi(argv[1]);
    //nb afficahge
    NF = atoi(argv[2]);
    if(NA <= 0 || NF <= 0){
        fprintf(stderr,"NA et NF doivent être strictement positifs!\n");
        exit(1);
    }

    //creation des threads
    pthread_t pthreadID[NA];
    //int rang[NA];
    //int * valRetour = NULL;
    Message message[NA];
    for(int i = 0; i < NA; i ++){
        //On remplie le message
        message[i].nbFois = NF;
        message[i].rang= i;
        if(pthread_create(&pthreadID[i], NULL, affichage, &message[i]) != 0){
            perror("ERROR pthread_create");
            exit(1);
        }
    }

    //attende des fils
    Message * infosRetour = NULL;
    for(int i = 0; i < NA; i++){
        if(pthread_join(pthreadID[i], (void**) &infosRetour) != 0){
            perror("ERROR pthread_join");
            exit(1);
        }
        int retour = infosRetour->rang;
        printf("Valeur retourné par le fils %lu = %d\n", (unsigned long) pthreadID[i], retour);
    }

    return 0;


}