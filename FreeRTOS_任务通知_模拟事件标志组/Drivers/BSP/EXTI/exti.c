#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/LED/led.h"
#include "./BSP/KEY/key.h"
#include "./BSP/EXTI/exti.h"
#include "freertos_dome.h"
#include "FreeRTOS.h"
#include "task.h"

extern TaskHandle_t task1_handle;
extern TaskHandle_t task2_handle;

/**
 * @brief       WK_UP 外部中断服务程序
 * @param       无
 * @retval      无
 */
void WKUP_INT_IRQHandler(void)
{ 
    HAL_GPIO_EXTI_IRQHandler(WKUP_INT_GPIO_PIN);        /* 调用中断处理公用函数 清除KEY_UP所在中断线 的中断标志位，中断下半部在HAL_GPIO_EXTI_Callback执行 */
    __HAL_GPIO_EXTI_CLEAR_IT(WKUP_INT_GPIO_PIN);        /* HAL库默认先清中断再处理回调，退出时再清一次中断，避免按键抖动误触发 */
}

/**
 * @brief       中断服务程序中需要做的事情
                在HAL库中所有的外部中断服务函数都会调用此函数
 * @param       GPIO_Pin:中断引脚号
 * @retval      无
 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    BaseType_t xYieldRequired = pdFALSE;        // ★ 初始化为 pdFALSE
    static uint8_t wkup_press_count = 0;        // ★ static 保留计数

    switch(GPIO_Pin)
    {
        case WKUP_INT_GPIO_PIN:
            delay_ms(20);                       // 消抖
            if (WK_UP == 1)                     // 确认高电平（按下）
            {
                wkup_press_count++;             // 计数 +1
                if(wkup_press_count > 2)        // 超过 2 次循环回 1
                {
                    wkup_press_count = 1;
                }

                /* 根据计数立刻恢复对应任务（仅在按下瞬间执行一次） */
                if(wkup_press_count == 1)
                {
                    if(task1_handle != NULL)
                    {
                        printf("在中断中恢复task1\r\n");
                        xYieldRequired = xTaskResumeFromISR(task1_handle);
                    }
                }
                else if(wkup_press_count == 2)
                {
                    if(task2_handle != NULL)
                    {
                        printf("在中断中恢复task2\r\n");
                        xYieldRequired = xTaskResumeFromISR(task2_handle);
                    }
                }
            }
            break;
    }

    /* 统一在最后做任务切换 */
    if(xYieldRequired == pdTRUE)
    {
        portYIELD_FROM_ISR(xYieldRequired);
    }
}

/**
 * @brief       外部中断初始化程序
 * @param       无
 * @retval      无
 */
void extix_init(void)
{
    GPIO_InitTypeDef gpio_init_struct;

    WKUP_GPIO_CLK_ENABLE();                                  /* WKUP时钟使能 */
    
    gpio_init_struct.Pin = WKUP_INT_GPIO_PIN;
    gpio_init_struct.Mode = GPIO_MODE_IT_RISING;             /* 上升沿触发 */
    gpio_init_struct.Pull = GPIO_PULLDOWN;
    HAL_GPIO_Init(WKUP_GPIO_PORT, &gpio_init_struct);        /* WKUP配置为下降沿触发中断 */

    HAL_NVIC_SetPriority(WKUP_INT_IRQn, 5, 0);               /* 抢占5，子优先级0 */
    HAL_NVIC_EnableIRQ(WKUP_INT_IRQn);                       /* 使能中断线0 */
}












