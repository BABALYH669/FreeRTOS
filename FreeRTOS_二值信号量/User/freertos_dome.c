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

SemaphoreHandle_t semphore_handle;

void freertos_dome(void)
{
    semphore_handle = xSemaphoreCreateBinary();
    if(semphore_handle != NULL)
    {
        printf("二值信息量创建成功\r\n");
    }else printf("二值信息量创建失败\r\n");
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
    BaseType_t err;
    while (1)
    {
        key = key_scan(0);
        if(key == KEY0_PRES)
        {
            if(semphore_handle != NULL)//判断是否创建成功
            {
                err = xSemaphoreGive(semphore_handle);
                if(err == pdPASS)
                {
                    printf("释放信号量成功\r\n");
                }else printf("释放信号量失败\r\n");
            } 
        }
        vTaskDelay(10);
    }
    
}

void task2(void *pvParameters)
{
    uint32_t i = 0;
    BaseType_t err;
    while(1)
    {
        err = xSemaphoreTake(semphore_handle,1000);
        if(err == pdTRUE)
        {
            printf("获取信号量成功\r\n");
        }else printf("已超时%d\r\n",++i);
    }
}
