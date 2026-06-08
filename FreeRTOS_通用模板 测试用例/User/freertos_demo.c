/**
******************************************************************************
* @file main.c
* @author 正点原子团队(ALIENTEK)
* @version V1.4
* @date 2022-01-04
* @brief FreeRTOS 移植实验
* @license Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
******************************************************************************
* @attention
*
* 实验平台:正点原子战舰F103 开发板
* 在线视频:www.yuanzige.com
* 技术论坛:www.openedv.com
* 公司网址:www.alientek.com
* 购买地址:openedv.taobao.com
*
******************************************************************************
*/
#include "freertos_demo.h"
#include "./SYSTEM/usart/usart.h"
#include "./BSP/LED/led.h"
#include "./BSP/LCD/lcd.h"
/*FreeRTOS********************************************************************/
#include "FreeRTOS.h"
#include "task.h"
/*****************************************************************************/
/*FreeRTOS 配置*/
/* START_TASK 任务配置
* 包括: 任务句柄任务优先级堆栈大小创建任务
*/
#define START_TASK_PRIO     1 /* 任务优先级*/
#define START_STK_SIZE      128 /* 任务堆栈大小*/
TaskHandle_t                StartTask_Handler; /* 任务句柄*/
void start_task(void *pvParameters); /* 任务函数*/
/* TASK1 任务配置
* 包括: 任务句柄任务优先级堆栈大小创建任务
*/
#define TASK1_PRIO 2 /* 任务优先级*/
#define TASK1_STK_SIZE 256 /* 任务堆栈大小*/
TaskHandle_t Task1Task_Handler; /* 任务句柄*/
void task1(void *pvParameters); /* 任务函数*/
/* TASK2 任务配置
* 包括: 任务句柄任务优先级堆栈大小创建任务
*/
#define TASK2_PRIO          3 /* 任务优先级*/
#define TASK2_STK_SIZE      512 /* 任务堆栈大小(printf float需要大栈) */
TaskHandle_t                Task2Task_Handler; /* 任务句柄*/
void task2(void *pvParameters); /* 任务函数*/
/*****************************************************************************/
/* LCD 刷屏时使用的颜色*/
uint16_t lcd_discolor[11] = {   WHITE, BLACK, BLUE, RED,
                                MAGENTA, GREEN, CYAN, YELLOW,
                                BROWN, BRRED, GRAY};
/**
* @brief FreeRTOS 例程入口函数
* @param 无
* @retval 无
*/
void freertos_demo(void)
{
    printf("freertos_demo start\r\n");     /* 调试:确认进入此函数 */
    LED0(0); delay_ms(200); LED0(1);        /* 调试:LED0闪一下确认执行 */
    lcd_show_string(10, 10, 220, 32, 32, "STM32", RED);
    lcd_show_string(10, 47, 220, 24, 24, "FreeRTOS Porting", RED);
    lcd_show_string(10, 76, 220, 16, 16, "ATOM@ALIENTEK", RED);
    printf("creating tasks...\r\n");        /* 调试:确认文字已绘制 */
    xTaskCreate((TaskFunction_t )start_task, /* 任务函数*/
    (const char* )"start_task", /* 任务名称*/
    (uint16_t )START_STK_SIZE, /* 任务堆栈大小*/
    (void* )NULL, /* 传入给任务函数的参数*/
    (UBaseType_t )START_TASK_PRIO, /* 任务优先级*/
    (TaskHandle_t* )&StartTask_Handler); /* 任务句柄*/
    printf("starting scheduler...\r\n");    /* 调试:确认任务创建成功 */
    vTaskStartScheduler();
}
/**
* @brief start_task
* @param pvParameters : 传入参数(未用到)
* @retval 无
*/
void start_task(void *pvParameters)
{
    taskENTER_CRITICAL(); /* 进入临界区*/
    /* 创建任务1 */
    xTaskCreate((TaskFunction_t )task1,
    (const char* )"task1",
    (uint16_t )TASK1_STK_SIZE,
    (void* )NULL,
    (UBaseType_t )TASK1_PRIO,
    (TaskHandle_t* )&Task1Task_Handler);
    /* 创建任务2 */
    xTaskCreate((TaskFunction_t )task2,
    (const char* )"task2",
    (uint16_t )TASK2_STK_SIZE,
    (void* )NULL,
    (UBaseType_t )TASK2_PRIO,
    (TaskHandle_t* )&Task2Task_Handler);
    vTaskDelete(StartTask_Handler); /* 删除开始任务*/
    taskEXIT_CRITICAL(); /* 退出临界区*/
}
/**
* @brief task1
* @param pvParameters : 传入参数(未用到)
* @retval 无
*/
void task1(void *pvParameters)
{
    uint32_t task1_num = 0;
    while(1)
    {
    lcd_clear(lcd_discolor[++task1_num % 11]); /* 刷新屏幕*/
    lcd_show_string(10, 10, 220, 32, 32, "STM32", RED);
    lcd_show_string(10, 47, 220, 24, 24, "FreeRTOS Porting", RED);
    lcd_show_string(10, 76, 220, 16, 16, "ATOM@ALIENTEK", RED);
    LED0_TOGGLE(); /* LED0 闪烁*/
    vTaskDelay(1000); /* 延时1000ticks */
    }
}
/**
* @brief task2
* @param pvParameters : 传入参数(未用到)
* @retval 无
*/
void task2(void *pvParameters)
{
    float float_num = 0.0;
    while(1)
    {
    float_num += 0.01f; /* 更新数值*/
    printf("float_num: %0.4f\r\n", float_num); /* 打印数值*/
    vTaskDelay(1000); /* 延时1000ticks */
    }
}

