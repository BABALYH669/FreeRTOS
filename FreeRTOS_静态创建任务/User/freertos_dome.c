#include "./SYSTEM/usart/usart.h"
#include "./BSP/LED/led.h"
#include "./BSP/KEY/key.h"
#include "freertos_dome.h"

#include "FreeRTOS.h"
#include "task.h"
/****************************************************************** */
/*FreeRTOS配置*/
#define START_TASK_PRIO         1
#define START_TASK_STACK_SIZE   128
TaskHandle_t start_task_handle;
StackType_t  start_task_stack[START_TASK_STACK_SIZE];
StaticTask_t start_tcb;
void freertos_dome(void);

#define TASK1_PRIO         2
#define TASK1_STACK_SIZE   128
TaskHandle_t task1_handle;
StackType_t  task1_stack[START_TASK_STACK_SIZE];
StaticTask_t task1_tcb;
void start_task(void *pvParameters);
void task1(void *pvParameters);

#define TASK2_PRIO         3
#define TASK2_STACK_SIZE   128
TaskHandle_t task2_handle;
StackType_t  task2_stack[START_TASK_STACK_SIZE];
StaticTask_t task2_tcb;
void task2(void *pvParameters);

#define TASK3_PRIO         4
#define TASK3_STACK_SIZE   128
TaskHandle_t task3_handle;
StackType_t  task3_stack[START_TASK_STACK_SIZE];
StaticTask_t task3_tcb;
void task3(void *pvParameters);
/****************************************************************** */
/* 空闲任务配置 */
StaticTask_t    idel_task_tcb;
StackType_t     idel_task_stack[configMINIMAL_STACK_SIZE];

/* 软件定时器任务配置 */
StaticTask_t    timer_task_tcb;
StackType_t     timer_task_stack[configMINIMAL_STACK_SIZE];

/* 空闲任务内存分配 */
void vApplicationGetIdleTaskMemory(     StaticTask_t ** ppxIdleTaskTCBBuffer,
                                        StackType_t ** ppxIdleTaskStackBuffer,
                                        uint32_t * pulIdleTaskStackSize )
{
    * ppxIdleTaskTCBBuffer = &idel_task_tcb;
    * ppxIdleTaskStackBuffer = idel_task_stack;
    * pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
}

/* 软件定时器内存分配 */
void vApplicationGetTimerTaskMemory(     StaticTask_t ** ppxTimerTaskTCBBuffer,
                                         StackType_t ** ppxTimerTaskStackBuffer,
                                         uint32_t * pulTimerTaskStackSize )
{
    * ppxTimerTaskTCBBuffer = &timer_task_tcb;
    * ppxTimerTaskStackBuffer = timer_task_stack;
    * pulTimerTaskStackSize = configMINIMAL_STACK_SIZE;
}
/****************************************************************** */
void freertos_dome(void)
{
    start_task_handle = xTaskCreateStatic(              (TaskFunction_t)    start_task,
                                    (char *)            "start_task", 
                                    (uint32_t)          START_TASK_STACK_SIZE,
                                    (void *)            NULL,
                                    (UBaseType_t)       START_TASK_PRIO,
                                    (StackType_t *)     start_task_stack,
                                    (StaticTask_t *)    &start_tcb );
    vTaskStartScheduler();
}

void start_task(void *pvParameters)
{
    taskENTER_CRITICAL();
    task1_handle = xTaskCreateStatic(              (TaskFunction_t)    task1,
                                    (char *)            "task1", 
                                    (uint32_t)          TASK1_STACK_SIZE,
                                    (void *)            NULL,
                                    (UBaseType_t)       TASK1_PRIO,
                                    (StackType_t *)     task1_stack,
                                    (StaticTask_t *)    &task1_tcb );

    task2_handle = xTaskCreateStatic(              (TaskFunction_t)    task2,
                                    (char *)            "task2", 
                                    (uint32_t)          TASK2_STACK_SIZE,
                                    (void *)            NULL,
                                    (UBaseType_t)       TASK2_PRIO,
                                    (StackType_t *)     task2_stack,
                                    (StaticTask_t *)    &task2_tcb );
                                    
    task3_handle = xTaskCreateStatic(              (TaskFunction_t)    task3,
                                    (char *)            "task3", 
                                    (uint32_t)          TASK3_STACK_SIZE,
                                    (void *)            NULL,
                                    (UBaseType_t)       TASK3_PRIO,
                                    (StackType_t *)     task3_stack,
                                    (StaticTask_t *)    &task3_tcb );                                
    taskEXIT_CRITICAL();
    vTaskDelete(start_task_handle);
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
