#include "./SYSTEM/usart/usart.h"
#include "./BSP/LED/led.h"
#include "./BSP/KEY/key.h"
#include "freertos_dome.h"
#include "./SYSTEM/delay/delay.h"

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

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

#define TASK3_PRIO         4
#define TASK3_STACK_SIZE   128
TaskHandle_t task3_handle;
void start_task(void *pvParameters);
void task3(void *pvParameters);

//队列句柄
QueueHandle_t key_queue; //小数据句柄
QueueHandle_t big_date_queue;//大数据句柄
char buff[100] = {"我爱你宝宝,你是freeRTOS高手"};

void freertos_dome(void)
{
    //只用key0,key1长度为2. sizeof(uint8_t)是因为 key_scan是uint8_t
    key_queue = xQueueCreate( 2, sizeof(uint8_t) );//返回值句柄
    if(key_queue != NULL)
    {
        printf("队列key_queue创建成功\r\n");
    }else printf("队列key_queue创建失败\r\n");
    
    //只有一个数据地址,是数组类型
    big_date_queue = xQueueCreate( 1 , sizeof(char *));
    if(big_date_queue != NULL)
    {
        printf("队列big_date_queue创建成功\r\n");
    }else printf("队列big_date_queue创建失败\r\n");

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
                    (configSTACK_DEPTH_TYPE)    TASK3_STACK_SIZE,
                    (void *)                    NULL,
                    (UBaseType_t)               TASK3_PRIO,
                    (TaskHandle_t * )           &task3_handle ); 
    
    vTaskDelete(NULL);
    taskEXIT_CRITICAL();
    
}

void task1(void *pvParameters)
{
    uint8_t key = 0;
    char *buf;
    buf = buff;
    BaseType_t err = 0;
    while (1)
    {
        //扫描按键按下,把值传给key
        key = key_scan(0);
        if(key == KEY0_PRES || key == KEY1_PRES)
        {
            err = xQueueSend( key_queue, &key, portMAX_DELAY );//把接收到的值写入key_queue中
            if(err != pdTRUE)
            {
                printf("队列写入失败\r\n");
            }
        }else if (key == WKUP_PRES)
        {
            err = xQueueSend( big_date_queue, &buf, portMAX_DELAY );
            if(err != pdTRUE)
            {
                printf("队列写入失败\r\n");
            }
        }
        vTaskDelay(10);
    }
    
}

void task2(void *pvParameters)
{
    uint8_t key = 0;
    BaseType_t err = 0;
    while(1)
    {
        err = xQueueReceive( key_queue,&key,portMAX_DELAY );
        if(err == pdFALSE)
        {
            printf("读取失败\r\n");
        }else
        {
            printf("读取key_queue成功,key_queue=%d\r\n",key);
        }
        
    }
}

void task3(void *pvParameters)
{
    char *buf;
    BaseType_t err = 0;
    while(1)
    {
        err = xQueueReceive( big_date_queue,&buf,portMAX_DELAY );
        if(err == pdFALSE)
        {
            printf("读取失败\r\n");
        }else
        {
            printf("读取big_date_queue成功,big_date_queue=%s\r\n",buf);
        }
        
    }
    
}
