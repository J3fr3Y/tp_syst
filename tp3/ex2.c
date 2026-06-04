#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>


/*
Exercice 2 – Threads – Partage d’une variable

Écrire une application dans laquelle NT threads s’exécutent en parallèle et créditent ou débitent (d’un
montant aléatoire) le solde d’un compte bancaire commun. Lors d’une opération de débit, si le solde
est insuffisant, cela sera signalé par un message mais l’opération de débit sera quand même réalisée.
L’application sera paramétrée par la valeur de NT, le solde initial du compte et le nombre de
débits/crédits.
À l’exécution, faites varier le nombre de threads et de débits/crédits, voire temporisez un peu les
opérations, que constatez-vous ?
Ce sera un simple constat, si vous trouvez des problèmes, vous devrez les résoudre à la prochaine
séance de TP.

Exemple d’exécution : ./exo2 2 0 3
// 2 threads [1 créditeur/1 débiteur], solde initial à 0, 3 opérations chacun */

//variable partagées
int soldeInit;
enum Type {debiteur, crediteur};

//struct
typedef struct{
    int nbOp;
    enum Type type;
}Info;

void * operation(void * p){
    //recupere le param
    Info infosRecu = *(Info *) p;
    int nbOperations = infosRecu.nbOp;
    enum Type type = infosRecu.type;
    unsigned long id = (unsigned long) pthread_self();
    srand(id);
    for(int i = 0; i < nbOperations; i++){
        //genere le nombre aleatoire
        int quantite = rand() % 30 + 1;
        if(type == crediteur){
            usleep(100);
            soldeInit += quantite;
            printf("Credit %ld : crédit (%d) => solde = %d\n", id, quantite, soldeInit);
        }else{
            usleep(100);
            soldeInit -= quantite;
            if(quantite > soldeInit){
                printf("\tDébit %ld : Si débit de %d solde (%d) sera debiteur\n", id, quantite, soldeInit);
            }
            printf("Débit %ld : débit (%d) => solde = %d\n", id, quantite, soldeInit);
        }
    }
    pthread_exit(NULL);

}

int main(int argc, char* argv[]){
    if(argc != 4){
        fprintf(stderr,"Usage:%s <NT> <solde initial> <nb operations>\n", argv[0]);
        exit(1);
    }

    int NT = atoi(argv[1]);
    soldeInit = atoi(argv[2]);
    int nbOperations = atoi(argv[3]);// param qu'on envoie a chaque thread
    if(NT <= 0 || soldeInit < 0 || nbOperations <= 0){
        fprintf(stderr,"NT et Nb operations doivent être strictement positifs, solde initial peut être nul ou positif!]\n");
        exit(1);
    }
    //declare les threads
    pthread_t threadID[NT];//retourne rien
    //param du thread
    Info infos[NT];
    
    //creation de threads
    
    for(int i = 0; i < NT; i++){
        infos[i].nbOp = nbOperations;
        if(i % 2 == 0){
            infos[i].type = crediteur;
        }else{
            infos[i].type = debiteur;
        }
        if(pthread_create(&threadID[i],NULL,operation,&infos[i]) != 0){
            perror("ERROR pthread_create");
            exit(1);
        }
    }

    //attente la fin des threads
    for(int i = 0; i < NT;i++){
        if(pthread_join(threadID[i], NULL) != 0){
            perror("pthread_join");
            exit(1);
        }
    }
    printf("solde = %d\n", soldeInit);


    return 0;
}