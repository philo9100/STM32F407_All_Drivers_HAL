#include "driver_ec11.h"

#define DEBOUNCE_TIME_US 50000 // 消抖时间

#define EC11_KEY_CNT_MAX    4   // 按键按下的最大记录次数
// #define EC11_FORWARD_ROTARY_CNT_MAX 20      // 正向旋转的最大次数
// #define EC11_BACKWARD_ROTARY_CNT_MAX 20     // 反向旋转的最大次数
#define EC11_ROTARY_CNT_MAX 20     // 反向旋转的最大次数


uint8_t ec11_key_irq_handler(ec11_handle_t *handle)
{
    uint8_t res, value;
    int32_t diff;
    ec11_time_t t;

    if (handle == NULL)
    {
        return 2;
    }
    if (handle->inited != 1)
    {
        return 3;
    }
    
    res = handle->timestamp_read(&t);
    if (res != 0)
    {
        handle->debug_print("ec11: timestamp read failed.\n"); /* timestamp read failed */

        return 1; /* return error */
    }

    diff = (int64_t)(t.ms - handle->last_time_key.ms) * 1000 +
           (int64_t)(t.us - handle->last_time_key.us);

    /* 消抖处理 如果两次中断的时间差小于规定的时间可以判断为机械抖动 */
    if (diff - (int64_t)DEBOUNCE_TIME_US <= 0)
    {
       return 0; 
    }

    /* 按键按下不松手 3s 后执行的业务逻辑 复位 清除旋转次数 */
    if (diff - (int64_t)3000000L >= 0)
    {


        handle->ec11_key_cnt = 0;
        handle->ec11_rotary_cnt_forward = 0;
        handle->ec11_rotary_cnt_backward = EC11_ROTARY_CNT_MAX;
        handle->ec11_rotary_circle_cnt_forward = 0;
        handle->ec11_rotary_circle_cnt_backward = 0;
        handle->ec11_rotary_last_state = 0;
        handle->ec11_rotary_speed = 0.0f;
        handle->last_time_key.ms = 0;
        handle->last_time_key.us = 0;
        handle->last_time_rotary.ms = 0;
        handle->last_time_rotary.us = 0;
        return 0;
    }
    
    res = handle->key_read((uint8_t*)&value);
    if (res != 0) /* check result */
    {
        handle->debug_print("ec11: key read failed.\n"); /* echo read failed */

        return 1; /* return error */
    }

    /* 待电平状态稳定后读取引脚的状态，我们只要上升沿或者下降沿所产生的中断中的一个
    由于没有旋转编码器内部原理图，这里通过测试知道，按键按下后接地拉低引脚，这里判断 value 为0时算作一次按下
    这里 value 为 0 或 1 无所谓 */
    if (!value)
    {
        handle->ec11_key_cnt++;
        handle->ec11_key_cnt = handle->ec11_key_cnt % EC11_KEY_CNT_MAX;
    }

    handle->last_time_key.ms = t.ms;
    handle->last_time_key.us = t.us;

    return 0;
}


static inline uint8_t increment_with_rotary_cnt(uint8_t value, int8_t max)
{
    return (value + 1) % max;
}

static inline uint8_t calculate_opposite_rotary_cnt(uint8_t count, uint8_t max) {
    return max - count;
}

// static inline uint8_t determine_rotary_direction(uint8_t current_a, uint8_t current_b, uint8_t last_a, uint8_t last_b)
// {
//     uint8_t state = ((last_a ^ current_a) << 1) | (last_b ^ current_b);
//     switch (state)
//     {
//     case 0b01:
//     case 0b10:
//         return EC11_ROTARY_STATE_FORWARD;
//     case 0b11:
//         return EC11_ROTARY_STATE_BACKWARD;    
//     default:
//         return 0;
//     }
// }

uint8_t ec11_s1_irq_handler(ec11_handle_t *handle)
{
    uint8_t res, value;
    int32_t diff;
    ec11_time_t t;

    if (handle == NULL)
    {
        return 2;
    }
    if (handle->inited != 1)
    {
        return 3;
    }
    
    res = handle->timestamp_read(&t);
    if (res != 0)
    {
        handle->debug_print("ec11: timestamp read failed.\n"); /* timestamp read failed */

        return 1; /* return error */
    }

    /* 计算两次旋转的时间差 */
    diff = (int64_t)(t.ms - handle->last_time_rotary.ms) * 1000 +
           (int64_t)(t.us - handle->last_time_rotary.us);

    /* 消抖处理 如果两次中断的时间差小于规定的时间可以判断为机械抖动 */
    if (diff - (int64_t)DEBOUNCE_TIME_US <= 0)
    {
       return 0; 
    }
    
    /* 这里的旋转速度是定义 1s 内旋转的次数，也就是 1s 内可触发中断的的次数 */
    handle->ec11_rotary_speed = (float)(1000000.0 / diff);


    /* 读取 s2（B相）的电平状态判断是正转还是反转 */
    res = handle->s2_read((uint8_t*)&value);
    if (res != 0)
    {
        handle->debug_print("ec11: s2 read failed.\n"); /* timestamp read failed */

        return 1; /* return error */
    }

    /* value 是 1 为正转 是 0 为反转 */
    if (value == EC11_ROTARY_STATE_BACKWARD)
    {
        // handle->ec11_rotary_cnt_backward++;
        // handle->ec11_rotary_cnt_backward = handle->ec11_rotary_cnt_backward % EC11_ROTARY_CNT_MAX;
        handle->ec11_rotary_cnt_backward = increment_with_rotary_cnt(handle->ec11_rotary_cnt_backward, EC11_ROTARY_CNT_MAX);
        handle->ec11_rotary_cnt_forward = calculate_opposite_rotary_cnt(handle->ec11_rotary_cnt_backward, EC11_ROTARY_CNT_MAX);

        if (handle->ec11_rotary_cnt_backward == 0 && handle->ec11_rotary_last_state == EC11_ROTARY_STATE_BACKWARD)
        {
            handle->ec11_rotary_circle_cnt_backward++;
            /* 正向旋转圈数是否和逆向旋转圈数联动 */
            #ifdef FORWARD_BACKWARD_CIRCLE_CNT_LINGAGE
            handle->ec11_backward_rotary_circle_cnt--;
            if (handle->ec11_backward_rotary_circle_cnt <= 0)
            {
                handle->ec11_forward_rotary_circle_cnt = 0;
            }
            #endif
        }
    }
    else
    {
        // handle->ec11_rotary_cnt_forward++;
        // handle->ec11_rotary_cnt_forward = handle->ec11_rotary_cnt_forward % EC11_ROTARY_CNT_MAX;
        handle->ec11_rotary_cnt_forward = increment_with_rotary_cnt(handle->ec11_rotary_cnt_forward, EC11_ROTARY_CNT_MAX);
        // handle->ec11_rotary_cnt_backward = EC11_ROTARY_CNT_MAX - handle->ec11_rotary_cnt_forward;
        handle->ec11_rotary_cnt_backward = calculate_opposite_rotary_cnt(handle->ec11_rotary_cnt_forward, EC11_ROTARY_CNT_MAX);

        if (handle->ec11_rotary_cnt_forward == 0 && handle->ec11_rotary_last_state == EC11_ROTARY_STATE_FORWARD)
        {
            handle->ec11_rotary_circle_cnt_forward++;
            /* 正向旋转圈数是否和逆向旋转圈数联动 */
            #ifdef FORWARD_BACKWARD_CIRCLE_CNT_LINGAGE
            handle->ec11_backward_rotary_circle_cnt--;
            if (handle->ec11_backward_rotary_circle_cnt <= 0)
            {
                handle->ec11_forward_rotary_circle_cnt = 0;
            }
            #endif
        }
    }

    handle->ec11_rotary_last_state = value ? EC11_ROTARY_STATE_BACKWARD : EC11_ROTARY_STATE_FORWARD;

    return 0;
}



uint8_t ec11_init(ec11_handle_t *handle)
{
    uint8_t res;
    ec11_time_t t;

    if (handle == NULL)
    {
        return 2;
    }
    if (handle->debug_print == NULL)
    {
        return 3;
    }
    if (handle->timestamp_read == NULL)
    {
         handle->debug_print("ec11: timestamp_read is null.\n"); /* timestamp_read is null */

        return 3; /* return error */
    }
    if (handle->delay_ms == NULL) /* check delay_ms */
    {
        handle->debug_print("ec11: delay_ms is null.\n"); /* delay_ms is null */

        return 3; /* return error */
    }
    if (handle->delay_us == NULL) /* check delay_ms */
    {
        handle->debug_print("ec11: delay_us is null.\n"); /* delay_ms is null */

        return 3; /* return error */
    }
    
    res = handle->timestamp_read(&t);
    if (res != 0)
    {
        handle->debug_print("ir_remote: timestamp read failed.\n"); /* timestamp read failed */

        return 1; /* return error */
    }
    

    handle->ec11_key_cnt = 0;
    handle->ec11_rotary_cnt_forward = 0;
    handle->ec11_rotary_circle_cnt_forward = 0;
    handle->ec11_rotary_cnt_backward = 20;
    uint8_t ec11_rotary_circle_cnt_backward = 0;
    uint8_t ec11_rotary_last_state = 0;
    float ec11_rotary_speed = 0;
    ec11_time_t last_time_key = t;
    ec11_time_t last_time_rotary = t;

    handle->inited = 1;

    return 0;
}
