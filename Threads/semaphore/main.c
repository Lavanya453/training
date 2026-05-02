#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

int counter = 0;   // shared resource
sem_t sem;

void* increment(void* arg)
{
    for (long i = 0; i < 800000; i++)
    {
        sem_wait(&sem);   // LOCK

        counter++;

        sem_post(&sem);   // UNLOCK
    }
    return NULL;
}

void* decrement(void* arg)
{
    for (long i = 0; i < 800000; i++)
    {
        sem_wait(&sem);

        counter--;

        sem_post(&sem);
    }
    return NULL;
}

int main()
{
    pthread_t t1, t2;

    sem_init(&sem, 0, 1);   // binary semaphore

    pthread_create(&t1, NULL, increment, NULL);
    pthread_create(&t2, NULL, decrement, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    sem_destroy(&sem);

    printf("Final counter = %d\n", counter);

    return 0;
}