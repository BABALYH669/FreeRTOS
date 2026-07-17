#include "./SYSTEM/usart/usart.h"
#include "./BSP/LED/led.h"
#include "./BSP/KEY/key.h"
#include "freertos_dome.h"
#include "./SYSTEM/delay/delay.h"

#include "FreeRTOS.h"
#include "task.h"
#include "event_groups.h"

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

EventGroupHandle_t eventgroup_handle;

#define EVENTBIT_0 (1 << 0)
#define EVENTBIT_1 (1 << 1)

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
    eventgroup_handle = xEventGroupCreate ();
    if(eventgroup_handle != NULL)
    {
        printf("事件标志组创建成功\r\n");
    }else printf("事件标志组创建失败\r\n");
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
            xEventGroupSetBits( eventgroup_handle, EVENTBIT_0);
        }else if(key == KEY1_PRES)
        {
            xEventGroupSetBits( eventgroup_handle, EVENTBIT_1);
        }
        vTaskDelay(10);
    }
    
    
}

void task2(void *pvParameters)
{
    EventBits_t event_bit = 0;
    while(1)
    {
        event_bit = xEventGroupWaitBits( eventgroup_handle,
                            EVENTBIT_0 | EVENTBIT_1,
                            pdTRUE,
                            pdFALSE,
                            portMAX_DELAY );
        printf("等待到的事件标志位值为:%#x\r\n",event_bit);
    }
}

