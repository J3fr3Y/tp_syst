#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <sys/types.h>
#include <sys/wait.h>
#define CHOCO 60

time_t t;

void fils(int rang, int tube[2]){
    char chocolat;
    int nbChocolats = 0;
    int boites = 0;
    int tailleBoite = (rang + 1) * 6;
    //le fils est consommateur
    //on ferme le tube en écriture
    close(tube[1]);
    //on lit jusqu'a ce que le tube soit vide
    while(1){
        int nbLus = read(tube[0],&chocolat,1);
        if(nbLus == -1){
            perror("ERROR du read");
            exit(1);
        }else if(nbLus == 0){
            break;
        }
        //on a lut un token = chocolat
        //incremente le nb de chocolats
        nbChocolats++;
        //on verifie si on a completé une boite
        if(nbChocolats == tailleBoite){
            printf("Emballage %d : nouvelle boite de %d produite\n", rang, nbChocolats);
            boites++;
            //on remet a 0 les chocolats pour la prochaine boite
            nbChocolats = 0;;
        }
    }
    //ferme le tube en lecture
    close(tube[0]);
    printf("Emballage %d : j'ai produit %d boites de %d chocolats\n", rang, boites,tailleBoite);
    exit(0);
}

int main(int argc, char * argv[]){

    if(argc != 4){
        fprintf(stderr,"Nombre d'arguments incorrecte!\n");
        fprintf(stderr,"Usage: %s <nb fils> <nb fois> <nb secondes>\n", argv[0]);
        exit(1);
    }

    int NF = atoi(argv[1]);//nb fils
    int NB = atoi(argv[2]);//nb fois production de X chocolats
    int NS = atoi(argv[3]);//chaque Y secondes

    if(NB <= 0  || NF <= 0 || NS <= 0){
        fprintf(stderr,"NB, NF et NS doivent être des entiers positifs\n");
        exit(1);
    }
    //buffer
    char buffer = 'C';

    //le pere déclare un tube de communication
    int tubeChocolats[2];
    //creation du tube
    if(pipe(tubeChocolats) == -1){
        perror("ERROR pipe");
        exit(1);
    }

    //création des fils
    for (int i = 0; i < NF; i++)
    {
        switch(fork()){
            case -1:
                perror("ERROR du fork");
                exit(1);

            case 0:
                fils(i,tubeChocolats);

            default:
                break;
        }
    }

    //cas du pere le pere est producteur
    //on ferme le tube en lecture
    close(tubeChocolats[0]);
    //on ecrit dans NB fois dans le tube
    for(int i = 0; i < NB; i++){
        printf("Usine: je produis %d chocolats [%s] \n", CHOCO,(time(&t),ctime(&t)));
        for (int j = 0; j < CHOCO; j++){
            //écrit un token dans le tube == 1 chocolat
            if(write(tubeChocolats[1],&buffer,sizeof(char)) == -1){
                perror("ERROR du write");
                exit(1);
            }
        }
        //on s'endort NS second
        sleep(NS);

    }
    //on ferme le tube en écriture
    close(tubeChocolats[1]);
    //on attend la fin de chaque fils
    for (int i = 0; i < NF; i++){
        wait(NULL);
    }
    return 0;
}