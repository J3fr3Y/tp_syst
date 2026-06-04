#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <semaphore.h>
/* Exercice 1 – Alternance d’affichage
On veut synchroniser l’affichage de NBT threads de manière à ce qu’ils affichent NBM messages
(constitué de NBL lignes) à tour de rôle à l’écran (même principe que l’exercice vu en TD).
L’application sera paramétrée par les valeurs de NBT, NBM et NBL.

Attention : À titre d’exercice, chaque thread sera paramétré par le nombre de messages et le nombre
de lignes qu’il devra afficher (ce ne seront pas des variables partagées).
Vous testerez l’application en incluant des délais d’affichage dans les threads.

Version 1. La synchronisation sera réalisée à l’aide de verrous d’exclusion mutuelle Posix
(pthread_mutex_t).
Exemples d’exécution : ./exo1v1 2 3 2 // 2 threads, 3 messages de 2 lignes*/


typedef struct{
    int rang;
    int nbMessages;
    int nbLignes;
} Param;

//pthread_mutex_t mutex;
sem_t * semaphore;
int NBT;
void * afficher (void * p){
    Param paramRecus = *(Param *)p;
    int nbMessages = paramRecus.nbMessages;
    int nbLignes = paramRecus.nbLignes;
    int rang = paramRecus.rang;
    unsigned long id = (unsigned long) pthread_self();
    
    //int ligneLocal = 0;
    
    for(int i = 0; i < nbMessages; i++){
        //lock
        //pthread_mutex_lock(&mutex);
        //lock
        sem_wait(&semaphore[rang]);
        for(int j = 0; j <nbLignes;j++){
            printf("Afficheur %d (%ld), j'affiche ligne %d/%d du message %d/%d\n", rang, id, j, nbLignes, i, nbMessages);
            //usleep(10000);
        }
        //unlock
        //pthread_mutex_unlock(&mutex);
        sem_post(&semaphore[(rang+1) % NBT] );
        //s'endort pour laisser de la place a l'autre
        //usleep(10000);
        
    }
    printf("Afficheur %d (%ld) je me termine!\n", rang, id);
    pthread_exit(NULL);
}
int main(int argc, char * argv[]){
    if(argc != 4){
        fprintf(stderr,"Usage:%s <NBT> <NBM> <NBL>\n", argv[0]);
        exit(1);
    }

    int NBM, NBL;
    NBT = atoi(argv[1]);
    NBM = atoi(argv[2]);
    NBL = atoi(argv[3]);

    /*
    //init mutex

    if(pthread_mutex_init(&mutex,NULL) != 0){
        perror("ERROR pthread_mutex_init");
        exit(1);
    }
    */

    semaphore = malloc(NBT * sizeof(sem_t));
    /*
    if(sem_init(&semaphore,0,1) != 0){
        perror("ERROR sem_init");
        exit(1);
    }*/
    //init semaphores
    for(int i = 0; i < NBT; i++){
        if(i == 0){
            sem_init(&semaphore[i],0, 1);
        }else{
            sem_init(&semaphore[i],0, 0);
        }
    }
    

    pthread_t threadID[NBT];
    Param params[NBT];
    //creation des threads
    for(int i = 0; i < NBT;i++){
        params[i].rang = i;
        params[i].nbLignes = NBL;
        params[i].nbMessages = NBM;
        if(pthread_create(&threadID[i],NULL, afficher, &params[i]) != 0){
            perror("ERROR pthread_create");
            exit(1);
        }
    }

    //attente des threads
    for(int i = 0; i < NBT;i++){
        if(pthread_join(threadID[i],NULL) != 0){
            perror("ERROR pthread_join");
            exit(1);
        }
    }

    /*
    //destruction mutex
    if(pthread_mutex_destroy(&mutex) != 0){
        perror("ERROR pthread_mutex_destroy");
        exit(1);
    }
    */
    //destruction semaphore
    /*if(sem_destroy(&semaphore) != 0){
        perror("ERROR sem_destroy");
        exit(1);
    }*/
    for(int i = 0; i < NBT; i++){
        sem_destroy(&semaphore[i]);
    }
    printf("Fin de l'execution du thread principal\n");
    return 0;

}