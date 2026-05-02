#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>

// Message structure
struct msg_buffer {
    long msg_type;
    int a;
    int b;
    char op;
};

int main()
{
    key_t key;
    int msgid;

    // Generate unique key
    key = ftok("progfile", 65);

    // Create message queue
    msgid = msgget(key, 0666 | IPC_CREAT);

    int pid = fork();

    if (pid > 0)   // Parent → Sender
    {
        struct msg_buffer message;

        message.msg_type = 1;

        printf("Enter: a operator b (e.g. 10 + 5): ");
        scanf("%d %c %d", &message.a, &message.op, &message.b);

        // Send message
        msgsnd(msgid, &message, sizeof(message) - sizeof(long), 0);

        printf("Data sent to child process\n");
    }
    else if (pid == 0)   // Child → Receiver
    {
        struct msg_buffer message;
        int result;

        // Receive message
        msgrcv(msgid, &message, sizeof(message) - sizeof(long), 1, 0);

        // Calculator logic
        switch(message.op)
        {
            case '+': result = message.a + message.b; break;
            case '-': result = message.a - message.b; break;
            case '*': result = message.a * message.b; break;
            case '/': result = (message.b != 0) ? message.a / message.b : 0; break;
            default:
                printf("Invalid operator\n");
                exit(1);
        }

        printf("Result = %d\n", result);

        // Remove message queue
        msgctl(msgid, IPC_RMID, NULL);
    }

    return 0;
}