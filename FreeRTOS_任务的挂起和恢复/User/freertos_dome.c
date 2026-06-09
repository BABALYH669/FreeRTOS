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
    uint32_t task1_num = 0;
    while(1)
    {
        printf("task1_num = %d\r\n",++task1_num);
        LED0_TOGGLE();
        vTaskDelay(500);
    }
}

void task2(void *pvParameters)
{
    uint32_t task2_num = 0;
    while(1)
    {
        printf("task2_num = %d\r\n",++task2_num);
        LED1_TOGGLE();
        vTaskDelay(500);
    }
}

void task3(void *pvParameters)
{
    uint8_t key = 0;
    static uint8_t press_count_key0 = 0;   // KEY0 按下次数
    static uint8_t press_count_key1 = 0;   // KEY1 按下次数

    while(1)
    {
        key = key_scan(0);

        /* ========== KEY0 按下：计数并挂起 ========== */
        if(key == KEY0_PRES)
        {
            press_count_key0++;                 // 计数 +1
            if(press_count_key0 > 2)            // 超过 2 次循环回 1
            {
                press_count_key0 = 1;
            }

            /* 根据当前计数，立刻执行对应操作（只做一次） */
            if(press_count_key0 == 1)
            {
                if(task1_handle != NULL)
                {
                    printf("挂起task1\r\n");
                    vTaskSuspend(task1_handle);
                }
            }
            else if(press_count_key0 == 2)
            {
                if(task2_handle != NULL)
                {
                    printf("挂起task2\r\n");
                    vTaskSuspend(task2_handle);
                }
            }
        }
        /* ========== KEY1 按下：计数并恢复 ========== */
        else if(key == KEY1_PRES)
        {
            press_count_key1++;
            if(press_count_key1 > 2)
            {
                press_count_key1 = 1;
            }

            /* 根据当前计数，立刻执行对应操作（只做一次） */
            if(press_count_key1 == 1)
            {
                if(task1_handle != NULL)
                {
                    printf("恢复task1\r\n");
                    vTaskResume(task1_handle);
                }
            }
            else if(press_count_key1 == 2)
            {
                if(task2_handle != NULL)
                {
                    printf("恢复task2\r\n");
                    vTaskResume(task2_handle);
                }
            }
        }

        vTaskDelay(10);
    }
}
