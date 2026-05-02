// server.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include "common.h"

shm_data *shm_ptr;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

double evaluate(char *expr) {
    double a, b;
    char op;

    sscanf(expr, "%lf %c %lf", &a, &op, &b);

    switch(op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return (b != 0) ? a / b : 0;
        default: return 0;
    }
}

void* worker_thread(void* arg) {
    pthread_mutex_lock(&lock);

    printf("[SERVER] Processing: %s\n", shm_ptr->expression);

    shm_ptr->result = evaluate(shm_ptr->expression);
    shm_ptr->status = 2;

    pthread_mutex_unlock(&lock);

    return NULL;
}

int main() {
    int shmid = shmget(SHM_KEY, sizeof(shm_data), IPC_CREAT | 0666);
    shm_ptr = (shm_data*) shmat(shmid, NULL, 0);

    int msgid = msgget(MSG_KEY, IPC_CREAT | 0666);

    msg_buffer msg;

    printf("[SERVER] Running...\n");

    while (1) {
        msgrcv(msgid, &msg, sizeof(msg) - sizeof(long), 1, 0);

        if (msg.msg_type == 1) {
            pthread_t tid;
            pthread_create(&tid, NULL, worker_thread, NULL);
            pthread_detach(tid);
        }
    }

    return 0;
}