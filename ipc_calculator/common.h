// common.h
#ifndef COMMON_H
#define COMMON_H

#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/msg.h>
#include <pthread.h>

#define SHM_KEY 0x1234
#define MSG_KEY 0x5678

#define SHM_SIZE 1024

typedef struct {
    int request_id;
    char expression[256];
    double result;
    int status;   // 0 = free, 1 = pending, 2 = done
} shm_data;

typedef struct {
    long msg_type;
    int request_id;
} msg_buffer;

#endif