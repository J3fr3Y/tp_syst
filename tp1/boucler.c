#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>


/*
Écrire une application (qui sera nommée boucler) qui affiche un message, toutes les NBS secondes 
(utiliser la fonction sleep() pour temporiser), un certain nombre NBF de fois. NBS et NBF sont les 
paramètres de cette application.  
Exécuter cette application pour vérifier son comportement y compris le fait que les paramètres sont 
fournis à l’appel. 

Exemple d’exécution : ./boucler 3 5 
Afficher 5 fois toutes les 3 secondes
*/

int main(int argc, char * argv[]){
    if(argc < 3){
        fprintf(stderr,"Nombre incorrecte de parametres\n");
        fprintf(stderr,"Usage:%s <NBS secondes> <NBF fois>\n",argv[0]);
        exit(1);
    }
    time_t t;

    int NBS = atoi(argv[1]);
    int NBF = atoi(argv[2]);

    if(NBS < 0 || NBF < 0){
        fprintf(stderr,"NBS et NBF doivent etres des entiers positifs\n");
        exit(1);
    }

    for(int i = 0; i < NBF; i++){
        printf("Mon numero est %d , il est %s", getpid(), (time(&t),ctime(&t)));
        sleep(NBS);
    }

    return 0;
}