#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>

/*Exercice 3 – Threads – Partage d’un tableau géré circulairement
(version SANS synchronisation)
[Cet exercice servira de base à la séance 4 sur la synchronisation par sémaphores]

Écrire une application dans laquelle NP + NC threads s’exécutent en parallèle et partagent un tableau
contenant des messages composés d’au plus 20 caractères et d’une valeur entière.
Les NP threads sont des « producteurs » de messages déposés dans le tableau partagé.
Les NC threads sont des « consommateurs » des messages qui se trouvent dans le tableau partagé.
Les dépôts se font dans l’ordre croissant des indices, de manière circulaire.
Les consommations se font dans l’ordre des dépôts.
L’application sera paramétrée par le nombre NP de « producteurs, » celui NC de « consommateurs »,
le nombre de « dépôts » et de « consommations » et la taille du tableau partagé.
Mettez au point l’application en considérant, dans un premier temps, des messages qui sont des
entiers i.e. le tableau partagé ne contiendra que des entiers. Puis, quand votre application
fonctionnera, complexifiez-la pour avoir des messages tels que décrits ci-dessus.

À l’exécution, faites varier les paramètres, voire temporisez un peu les threads, que constatez-vous ?
Exemple d’exécution : ./exo3 2 2 3 3 1
//2 producteurs et 2 consommateurs déposant ou retirant chacun 3 messages, tableau de taille 1 */


typedef struct{
    int rang;
    int nbDepots;
    int nbConsos;
}Message;

typedef struct{
    char string[21];
    int num;
}Info;

//variables partages
int indiceDepot, indiceConso, tailleTab;


//tableau partage
Info * tab;

void * consommer(void * p){
    unsigned long id = (unsigned long) pthread_self();
    //recupere le message
    Message messageRecu = *(Message *)p;
    int rang = messageRecu.rang;
    int nbConsos = messageRecu.nbConsos;
    srand(id);
    for(int i = 0; i < nbConsos; i++){
        usleep(rand() % 500000);
        printf("\tConso %d (%ld) : Message retire = %s\n", rang, id, tab[indiceConso].string);
        indiceConso = (indiceConso + 1) % tailleTab;

    }
    pthread_exit(NULL);
}

void * produire(void *p){
    unsigned long id = (unsigned long) pthread_self();
    //recupere le message
    Message messageRecu = *(Message *)p;
    int rang = messageRecu.rang;
    int nbDepots = messageRecu.nbDepots;
    srand(id);
    for(int i = 0; i < nbDepots; i++){
        tab[indiceDepot].num = i + 1;
        sprintf(tab[indiceDepot].string,"Bonjour %d de prod %d",tab[indiceDepot].num, rang);
        
        usleep(rand() % 500000);
        printf("Prod %d (%ld) : Message depose = %s\n", rang, id, tab[indiceDepot].string);
        indiceDepot = (indiceDepot + 1) % tailleTab;
    }
    pthread_exit(NULL);
}




int main(int argc, char * argv[]){
    if(argc != 6){
        fprintf(stderr,"Usage:%s <NP> <NC> <nb depots> <nb consomm> <taille tab>\n", argv[0]);
        exit(1);
    }

    int  NP, NC, depots, consos;
    NP = atoi(argv[1]);
    NC = atoi(argv[2]);
    depots = atoi(argv[3]);
    consos = atoi(argv[4]);
    tailleTab = atoi(argv[5]);

    //alloue de la place pour le tableau
    tab = malloc(tailleTab * sizeof(Info));

    //initialisation du tableau
    for(int i = 0; i < tailleTab;i++){
        strcpy(tab[i].string,"xxxxx"); //chaine vide
        tab[i].num = 0;
    }


    if(NP <= 0 || NC <=0 || depots <= 0 || consos <= 0 || tailleTab <= 0){
        fprintf(stderr,"<NP> <NC> <nb depots> <nb consomm> <taille tab> doivent être strictement positifs!\n");
        exit(1);
    }

    //variable partage: tableau de messages
    Message paramProd[NP];
    Message paramConso[NC];

    //Declaration des threads
    pthread_t threadProd[NP];
    pthread_t threadConso[NC];

    for(int i = 0; i < NC; i++){
        paramConso[i].rang = i;
        paramConso[i].nbConsos = consos;
        if(pthread_create(&threadConso[i], NULL, consommer, &paramConso[i]) != 0){
            perror("ERROR pthread_create");
            exit(1);
        }
    }
    
    //creation des threadsProd
    for(int i = 0; i < NP;i++){
        paramProd[i].rang = i;
        paramProd[i].nbDepots = depots;
        if(pthread_create(&threadProd[i], NULL, produire, &paramProd[i]) != 0){
            perror("ERROR pthread_create");
            exit(1);
        }
    }

    

    //attente de la fin des threads
    

    for(int i = 0; i < NC; i++){
        if(pthread_join(threadConso[i],NULL) != 0){
            perror("ERROR pthread_join");
            exit(1);
        }
    }

    for(int i = 0; i < NP;i++){
        if(pthread_join(threadProd[i],NULL) != 0){
            perror("ERROR pthread_join");
            exit(1);
        }
    }
    
    free(tab);

    printf("Fin de l'execution du main\n");
}
