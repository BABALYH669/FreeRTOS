/**
 ****************************************************************************************************
 * @file        main.c
 * @brief       FreeRTOS + HAL 最小模板
 * @note        STM32F103ZET6 | 72MHz | FreeRTOS V10.4.6
 ****************************************************************************************************
 */

#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/LED/led.h"
#include "FreeRTOS.h"
#include "task.h"

/* LED闪烁任务 */
#define LED_TASK_PRIO   2
#define LED_STK_SIZE    128
TaskHandle_t LEDTask_Handler;
void led_task(void *pvParameters);


int main(void)
{
    HAL_Init();                         /* 初始化HAL库 */
    NVIC_SetPriorityGrouping(0);        /* FreeRTOS要求所有4位均为抢占优先级 */
    sys_stm32_clock_init(RCC_PLL_MUL9); /* 设置时钟, 72Mhz */
    delay_init(72);                     /* 延时初始化 */
    led_init();                         /* 初始化LED */

    /* 创建LED闪烁任务 */
    xTaskCreate((TaskFunction_t)led_task,
                (const char*)"led_task",
                (uint16_t)LED_STK_SIZE,
                (void*)NULL,
                (UBaseType_t)LED_TASK_PRIO,
                (TaskHandle_t*)&LEDTask_Handler);

    vTaskStartScheduler();              /* 启动调度器, 永不返回 */

    while (1);                          /* 不应到达此处 */
}


/**
 * @brief LED闪烁任务: LED0和LED1交替亮灭, 周期1s
 */
void led_task(void *pvParameters)
{
    while (1)
    {
        LED0(0);    /* LED0亮 */
        LED1(1);    /* LED1灭 */
        vTaskDelay(500);
        LED0(1);    /* LED0灭 */
        LED1(0);    /* LED1亮 */
        vTaskDelay(500);
    }
}





























