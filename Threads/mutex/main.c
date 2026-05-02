#include <stdio.h>
#include <pthread.h>
#include <stdatomic.h>
atomic_int counter=0;
//int counter = 0;  // shared resource
 
pthread_mutex_t lock;
void* increment(void* arg)
{
    for (long i = 0; i < 800000; i++)
    {
      //  pthread_mutex_lock(&lock);
        counter++;   // NOT atomic
       // pthread_mutex_unlock(&lock);
    }
    return NULL;
}
void* decrement(void* arg)
{
    for (long i = 0; i < 800000; i++)
    {
        //pthread_mutex_lock(&lock);
        counter--;   // NOT atomic
        //pthread_mutex_unlock(&lock);
    }
    return NULL;
}
 
int main()
{
    pthread_t t1, t2;
    pthread_mutex_init(&lock, NULL);
    pthread_create(&t1, NULL, increment, NULL);
    pthread_create(&t2, NULL, decrement, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_mutex_destroy(&lock);
    printf("Final counter = %d\n", counter);
    return 0;
 
}
