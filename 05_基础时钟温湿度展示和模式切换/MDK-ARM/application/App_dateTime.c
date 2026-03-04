#include "App_dateTime.h"

/**
 * @brief 读取所有的时间
 *
 */
void App_dateTime_get(Clock_Date_time_type *date_time)
{
    // 1. 读取年份
    uint8_t year_data = Inf_DS1302Z_Read_Byte(DS1302Z_YEAR_REG);
    // 只包含年份的后两位
    date_time->year = (year_data >> 4) * 10 + (year_data & 0x0f) + 2000;

    // 2. 读取月份
    uint8_t month_data = Inf_DS1302Z_Read_Byte(DS1302Z_MONTH_REG);
    date_time->month = (month_data >> 4) * 10 + (month_data & 0x0f);

    // 3. 读取日
    uint8_t day_data = Inf_DS1302Z_Read_Byte(DS1302Z_DAY_REG);
    date_time->day = (day_data >> 4) * 10 + (day_data & 0x0f);

    // 4. 读取星期
    uint8_t week_data = Inf_DS1302Z_Read_Byte(DS1302Z_WEEK_REG);
    date_time->week = (week_data & 0x0f);

    // 5. 读取小时
    uint8_t hour_data = Inf_DS1302Z_Read_Byte(DS1302Z_HOUR_REG);
    if (hour_data & 0x80)
    {
        // 判断使用的是12小时
        date_time->is_12_hour = 1;
        if (hour_data & 0x20)
        {
            date_time->is_pm = 1;
        }
        else
        {
            date_time->is_pm = 0;
        }

        if (hour_data & 0x10)
        {
            date_time->hour = 10 + (hour_data & 0x0f);
        }
        else
        {
            date_time->hour = (hour_data & 0x0f);
        }
    }
    else
    {
        // 24小时
        date_time->is_12_hour = 0;
        if (hour_data & 0x20)
        {
            // 20小时位
            date_time->hour = 20 + (hour_data & 0x0f);
        }
        else if (hour_data & 0x10)
        {
            // 10小时位
            date_time->hour = 10 + (hour_data & 0x0f);
        }
        else
        {
            date_time->hour = (hour_data & 0x0f);
        }
    }

    // 6. 读取分钟
    uint8_t minute_data = Inf_DS1302Z_Read_Byte(DS1302Z_MINUTE_REG);
    date_time->min = (minute_data >> 4) * 10 + (minute_data & 0x0f);
}
