#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main()
{
    int fd[2];
    pipe(fd);

    int pid = fork();

    if (pid > 0)   // Parent process
    {
        close(fd[0]);  // Close read end

        int a, b;
        char op;

        printf("Enter: a operator b (e.g. 10 + 5): ");
        scanf("%d %c %d", &a, &op, &b);

        // send data
        write(fd[1], &a, sizeof(a));
        write(fd[1], &b, sizeof(b));
        write(fd[1], &op, sizeof(op));

        close(fd[1]);
    }
    else if (pid == 0)  // Child process
    {
        close(fd[1]);  // Close write end

        int a, b, result;
        char op;

        // receive data
        read(fd[0], &a, sizeof(a));
        read(fd[0], &b, sizeof(b));
        read(fd[0], &op, sizeof(op));

        // calculator logic
        switch(op)
        {
            case '+': result = a + b; break;
            case '-': result = a - b; break;
            case '*': result = a * b; break;
            case '/': result = (b != 0) ? a / b : 0; break;
            default:
                printf("Invalid operator\n");
                exit(1);
        }

        printf("Result = %d\n", result);

        close(fd[0]);
    }

    return 0;
}