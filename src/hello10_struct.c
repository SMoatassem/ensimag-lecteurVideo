#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct{
    pthread_cond_t c;
    pthread_mutex_t m;
    int cpt;
}moniteur;




void* start()
{
    printf("Hello World!\n");
    return NULL;
}



void* finish()
{
    printf("Done!\n");

    return NULL;
}

void* incrementer(void* monit)
{
    pthread_mutex_lock(&(((moniteur*) monit)->m));
    ((moniteur*) monit)->cpt++;
    start();

    if (((moniteur*) monit)->cpt == 10){
        pthread_cond_signal(&(((moniteur*) monit)->c));
    }
    pthread_mutex_unlock(&(((moniteur*) monit)->m)); 
    /*
    On relache le mutex après start pour qu'il
    y ait une séquentialité entre les printf des threads
    */
    return NULL;
}

void* attendre(void* monit)
{
    /*
    On utilise un mutex ici pour ne pas avoir
    une incrémentation par incrementer et un
    signal alors qu'on est pas encore arriver
    au pthread_cond_wait
    */

    pthread_mutex_lock(&(((moniteur*) monit)->m));

    /*
    Le while est du au fait que la spécification
    POSIX dit que pthread_cond_wait peut se 
    réveiller même sans signal (spurious wakeup)
    par le kernel ou interruption etc
    */
    while(((moniteur*) monit)->cpt != 10){
        pthread_cond_wait(&(((moniteur*) monit)->c), &(((moniteur*) monit)->m));
    }
    finish();

    pthread_mutex_unlock(&(((moniteur*) monit)->m));
    return NULL;
}

int main(void)
{
    moniteur* monit = malloc(sizeof(moniteur));


    monit->cpt = 0;
    pthread_mutex_init(&(monit->m), NULL);
    pthread_cond_init(&(monit->c), NULL);

    pthread_t t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
    pthread_create(&t11, NULL, &attendre, monit);

    pthread_create(&t1, NULL, &incrementer, monit); pthread_create(&t2, NULL, &incrementer, monit);
    pthread_create(&t3, NULL, &incrementer, monit); pthread_create(&t4, NULL, &incrementer, monit);
    pthread_create(&t5, NULL, &incrementer, monit); pthread_create(&t6, NULL, &incrementer, monit);
    pthread_create(&t7, NULL, &incrementer, monit); pthread_create(&t8, NULL, &incrementer, monit);
    pthread_create(&t9, NULL, &incrementer, monit); pthread_create(&t10, NULL, &incrementer, monit);
    pthread_join(t11, NULL); pthread_join(t1, NULL); pthread_join(t2, NULL);
    pthread_join(t3, NULL); pthread_join(t4, NULL); pthread_join(t5, NULL);
    pthread_join(t6, NULL); pthread_join(t7, NULL); pthread_join(t8, NULL);
    pthread_join(t9, NULL); pthread_join(t10, NULL);
    /*
    Il faut attendre également t1 .. t10
    car sinon on risque que l'un soit toujours
    dans la fonction incrementer après avoir réveillé
    t11
    */ 
    
     
    free(monit);
    return 0;
}