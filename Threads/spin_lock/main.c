#include <stdio.h>
#include <pthread.h>

int counter = 0;
pthread_spinlock_t spinlock;

void* increment(void* arg)
{
    for (long i = 0; i < 800000; i++)
    {
        pthread_spin_lock(&spinlock);   // LOCK

        counter++;

        pthread_spin_unlock(&spinlock); // UNLOCK
    }
    return NULL;
}

void* decrement(void* arg)
{
    for (long i = 0; i < 800000; i++)
    {
        pthread_spin_lock(&spinlock);

        counter--;

        pthread_spin_unlock(&spinlock);
    }
    return NULL;
}

int main()
{
    pthread_t t1, t2;

    pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);

    pthread_create(&t1, NULL, increment, NULL);
    pthread_create(&t2, NULL, decrement, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    pthread_spin_destroy(&spinlock);

    printf("Final counter = %d\n", counter);

    return 0;
}