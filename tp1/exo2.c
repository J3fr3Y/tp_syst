#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>
#include <sys/wait.h>

/* En  vous  inspirant  de  l’exercice  précédent,  écrire  une  application  dans  laquelle  le  père  crée  un 
processus fils qui bouclera indéfiniment en affichant, toutes les secondes, un message l’identifiant 
et en affichant un message spécifique lorsque le signal SIGINT lui parvient.  
Faire en sorte que le père se termine lorsque son fils se termine effectivement (et non avant). 
 
Exécuter l’application plusieurs fois – en envoyant SIGINT par appui des touches Ctrl-C – pour vérifier 
son bon fonctionnement. 
*/

volatile sig_atomic_t fin = 0;

void handlerSIGINT(int signum){
    if(signum == SIGINT){
        printf(">>SIGINT reçu par le processus %d\n",getpid());
        fin = 1;
    }
}


void fils(){
     //On init la struct sigaction pour le fils
    struct sigaction action = {0};
    action.sa_handler = handlerSIGINT;

    sigaction(SIGINT,&action,NULL);

    //boucle indef
    time_t t;
    while(!fin){
        printf("Mon numero est %d , il est %s", getpid(), (time(&t),ctime(&t)));
        sleep(1);
    }
    printf("Je suis le fils %d, je me finis\n", getpid());
    exit(0);
}

int main (){
    //pere crée le processus fils
    pid_t pidFils;

    //On init la struct sigaction
    struct sigaction action = {0};
    action.sa_handler = SIG_IGN;
    action.sa_flags = SA_RESTART; // pour que wait reprenne

    sigaction(SIGINT, &action, NULL);
    printf("Je suis le pere %d, j'ignore SIGINT\n",getpid());

    switch (pidFils = fork())
    {
    case -1:
        perror("ERROR fork");
        exit(1);

    case 0:
        fils();
    
    default:
        break;
    }

    //attente du fils
    int  cr;
    pidFils = wait(&cr);
    if(WIFEXITED(cr)){
        printf("Je suis le pere %d , mon fils %d est fini normalement avec le code retour %d\n", getpid(), pidFils, WEXITSTATUS(cr));
    }else if(WIFSIGNALED(cr)){
        printf("Je suis le pere %d , mon fils %d est fini n'est pas fini normalement, il a reçu un signal non masqué. Code retour %d\n", getpid(), pidFils, WEXITSTATUS(cr));
    }
    
    printf("Je suis le pere %d, je finis\n",getpid());
    return 0;
}


