#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>

int NF;
int NM;

void fils(int rang){
    for(int i = 0; i < NM; i++){
        printf("Activite rang %d : identifiant = %d\n", rang, getpid());
    }
    exit(rang);
    
}

int main(int argc, char ** argv){
    if(argc != 3){
        fprintf(stderr,"Nombre incorrecte de parametres!\n");
        fprintf(stderr,"Usage: %s <Nb fils> <Nb affichage>\n",argv[0]);
        exit(1);
    }
    //conversion de parametres en int
    NF = atoi(argv[1]);
    NM = atoi(argv[2]);

    if(NF <= 0 || NM <= 0){
        fprintf(stderr,"NF et NM doivent être des entiers positifs\n");
        exit(1);
    }
    //tableau de process fils
    pid_t pFils[NF];

    //création des NF fils par le process pere
    for(int i = 0; i < NF;i++){
        switch(pFils[i] = fork()){
            case -1:
                perror("ERROR fork");
                exit(1);
            case 0:
                fils(i);
            default:
                break;
        }
    }
    //attende des fils
    int statusFils;
    for(int i = 0; i < NF;i++){
        
        pid_t filsTermine = wait(&statusFils);
        if(filsTermine == -1){
            perror("ERROR du wait");
            exit(1);
        }
        //verifie que le fils est bien terminé
        if(WIFEXITED(statusFils)){
            //processus pere affiche les informations retournée au fur et a mesure
            printf("Valeur retournee par le fils %d = %d\n",filsTermine,WEXITSTATUS(statusFils));
        }else{
            printf("Le fils %d ne s'est pas terminé normalement", filsTermine);
        }
    }
    return(0);
}