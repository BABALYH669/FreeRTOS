#include "./SYSTEM/usart/usart.h"
#include "./BSP/LED/led.h"
#include "./BSP/KEY/key.h"
#include "freertos_dome.h"

#include "FreeRTOS.h"
#include "task.h"


#define START_TASK_PRIO         1
#define START_TASK_STACK_SIZE   128
TaskHandle_t start_task_handle;
void freertos_dome(void);

#define TASK1_PRIO         2
#define TASK1_STACK_SIZE   128
TaskHandle_t task1_handle;
void start_task(void *pvParameters);
void task1(void *pvParameters);

#define TASK2_PRIO         3
#define TASK2_STACK_SIZE   128
TaskHandle_t task2_handle;
void task2(void *pvParameters);

#define TASK3_PRIO         4
#define TASK3_STACK_SIZE   128
TaskHandle_t task3_handle;
void task3(void *pvParameters);

void freertos_dome(void)
{
    xTaskCreate(    (TaskFunction_t)            start_task,
                    (char *)                    "start_task", 
                    (configSTACK_DEPTH_TYPE)    START_TASK_STACK_SIZE,
                    (void *)                    NULL,
                    (UBaseType_t)               START_TASK_PRIO,
                    (TaskHandle_t * )           &start_task_handle );
    vTaskStartScheduler();
}

void start_task(void *pvParameters)
{
    taskENTER_CRITICAL();
    xTaskCreate(    (TaskFunction_t)            task1,
                    (char *)                    "task1", 
                    (configSTACK_DEPTH_TYPE)    TASK1_STACK_SIZE,
                    (void *)                    NULL,
                    (UBaseType_t)               TASK1_PRIO,
                    (TaskHandle_t * )           &task1_handle );
    
    xTaskCreate(    (TaskFunction_t)            task2,
                    (char *)                    "task2", 
                    (configSTACK_DEPTH_TYPE)    TASK2_STACK_SIZE,
                    (void *)                    NULL,
                    (UBaseType_t)               TASK2_PRIO,
                    (TaskHandle_t * )           &task2_handle );

    xTaskCreate(    (TaskFunction_t)            task3,
                    (char *)                    "task3", 
                    (configSTACK_DEPTH_TYPE)    TASK2_STACK_SIZE,
                    (void *)                    NULL,
                    (UBaseType_t)               TASK3_PRIO,
                    (TaskHandle_t * )           &task3_handle );
    taskEXIT_CRITICAL();
    vTaskDelete(NULL);
}

void task1(void *pvParameters)
{
    while(1)
    {
        printf("task1正在运行\r\n");
        LED0_TOGGLE();
        vTaskDelay(500);
    }
}

void task2(void *pvParameters)
{
    while(1)
    {
        printf("task2正在运行\r\n");
        LED1_TOGGLE();
        vTaskDelay(500);
    }
}

void task3(void *pvParameters)
{
    uint8_t key = 0;
    while(1)
    {
        printf("task3正在运行\r\n");
        key = key_scan(0);
        if(key == KEY0_PRES)
        {
            if(task1_handle != NULL)
            {
            printf("删除task1任务\r\n");
            vTaskDelete(task1_handle);
            task1_handle = NULL;
            }
        }
        vTaskDelay(10);
    }
}
