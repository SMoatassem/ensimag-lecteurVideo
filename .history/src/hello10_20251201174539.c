#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>

pthread_cond_t c = PTHREAD_COND_INITIALIZER;
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;


int cpt = 0;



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

void* incrementer()
{
    pthread_mutex_lock(&m);
    cpt++;
    if (cpt == 10){
        pthread_cond_signal(&c);
    }
    start();
    pthread_mutex_unlock(&m);

    return NULL;
}

void* attendre()
{
    while(cpt != 10){
        pthread_cond_wait(&c, &m);
    }
    finish();

    return NULL;
}

int main(void)
{
    pthread_mutex_init(&m, NULL);
    pthread_cond_init(&c, NULL);
    pthread_t t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
    cpt = 0;
    pthread_create(&t11, NULL, &attendre, NULL);
    
    pthread_create(&t1, NULL, &incrementer, NULL);
    pthread_create(&t2, NULL, &incrementer, NULL);
    pthread_create(&t3, NULL, &incrementer, NULL);
    pthread_create(&t4, NULL, &incrementer, NULL);
    pthread_create(&t5, NULL, &incrementer, NULL);
    pthread_create(&t6, NULL, &incrementer, NULL);
    pthread_create(&t7, NULL, &incrementer, NULL);
    pthread_create(&t8, NULL, &incrementer, NULL);
    pthread_create(&t9, NULL, &incrementer, NULL);
    pthread_create(&t10, NULL, &incrementer, NULL);
    pthread_join(t11, NULL);
    
    return 0;
}