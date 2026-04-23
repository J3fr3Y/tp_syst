#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>

/* Écrire  une  application  dans  laquelle  un  processus  boucle  indéfiniment  en  affichant,  toutes  les 
secondes, un message contenant son identifiant (utiliser la fonction sleep() pour temporiser). Lorsque 
le signal SIGUSR1 lui parviendra, il affichera le message « SIGUSR1 reçu par le processus de n° <pid> » 
avant de continuer sa boucle d’affichage normale. 
Exécuter cette application plusieurs fois pour vérifier ce qu’il se passe en envoyant de temps en 
temps le signal SIGUSR1 à l’aide de la commande shell kill depuis un autre terminal (ou depuis le 
même terminal si vous exécutez l’application en arrière-plan). 
Exemple d’exécution : ./exo1  
*/

void handlerSIGUSR1(int signum){
    if(signum == SIGUSR1){
        printf(">>SIGUSR1 reçu par le processus de n⁰ %d\n", getpid());
    }
}

int main(void){
    time_t t;
    //init la struct sigaction
    struct sigaction action = {0};
    action.sa_handler = handlerSIGUSR1;

    //protege contre le signal SIGUSR1
    sigaction(SIGUSR1,&action,NULL);

    //boucle
    while(1){
        printf("Je suis le processus %d %s",getpid(),(time(&t),ctime(&t)));
        sleep(1);
    }
    return 0;

}