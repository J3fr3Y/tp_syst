#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MONTANT_MAX 20.0

/* On considère une application dans laquelle un processus père et NF fils s’exécutent en parallèle. 
Le père est un « client » qui souhaite établir  un devis pour l’achat d’une certaine quantité d’un 
produit donné. 

Les fils représentent les « fournisseurs » capables de vendre ce produit et d’établir le devis demandé. 
Écrire  une  application  dans  laquelle  le  client  envoie  aux  fournisseurs  potentiels  une  (unique) 
demande  de  devis  comportant  les  informations  suivantes :  référence  d’un  produit  (2  lettres)  et 
quantité demandée. 

Chaque fournisseur répondra au client avec un devis (unique) rappelant la référence et la quantité 
demandés et indiquant le montant total de la commande (un réel). Pour simplifier, on supposera que 
ce montant ne peut être supérieur à MONTANT_MAX. 
Après avoir étudié toutes les réponses, le client devra afficher le montant du fournisseur le mieux 
offrant (prix le plus bas). Il devra aussi avertir ce dernier qu’il a remporté le marché.  

Le fournisseur ayant remporté le marché affichera cette information avant de se terminer. Les autres 
afficheront qu’ils feront mieux la prochaine fois. 
L'application doit comporter en paramètre la valeur de NF et se terminer d'elle-même. 
 
Remarque : On pourra utiliser les fonctions void srand(unsigned int seed); et int rand(void); pour 
générer un entier aléatoire lors de la définition du prix de vente d’un produit (voir man). La graine 
sera le pid du processus appelant srand(). 
 
Étape 1 : Faire une description schématique de la solution proposée pour faire communiquer les 
processus. 
Étape 2 : Écrire le code. 
 
Exemples d’exécution : ./appel 2 
// 2 fils « fournisseurs »
*/

//fonction pour generer prix random
float prix_random(){
    //genere le seed a partir du pid
    srand(getpid());
    return ((float) rand()/ (float) RAND_MAX) * MONTANT_MAX;
}

//structure pour la demande du devis client
typedef struct{
    char produit[3];
    int quantite;
}Demande;

//structure pour la réponse du devis fournisseur
typedef struct{
    char produit[3];
    int quantite;
    float total;
    int id;
}Reponse;

//structure pour choisir le gagnant
typedef struct{
    int gagnant;
    float prix;
}Choix;

void fils(int rang, int tubeDemande[2], int tubeReponse[2], int tubeChoix[2]){
    //le fils est consommateur
    //on ferme le tubeDemande en écriture
    close(tubeDemande[1]);
    Demande demande;
    //recupere les infos du devis
    ssize_t lus;
    lus = read(tubeDemande[0], &demande, sizeof(Demande));
    if(lus == -1){
            perror("ERROR read");
            exit(1);
    }
    char * produit = demande.produit;
    int quantite = demande.quantite;
    printf("Fournisseur %d: j'ai reçu la demande (%s,%d)\n", rang , produit, quantite);
    close(tubeDemande[0]);
    //On prepare la structure de reponse
    Reponse reponse;
    strcpy(reponse.produit,produit);
    reponse.quantite = quantite;
    float prix = prix_random();//genere prix random pour envoyer une réponse au devis
    reponse.total = reponse.quantite * prix;
    reponse.id = rang;
    //printf("Mon prix est %f\n",prix);
    //fils est producteur
    //on ferme le tube de Reponse en lecture
    close(tubeReponse[0]);
    ssize_t ecrit;
    ecrit = write(tubeReponse[1], &reponse, sizeof(Reponse));
    if(ecrit == -1){
        perror("ERROR write");
        exit(1);
    }
    close(tubeReponse[1]);
    //on lit si on a gagne
    close(tubeChoix[1]);
    Choix choix;
    lus = 0;
    lus = read(tubeChoix[0], &choix,sizeof(Choix));
    if(lus == -1){
        perror("ERROR read");
        exit(1);
    }
    if(choix.gagnant == rang){
        printf("Fournisseur %d: j'ai obtenu la marche pour %f\n",rang, choix.prix);
    } else{
        printf("Fournisseur %d: j'ai perdu le marche avec %f\n", rang, reponse.total);
    }

    
}

int main(int argc, char * argv[]){
    if(argc != 2){
        fprintf(stderr,"Usage:%s <Nb fils>\n", argv[0]);
        exit(1);
    }

    int NF = atoi(argv[1]);
    if(NF <= 0){
        fprintf(stderr,"NF doit être strictement positif!\n");
        exit(1);
    }

    //déclare les tubes
    int tubeDemande[2];
    int tubeReponse[2];//assume un seul tube utilisé pour envoyer la réponse au client
    int tubeChoix[2];
    if(pipe(tubeDemande) == -1){
        perror("ERROR pipe");
        exit(1);
    }

    if(pipe(tubeReponse) == -1){
        perror("ERROR pipe");
        exit(1);
    }

    if(pipe(tubeChoix) == -1){
        perror("ERROR pipe");
        exit(1);
    }

    //création des fils
    for(int i = 0; i < NF; i++){
        switch(fork()){
            
            case -1:
                perror("ERROR fork");
                exit(1);

            case 0:
                fils(i,tubeDemande,tubeReponse, tubeChoix);
                exit(0);

            default:
                break;
        }
    }
    //cas du pere
    //pere est producteur
    //on ferme le tube de demande en lecture
    close(tubeDemande[0]);
    //On envoie a chaque fils un demande
    for(int i = 0; i < NF; i++){
        //on prepare le message
        Demande demande ;
        strcpy(demande.produit,"AB");
        demande.quantite = 3;
        printf("Client: J'envoie demande au fournisseur %d\n",i);
        ssize_t b;
        b = write(tubeDemande[1], &demande, sizeof(Demande));
        if(b == -1){
            perror("ERROR write");
            exit(1);
        }
    }
    close(tubeDemande[1]);
    //pere lit les reponse des fils
    //on ferme le tube de reponse en écriture
    close(tubeReponse[1]);
    Reponse reponse[NF];
    for(int i = 0; i < NF; i++){
        ssize_t lus;
        lus = read(tubeReponse[0], &reponse[i], sizeof(Reponse));
        if(lus == -1){
            perror("ERROR read");
            exit(1);
        }
        printf("Client: je reçois %f du fournisseur %d\n",reponse[i].total, reponse[i].id);
    }
    close(tubeReponse[0]);
    Choix choix;
    //choix du gagnant
    int idGagnant = 0;
    float min = reponse[0].total;
    for(int i = 0; i < NF; i++){
        if(reponse[i].total <= min){
            idGagnant = reponse[i].id;
            min = reponse[i].total;
        }
    }
    choix.gagnant = idGagnant;
    choix.prix = min;
    printf("Client : je choisis le fournisseur %d avec un montant de %f\n", choix.gagnant, choix.prix);
    //le pere est producteur, il ecrit dans le tube de choix gagnant
    close(tubeChoix[0]);
    for (int i = 0; i < NF; i++){
        ssize_t ecrit;
        ecrit = write(tubeChoix[1], &choix, sizeof(Choix));
        if(ecrit == -1){
            perror("ERROR write");
            exit(1);
        }
    }
    close(tubeChoix[1]);

    //attende la fin de ces fils
    for(int i = 0; i < NF; i++){
            wait(NULL);
    }

    



    printf("Pere se termine");
    return 0;
}