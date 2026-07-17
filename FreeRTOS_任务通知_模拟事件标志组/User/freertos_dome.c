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
            printf("将bit0位置一\r\n");
            xTaskNotify(task2_handle,EVENTBIT_0,eSetBits);
        }
        if(key == KEY1_PRES)
        {
            printf("将bit1位置一\r\n");
            xTaskNotify(task2_handle,EVENTBIT_1,eSetBits);
        }
        vTaskDelay(10);
    }
    
    
}

void task2(void *pvParameters)
{
    uint32_t notify_val = 0, event_bit = 0;

    while(1)
    {
        /* 阻塞等待任务通知，收到通知后将当前通知值存入 notify_val
           参数说明：
           - 第1个 0：进入等待前不清除任何 bit
           - 第2个 0xFFFFFFFF：收到通知退出时，清除所有 bit
           - 第3个 &notify_val：用于接收通知值的缓冲区指针
           - 第4个 portMAX_DELAY：一直阻塞，直到收到通知 */
        xTaskNotifyWait(0, 0xFFFFFFFF, &notify_val, portMAX_DELAY);

        /* 检查 bit0 是否被 task1 置位，若是则累计到本地 event_bit */
        if(notify_val & EVENTBIT_0)
        {
            event_bit |= EVENTBIT_0;
        }

        /* 检查 bit1 是否被 task1 置位，若是则累计到本地 event_bit */
        if(notify_val & EVENTBIT_1)
        {
            event_bit |= EVENTBIT_1;
        }

        /* 当 bit0 和 bit1 都已经收到过，说明两个按键都按过了 */
        if(event_bit == (EVENTBIT_0 | EVENTBIT_1))
        {
            printf("任务通知模拟事件标志组接收成功\r\n");
            event_bit = 0;      // 清零累积状态，准备下一轮接收
        }
    }
}

