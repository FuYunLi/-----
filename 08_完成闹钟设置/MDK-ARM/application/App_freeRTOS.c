#include "App_freeRTOS.h"

// 采集任务   ms级延迟 => 不会影响整个程序的运行  =>   通常为低优先级
void task_collect(void *pvParameters);
#define COLLECT_TASK_STACK_SIZE 128
#define COLLECT_TASK_PRIORITY 1
TaskHandle_t collect_task_handle;

// 全局变量保存温湿度的值 => 只有采集任务才能修改 => 其余任务只能读取
int8_t temperature = 0;
int8_t humidity = 0;

// 全局变量保存时间信息
Clock_Date_time_type clock_date_time = {0};

// 展示任务
void task_show(void *pvParameters);
#define SHOW_TASK_STACK_SIZE 128
#define SHOW_TASK_PRIORITY 2
TaskHandle_t show_task_handle;

// 默认就是一般状态
Show_Mode_type show_mode = SHOW_MODE_NORMAL;

// 时间设置模式的不同状态
Show_Time_Set show_time_set = TIME_SET_YEAR;
// 闹钟设置模式的不同状态
Show_alarm_Set show_alarm_set = ALARM_SET_HOUR;

// 表示12/24h  表示 AM/PM  表示摄氏度/华氏度  闹钟12标识  充电标识  5天闹钟标识
Show_type_Struct show_type = {.is_12_hour = 0, .is_pm = 0, .is_celsius = 0, .is_alarm_1 = 0, .is_alarm_2 = 0, .is_alarm_five_day = 1, .is_charging = 1};

// 开关监控触发任务
void task_switch(void *pvParameters);
#define SWITCH_TASK_STACK_SIZE 128
#define SWITCH_TASK_PRIORITY 3
TaskHandle_t switch_task_handle;

// LED灯总开关
uint8_t led_en = 1;

// 闹钟结构体
Alarm_Time_Type alarm_time1 = {0};
Alarm_Time_Type alarm_time2 = {0};

// TODO : 闹钟任务

/**
 * @brief 启动FreeRTOS => 在main方法中调用  后面的代码不再生效
 *
 */
void App_freeRTOS_start(void)
{
    // 1. 创建任务
    xTaskCreate(task_collect, "collect", COLLECT_TASK_STACK_SIZE, NULL, COLLECT_TASK_PRIORITY, &collect_task_handle);
    xTaskCreate(task_show, "show", SHOW_TASK_STACK_SIZE, NULL, SHOW_TASK_PRIORITY, &show_task_handle);
    xTaskCreate(task_switch, "switch", SWITCH_TASK_STACK_SIZE, NULL, SWITCH_TASK_PRIORITY, &switch_task_handle);
    // 2. 启动freeRTOS调度器  // 系统会启动一个idle空闲任务
    vTaskStartScheduler();
}

void task_collect(void *pvParameters)
{
    // 1. 初始化DHT11模块 => 温湿度传感器模块
    Inf_dht11_init();
    uint8_t task_collect_count = 9;
    while (1)
    {
        task_collect_count++;
        if (task_collect_count >= 10)
        {
            task_collect_count = 0;
            // 周期性读取温湿度的值 => 不需要1s执行一次  10s执行一次就行
            Inf_dht11_get_data(&temperature, &humidity);
        }

        // 如果进入到时间设置的模块 => 停止数据采集
        if (show_mode != SHOW_MODE_TIME_SET)
        {
            // 采集实时时钟模块的时间  => 1s执行一次
            App_dateTime_get(&clock_date_time);
        }
        vTaskDelay(1000);
    }
}

void task_show(void *pvParameters)
{
    // 初始化方法
    App_show_start();

    while (1)
    {
        // 判断LED总开关
        if (led_en)
        {
            // 判断当前的状态
            if (show_mode == SHOW_MODE_NORMAL)
            {
                // 展示的任务有延迟释放CPU
                App_show_normal(&clock_date_time, temperature, humidity, &show_type);
            }
            else if (show_mode == SHOW_MODE_TIME_SET)
            {
                App_show_time_set(&clock_date_time, temperature, humidity, &show_type);
            }
            else if (show_mode == SHOW_MODE_ALARM_SET)
            {
                App_show_alarm_set(&clock_date_time, temperature, humidity, &show_type);
            }
            // 不要在展示任务的最后在添加延迟
        }
        else
        {
            // 关闭所有的LED灯
            Inf_led_stop();
        }
    }
}

void task_switch(void *pvParameters)
{
    while (1)
    {
        // 根据不同的模式  有不同的按键开关逻辑
        if (show_mode == SHOW_MODE_NORMAL)
        {
            // 按键开关
            App_switch_key_process();
        }
        else if (show_mode == SHOW_MODE_TIME_SET)
        {
            // 时间设置的按键开关
            App_switch_time_set_process();
        }
        else if (show_mode == SHOW_MODE_ALARM_SET)
        {
            // 闹钟设置的按键开关
            App_switch_alarm_set_process();
        }

        // 拨动开关
        App_switch_rotary_process();
        vTaskDelay(50);
    }
}
