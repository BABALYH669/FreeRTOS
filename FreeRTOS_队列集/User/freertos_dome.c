#include "./SYSTEM/usart/usart.h"
#include "./BSP/LED/led.h"
#include "./BSP/KEY/key.h"
#include "freertos_dome.h"
#include "./SYSTEM/delay/delay.h"

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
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

QueueSetHandle_t    queuest_handle;
QueueHandle_t       queue_handle;
QueueHandle_t       semphr_handle;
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
    //创建队列集,返回句柄
    queuest_handle = xQueueCreateSet( 2 );
    if(queuest_handle != NULL)
    {
        printf("队列集创建成功\r\n");
    }else printf("队列集创建失败\r\n");

    queue_handle = xQueueCreate( 1, sizeof(uint8_t) ); 
    if(queue_handle != NULL)
    {
        printf("队列创建成功\r\n");
    }else printf("队列创建失败\r\n");

    semphr_handle = xSemaphoreCreateBinary();
    if(semphr_handle != NULL)
    {
        printf("二值信号创建成功\r\n");
    }else printf("二值信号创建失败\r\n");

    //添加到队列集中
    xQueueAddToSet(queue_handle,queuest_handle);
    xQueueAddToSet(semphr_handle,queuest_handle);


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
            err = xQueueSend(queue_handle,&key,portMAX_DELAY);
            if(err == pdTRUE)
            {
                printf("队列写入成功\r\n");
            }else printf("队列写入失败\r\n");
        }else if(key == KEY1_PRES)
        {
            err = xSemaphoreGive(semphr_handle);
            if(err == pdTRUE)
            {
                printf("释放信号量成功\r\n");
            }else printf("释放信号量失败\r\n");
        }
        vTaskDelay(10);
    }
    
}

void task2(void *pvParameters)
{
    QueueSetMemberHandle_t member_handle;
    uint8_t key;
    while(1)
    {
        member_handle = xQueueSelectFromSet(queuest_handle,portMAX_DELAY);
        if(member_handle == queue_handle)
        {
            xQueueReceive(queue_handle,&key,portMAX_DELAY);
            printf("获取到数据的值为:%d\r\n",key);
        }else if(member_handle == semphr_handle)
        {
            xSemaphoreTake(semphr_handle,portMAX_DELAY);
            printf("获取信号量成功\r\n");
        }
    }
}

