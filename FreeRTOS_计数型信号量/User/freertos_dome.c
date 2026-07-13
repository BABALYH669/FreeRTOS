#include "./SYSTEM/usart/usart.h"
#include "./BSP/LED/led.h"
#include "./BSP/KEY/key.h"
#include "freertos_dome.h"
#include "./SYSTEM/delay/delay.h"

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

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
void start_task(void *pvParameters);
void task2(void *pvParameters);

SemaphoreHandle_t count_semphore_handle;

void freertos_dome(void)
{
    count_semphore_handle = xSemaphoreCreateCounting(100,100);
    if(count_semphore_handle != NULL)
    {
        printf("计数型信息量创建成功\r\n");
    }else printf("计数型信息量创建失败\r\n");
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
  
    vTaskDelete(NULL);
    taskEXIT_CRITICAL();
    
}

void task1(void *pvParameters)
{
    uint8_t key = 0;
    while (1)
    {
        key = key_scan(0);
        if(key == KEY0_PRES)
        {
            if(count_semphore_handle != NULL)//判断是否创建成功
            {
                xSemaphoreGive(count_semphore_handle);
            } 
        }
        vTaskDelay(10);
    }
    
}

void task2(void *pvParameters)
{
    BaseType_t err;
    while(1)
    {
        err = xSemaphoreTake(count_semphore_handle,portMAX_DELAY);
        if(err == pdTRUE)
        {
            printf("信号量的值为:%d\r\n",(int)uxSemaphoreGetCount(count_semphore_handle));
        }
        vTaskDelay(1000);
    }
}
