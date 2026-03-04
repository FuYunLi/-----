#include "App_freeRTOS.h"

// task1  参数是任意类型的指针
void task1(void *args);
TaskHandle_t task1_handle;

// task2
void task2(void *args);
TaskHandle_t task2_handle;
/**
 * @brief 启动FreeRTOS => 在main方法中调用  后面的代码不再生效
 *
 */
void App_freeRTOS_start(void)
{
    // 1. 创建任务
    // (1) taskFunction 任务函数
    // (2) 函数名称  没有实质性作用 就是看名字
    // (3) taskStackDepth 任务堆栈大小  单位是4字节
    // (4) 任务参数  任意类型  可以传递给任务函数  可以为空
    // (5) 任务优先级  数字越大 优先级越高   范围是 0-(configMAX_PRIORITIES-1)
    // (6) 任务句柄  用于控制任务  可以为空
    xTaskCreate(task1, "task1", 128, NULL, 1, &task1_handle);

    // 高优先级任务
    xTaskCreate(task2, "task2", 128, NULL, 2, &task2_handle);

    // 2. 启动freeRTOS调度器  // 系统会启动一个idle空闲任务
    vTaskStartScheduler();
}

// task1被调度之后执行的代码逻辑
void task1(void *args)
{

    // 强制要求 => freeRTOS中的task代码不能执行结束 => 末尾一定要是死循环
    while (1)
    {

        // 延时1000ms  =>  延时函数是freeRTOS专用的
        // HAL_Delay(1000);  // 空转CPU  => 占用CPU资源
        // 低优先级任务可以使用不同的周期  释放可以时间短一下
        vTaskDelay(80); // 释放任务 => 将CPU资源给其他任务使用   执行空闲任务
    }
}

void task2(void *args)
{
    while (1)
    {
        // 高优先级不能占着茅坑不拉屎  => 等级更高  其他人给了他特权  必须要承担对应的责任
        // vTaskDelay(1000); // 表示代码每次执行到这一行  会释放1000ms的CPU时间给低优先级任务
        // debug_printf("task2 is runningtask1 is running");

        // 测试触摸开关
        // if (Inf_get_touch_value() == TOUCH)
        // {
        //     debug_printf("被触摸一次");
        // }
        // else
        // {
        //     debug_printf("没有被触摸");
        // }

        // 测试声控模块
        // if (Inf_get_mic_value() == MIC_ON)
        // {
        //     debug_printf("当前值为0");
        // }
        // else
        // {
        //     debug_printf("当前值为1");
        // }

        // 测试实时时钟的驱动
        Inf_DS1302Z_Write_Byte(DS1302Z_YEAR_REG,0X28);
        uint8_t year = Inf_DS1302Z_Read_Byte(DS1302Z_YEAR_REG);


        debug_printf("year:%02x",year);

        vTaskDelay(1000);
    }
}
