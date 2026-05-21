#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#define TAILLE_MSG 20

typedef struct{
    char message[20];
}Message;

/*
Écrire un programme dans lequel un processus père envoie à son fils un message un certain nombre 
de fois NE via un tube de communication. Le fils ne connaît pas NE et doit se terminer quand il ne 
pourra plus recevoir de messages. Le père doit se terminer en dernier. 
Le nombre NE d’envois à réaliser constitue le paramètre de cette application. 
Attention : Réfléchir au schéma de communication avant de coder. 

Exemple d’exécution : ./exo1 3 
// Le message est envoyé 3 fois au fils
 */ 

void fils(int tubeMessage[2]){
    //declare la struct de Message pour recuperer le message
    Message messageRecu;
    //le fils est consommateur
    //on ferme le tube en ecriture
    close(tubeMessage[1]);
    ssize_t octetsLus;
    //on lit le message
    while((octetsLus = read(tubeMessage[0],&messageRecu,sizeof(Message))) != 0){
        if(octetsLus == -1){
            perror("Error read");
            exit(1);
        }
        printf("\tFils - Recu de mon pere: %s\n",messageRecu.message);
        
    }
    //plus rien a lire on ferme le tube en lecture et termine
    close(tubeMessage[0]);
    printf("Fils - Je me termine\n");
    exit(0);
}

int main(int argc, char * argv[]){
    if(argc < 2){
        fprintf(stderr,"Usage: %s <NE>\n",argv[0]);
        exit(1);
    }
    int NE = atoi(argv[1]);
    if(NE == -1){
        perror("Error atoi");
        exit(1);
    }
    //creation du tube de communication
    int tubeMessage[2];

    if(pipe(tubeMessage) == -1){
        perror("Error pipe");
        exit(1);
    }
    //creation du fils
    pid_t pidFils;
    switch(pidFils = fork()){
        case -1:
            perror("Error fork");
            exit(1);
        case 0:
            fils(tubeMessage);
        default:
            break;
    }

    //pere envoie le message a son fils
    //rempli la struct message
    char message[] = "Je suis ton pere...";
    Message envoye;
    //strlen(message);
    strcpy(envoye.message,message);
    

    //pere es producteur
    //on ferme le tube de communication en mode lecture
    close(tubeMessage[0]);

    //on envoie le message tout les NS secondes
    for(int i = 0; i < NE; i++){
        printf("Pere - Message %d envoyé\n", i+1);
        if(write(tubeMessage[1],&envoye,sizeof(Message)) == -1){
            perror("Error write");
            exit(1);
        }
        //attente NS secondes
        sleep(2);
        
    }
    //int end = 0;
    //while(!end){
        //printf("Pere : Je travaille entre temps\n");
    //}
    //fin envoi message on ferme le tube en ecriture
    close(tubeMessage[1]);
    //On attend la fin du fils
    wait(NULL);
    printf("Pere - Je me termine en dernier\n");
    return 0;
}
