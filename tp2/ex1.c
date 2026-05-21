#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <signal.h>
#include <sys/wait.h>
#define TAILLE_MSG 20
volatile sig_atomic_t signalRecu = 0;
int NS;

typedef struct{
    char message[20];
    time_t temps;
}Message;

void handlerSIGALRM(int sig){
    if(sig == SIGALRM){
        signalRecu = 1;
    }
    //rebranche l'alarme
    //alarm(NS);
}

void fils(int tubeMessage[2]){
    //declare la struct de Message pour recuperer le message
    Message messageRecu;
    //le fils est consommateur
    //on ferme le tube en ecriture
    close(tubeMessage[1]);
    ssize_t octetsLus;
    int i = 0;//compteur de message
    //on lit le message
    while((octetsLus = read(tubeMessage[0],&messageRecu,sizeof(Message))) ){
        if(octetsLus == -1){
            perror("Error read");
            exit(1);
        }
        printf("Fils - Recu de mon pere: %s %d envoye a %s",messageRecu.message,i,ctime(&messageRecu.temps));
        i++;
        
    }
    close(tubeMessage[0]);
    printf("Fils - Je me termine\n");
    exit(0);
}

int main(int argc, char * argv[]){
    if(argc != 3){
        fprintf(stderr,"Usage: %s <NS secondes> <NE fois>\n",argv[0]);
        exit(1);
    }
    NS = atoi(argv[1]);
    int NE = atoi(argv[2]);
    if(NS <= 0 || NE <= 0){
    fprintf(stderr, "NS et NE doivent être positifs\n");
    exit(1);
}
    //creation du tube de communication
    int tubeMessage[2];

    if(pipe(tubeMessage) == -1){
        perror("Error pipe");
        exit(1);
    }

    //on protege le pere contre sigalarm
    struct sigaction action = {0};
    action.sa_handler = handlerSIGALRM;
    action.sa_flags = SA_RESTART;

    sigaction(SIGALRM, &action, NULL);

    //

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
    alarm(NS);
    int affiche = 0;
    for(int i = 0; i < NE; i++){
        while(!signalRecu){
            for(long j = 0; j < 5000000; j++){
                // travail vide
            }
            affiche++;
            if(affiche%100 == 0) printf("\t Pere: Je travaille un peu...\n");
        }
        //on sort de la boucle, on a reçu le signal
        //on envoie le message si on reçoit le signal
        time(&envoye.temps);
        if(write(tubeMessage[1],&envoye,sizeof(Message)) == -1){
                perror("Error write");
                exit(1);
        }
        signalRecu = 0;
        //on envoie le message
        printf("Pere - Message %d envoye\n",i+1);
        if(i < NE - 1){
            alarm(NS);
        }
    }
    close(tubeMessage[1]);
    //On attend la fin du fils
    while(wait(NULL) != -1);
    printf("Pere - Je me termine en dernier\n");
    return 0;
}
