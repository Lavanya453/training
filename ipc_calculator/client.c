// client.c
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "common.h"

shm_data *shm_ptr;

int main() {
    int shmid = shmget(SHM_KEY, sizeof(shm_data), 0666);
    shm_ptr = (shm_data*) shmat(shmid, NULL, 0);

    int msgid = msgget(MSG_KEY, 0666);

    msg_buffer msg;
    msg.msg_type = 1;

    shm_ptr->status = 0;

    printf("Enter expression (e.g. 10 + 20): ");
    fgets(shm_ptr->expression, sizeof(shm_ptr->expression), stdin);

    shm_ptr->status = 1;

    msg.request_id = 1;
    msgsnd(msgid, &msg, sizeof(msg) - sizeof(long), 0);

    while (shm_ptr->status != 2);

    printf("Result = %.2f\n", shm_ptr->result);

    return 0;
}