
// creating the context where race condition can happen below there is code to protect the critical section

#include "FreeRTOS.h"
#include "task.h"
#include <stdio.h>

volatile int counter = 0;   // shared resource

// Increment Task
void vIncrementTask(void *pvParameters)
{
    while (1)
    {
        int temp = counter;   // read
        temp = temp + 1;      // modify

        vTaskDelay(1);        // force context switch (IMPORTANT)

        counter = temp;       // write

        printf("INC Task: counter = %d\n", counter);

        vTaskDelay(100);
    }
}

// Decrement Task
void vDecrementTask(void *pvParameters)
{
    while (1)
    {
        int temp = counter;   // read
        temp = temp - 1;      // modify

        vTaskDelay(1);        // force context switch

        counter = temp;       // write

        printf("DEC Task: counter = %d\n", counter);

        vTaskDelay(100);
    }
}

int main(void)
{
    xTaskCreate(vIncrementTask, "INC", 1000, NULL, 1, NULL);
    xTaskCreate(vDecrementTask, "DEC", 1000, NULL, 1, NULL);

    vTaskStartScheduler();

    while (1);
}

/*  Avoiding the race condition using Mutex
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include <stdio.h>

volatile int counter = 0;
SemaphoreHandle_t xMutex;

// Increment Task
void vIncrementTask(void *pvParameters)
{
    while (1)
    {
        xSemaphoreTake(xMutex, portMAX_DELAY);   // LOCK

        int temp = counter;
        temp = temp + 1;
        counter = temp;

        printf("INC Task: counter = %d\n", counter);

        xSemaphoreGive(xMutex);   // UNLOCK

        vTaskDelay(100);
    }
}

// Decrement Task
void vDecrementTask(void *pvParameters)
{
    while (1)
    {
        xSemaphoreTake(xMutex, portMAX_DELAY);   // LOCK

        int temp = counter;
        temp = temp - 1;
        counter = temp;

        printf("DEC Task: counter = %d\n", counter);

        xSemaphoreGive(xMutex);   // UNLOCK

        vTaskDelay(100);
    }
}

int main(void)
{
    xMutex = xSemaphoreCreateMutex();

    xTaskCreate(vIncrementTask, "INC", 1000, NULL, 1, NULL);
    xTaskCreate(vDecrementTask, "DEC", 1000, NULL, 1, NULL);

    vTaskStartScheduler();

    while (1);
}
*/