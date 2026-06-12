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
#include "./BSP/KEY/key.h"
#include "./BSP/TIMER/btim.h"
#include "FreeRTOS.h"
#include "task.h"
#include "freertos_dome.h"



int main(void)
{
    HAL_Init();                                 /* 初始化HAL库 */
    sys_stm32_clock_init(RCC_PLL_MUL9);        /* 设置时钟,180Mhz */
    delay_init(180);                            /* 延时初始化 */
    usart_init(115200);                         /* 串口初始化为115200 */
    led_init();                                 /* 初始化LED */
    key_init();                                 /* 初始化按键 */
    btim_tim6_int_init(10000-1,7200-1);
    btim_tim7_int_init(10000-1,7200-1);

    freertos_dome();
}





























