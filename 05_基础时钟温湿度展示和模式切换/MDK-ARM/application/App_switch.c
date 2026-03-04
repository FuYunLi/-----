#include "App_switch.h"

extern Show_type_Struct show_type;

uint8_t switch_alarn_en = 0;

/**
 * @brief 处理开关的按键事件
 *
 */
void App_switch_key_process(void)
{
    // 1. 周期读取按键开关的值
    Key_type_value key_value = Inf_get_key_value();

    // 2. 处理按键开关的触发
    switch (key_value)
    {
    case KEY_TIME_SET:
        // 短按时间设置 => 切换12/24h
        show_type.is_12_hour = (show_type.is_12_hour + 1) % 2;
        break;
    case KEY_TIME_SET_LONG:
        // TODO: 进入到时间设置模块
        break;
    case KEY_UP:
        show_type.is_celsius = (show_type.is_celsius + 1) % 2;
        break;
    case KEY_DOWN:
        // TODO: 播放音频 调节音量模式
        break;
    case KEY_ALARM_SET:
        // TODO: 播放音频 调节音量模式
        break;
    case KEY_ALARM_SET_LONG:
        // TODO: 进入到闹钟设置模块
        break;
    case KEY_ALARM_EN:
        switch_alarn_en++;
        if (switch_alarn_en % 2 == 0)
        {
            show_type.is_alarm_1 = 0;
            show_type.is_alarm_2 = 0;
        }
        else if (switch_alarn_en == 1)
        {
            show_type.is_alarm_1 = 1;
        }
        else if (switch_alarn_en == 3)
        {
            show_type.is_alarm_2 = 1;
        }
        else if (switch_alarn_en == 5)
        {
            show_type.is_alarm_1 = 1;
            show_type.is_alarm_2 = 1;
        }
        break;
    case KEY_ALARM_5:
        show_type.is_alarm_five_day = (show_type.is_alarm_five_day + 1) % 2;
        break;
    default:
        break;
    }
}
