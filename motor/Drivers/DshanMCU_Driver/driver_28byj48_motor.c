// SPDX-License-Identifier: GPL-3.0-only
/*
 * Copyright (c) 2008-2024 100askTeam : Dongshan WEI <weidongshan@qq.com> 
 * Discourse:  https://forums.100ask.net
 */

 
/*  Copyright (C) 2008-2024 深圳百问网科技有限公司
 *  All rights reserved
 *
 *
 * 免责声明: 百问网编写的文档，仅供学员学习使用，可以转发或引用(请保留作者信息)，禁止用于商业用途！
 * 免责声明: 百问网编写的程序，可以用于商业用途，但百问网不承担任何后果！
 * 
 * 
 * 本程序遵循GPL V3协议，使用请遵循协议许可
 * 本程序所用的开发板：	DShanMCU-F407
 * 百问网嵌入式学习平台：https://www.100ask.net
 * 百问网技术交流社区：	https://forums.100ask.net
 * 百问网官方B站：				https://space.bilibili.com/275908810
 * 百问网官方淘宝：			https://100ask.taobao.com
 * 联系我们(E-mail)：	  weidongshan@qq.com
 *
 * 版权所有，盗版必究。
 *  
 * 修改历史     版本号           作者        修改内容
 *-----------------------------------------------------
 * 2024/07/18      v1.1         百问科技      创建文件
 *-----------------------------------------------------
 */


#include "driver_28byj48_motor.h"
#include "driver_delay.h"
#include "tim.h"

/* Timer handle and GPIO definitions */
static TIM_HandleTypeDef a_28byj_48_tim_handle;

#define MOTOR_28BYJ_48_IN1              TIM_CHANNEL_1
#define MOTOR_28BYJ_48_IN2              TIM_CHANNEL_2
#define MOTOR_28BYJ_48_IN3              TIM_CHANNEL_3
#define MOTOR_28BYJ_48_IN4              TIM_CHANNEL_4

#define MOTOR_28BYJ_48_GPIO_Port        GPIOD
#define MOTOR_28BYJ_48_GPIO_Pin_IN1     GPIO_PIN_12
#define MOTOR_28BYJ_48_GPIO_Pin_IN2     GPIO_PIN_13
#define MOTOR_28BYJ_48_GPIO_Pin_IN3     GPIO_PIN_14
#define MOTOR_28BYJ_48_GPIO_Pin_IN4     GPIO_PIN_15

static uint8_t current_step = 0;

/* Step sequences */
static const uint8_t step_sequence_full[4] = {
    0x01, /* 0b0001 IN1 */
    0x02, /* 0b0010 IN2 */
    0x04, /* 0b0100 IN3 */
    0x08  /* 0b1000 IN4 */
};

static const uint8_t step_sequence_half[8] = {
    0x01, /* 0b0001 IN1 */
    0x03, /* 0b0011 IN1 + IN2 */
    0x02, /* 0b0010 IN2 */
    0x06, /* 0b0110 IN2 + IN3 */
    0x04, /* 0b0100 IN3 */
    0x0C, /* 0b1100 IN3 + IN4 */
    0x08, /* 0b1000 IN4 */
    0x09  /* 0b1001 IN4 + IN1 */
};


/**********************************************************************
 * 函数名称： a_28byj_48_init
 * 功能描述： 电机的初始化函数
 * 输入参数： tim_handle - 定时器句柄
 * 输出参数： 无
 * 返 回 值： 0 - 成功, 其他 - 失败
 * 修改日期：      版本号     修改人	      修改内容
 * -----------------------------------------------
 * 2024/07/18	     V1.1	  韦东山	      创建
 ***********************************************************************/
uint8_t a_28byj_48_init(TIM_HandleTypeDef *tim_handle) {
    a_28byj_48_tim_handle = *tim_handle;
    TIM_OC_InitTypeDef sConfig = {0};

    /* Configure timer for 1 MHz frequency */
    a_28byj_48_tim_handle.Init.Prescaler = (SystemCoreClock / 1000000) - 1;
    a_28byj_48_tim_handle.Init.CounterMode = TIM_COUNTERMODE_UP;
    a_28byj_48_tim_handle.Init.Period = 100 - 1; /* 10 kHz PWM frequency */
    a_28byj_48_tim_handle.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    a_28byj_48_tim_handle.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    if (HAL_TIM_PWM_Init(&a_28byj_48_tim_handle) != HAL_OK) {
        return 1; /* Initialization failed */
    }

    sConfig.OCMode = TIM_OCMODE_PWM1;
    sConfig.Pulse = 0; /* Default off */
    sConfig.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfig.OCFastMode = TIM_OCFAST_ENABLE;

    if (HAL_TIM_PWM_ConfigChannel(&a_28byj_48_tim_handle, &sConfig, MOTOR_28BYJ_48_IN1) != HAL_OK ||
        HAL_TIM_PWM_ConfigChannel(&a_28byj_48_tim_handle, &sConfig, MOTOR_28BYJ_48_IN2) != HAL_OK ||
        HAL_TIM_PWM_ConfigChannel(&a_28byj_48_tim_handle, &sConfig, MOTOR_28BYJ_48_IN3) != HAL_OK ||
        HAL_TIM_PWM_ConfigChannel(&a_28byj_48_tim_handle, &sConfig, MOTOR_28BYJ_48_IN4) != HAL_OK) {
        return 2; /* Channel configuration failed */
    }

    HAL_TIM_PWM_Start(&a_28byj_48_tim_handle, MOTOR_28BYJ_48_IN1);
    HAL_TIM_PWM_Start(&a_28byj_48_tim_handle, MOTOR_28BYJ_48_IN2);
    HAL_TIM_PWM_Start(&a_28byj_48_tim_handle, MOTOR_28BYJ_48_IN3);
    HAL_TIM_PWM_Start(&a_28byj_48_tim_handle, MOTOR_28BYJ_48_IN4);

    return 0; /* Initialization success */
}

/**********************************************************************
 * 函数名称： a_28byj_48_update_pwm
 * 功能描述： 更新PWM，根据实际需要调整
 * 输入参数： step_value - 步进值
 *           speed      - 速度
 * 输出参数： 无
 * 返 回 值： 0 - 成功, 其他 - 失败
 * 修改日期：      版本号     修改人	      修改内容
 * -----------------------------------------------
 * 2024/07/18	     V1.1	  韦东山	      创建
 ***********************************************************************/
static void a_28byj_48_update_pwm(uint8_t step_value, uint16_t speed) 
{
    __HAL_TIM_SET_COMPARE(&a_28byj_48_tim_handle, MOTOR_28BYJ_48_IN1, (step_value & 0x01) ? speed : 0);
    __HAL_TIM_SET_COMPARE(&a_28byj_48_tim_handle, MOTOR_28BYJ_48_IN2, (step_value & 0x02) ? speed : 0);
    __HAL_TIM_SET_COMPARE(&a_28byj_48_tim_handle, MOTOR_28BYJ_48_IN3, (step_value & 0x04) ? speed : 0);
    __HAL_TIM_SET_COMPARE(&a_28byj_48_tim_handle, MOTOR_28BYJ_48_IN4, (step_value & 0x08) ? speed : 0);
}

/**********************************************************************
 * 函数名称： a_28byj_48_stop
 * 功能描述： 电机停止
 * 输入参数： 无
 * 输出参数： 无
 * 返 回 值： 0 - 成功, 其他 - 失败
 * 修改日期：      版本号     修改人	      修改内容
 * -----------------------------------------------
 * 2024/07/18	     V1.1	  韦东山	      创建
 ***********************************************************************/
uint8_t a_28byj_48_stop(void) 
{
    /* Set all PWM outputs to 0 to stop the motor */
    __HAL_TIM_SET_COMPARE(&a_28byj_48_tim_handle, MOTOR_28BYJ_48_IN1, 0);
    __HAL_TIM_SET_COMPARE(&a_28byj_48_tim_handle, MOTOR_28BYJ_48_IN2, 0);
    __HAL_TIM_SET_COMPARE(&a_28byj_48_tim_handle, MOTOR_28BYJ_48_IN3, 0);
    __HAL_TIM_SET_COMPARE(&a_28byj_48_tim_handle, MOTOR_28BYJ_48_IN4, 0);

    return 0;
}

/**********************************************************************
 * 函数名称： a_28byj_48_rotate
 * 功能描述： 电机旋转
 * 输入参数： step_mode - 步进模式
 *           time_delay_us - 步进延时
 *           direction - 方向
 * 输出参数： 无
 * 返 回 值： 0 - 成功, 其他 - 失败
 * 修改日期：      版本号     修改人	      修改内容
 * -----------------------------------------------
 * 2024/07/18	     V1.1	  韦东山	      创建
 ***********************************************************************/
uint8_t a_28byj_48_rotate(motor_step_mode_t step_mode, uint16_t time_delay_us, uint8_t direction)
{
    const uint8_t *step_sequence = step_mode == STEP_MODE_HALF ? step_sequence_half : step_sequence_full;
    uint8_t step_count = step_mode == STEP_MODE_HALF ? 8 : 4;

    if (direction) {
        current_step = (current_step + 1) % step_count; /* Clockwise */
    } else {
        current_step = (current_step - 1 + step_count) % step_count; /* Counterclockwise */
    }

    uint8_t step_value = step_sequence[current_step];
    a_28byj_48_update_pwm(step_value, 100);

    /* Clamp delay between 560 and 9000 us */
    time_delay_us = (time_delay_us < 560) ? 560 : (time_delay_us > 9000 ? 9000 : time_delay_us);

    delay_us(time_delay_us);

    return 0;
}


/**********************************************************************
 * 函数名称： a_28byj_48_lock_position
 * 功能描述： 电机制动
 * 输入参数： 无
 * 输出参数： 无
 * 返 回 值： 0 - 成功, 其他 - 失败
 * 修改日期：      版本号     修改人	      修改内容
 * -----------------------------------------------
 * 2024/07/18	     V1.1	  韦东山	      创建
 ***********************************************************************/
void a_28byj_48_lock_position(void)
{
    uint8_t step_value = current_step < 4 ? step_sequence_full[current_step] : step_sequence_half[current_step];
    a_28byj_48_update_pwm(step_value, 100);
}

/**********************************************************************
 * 函数名称： a_28byj_48_set_speed
 * 功能描述： 设置电机速度
 * 输入参数： step_mode - 步进模式
 *           speed_rpm - 速度
 * 输出参数： 无
 * 返 回 值： 0 - 成功, 其他 - 失败
 * 修改日期：      版本号     修改人	      修改内容
 * -----------------------------------------------
 * 2024/07/18	     V1.1	  韦东山	      创建
 ***********************************************************************/
uint16_t a_28byj_48_set_speed(motor_step_mode_t step_mode, float speed_rpm)
{
    float steps_per_revolution = step_mode == STEP_MODE_HALF ? 4096.0 : 2048.0;
    uint16_t time_delay_us = (uint16_t)((60.0 * 1000000.0) / (speed_rpm * steps_per_revolution));

    if (time_delay_us < 560) {
        time_delay_us = 560;
    } else if (time_delay_us > 9000) {
        time_delay_us = 9000;
    }

    return time_delay_us;
}

/**********************************************************************
 * 函数名称： a_28byj_48_step_angle
 * 功能描述： 旋转角度
 * 输入参数： step_mode - 步进模式
 *           angle - 角度
 *           direction - 方向
 * 输出参数： 无
 * 返 回 值： 0 - 成功, 其他 - 失败
 * 修改日期：      版本号     修改人	      修改内容
 * -----------------------------------------------
 * 2024/07/18	     V1.1	  韦东山	      创建
 ***********************************************************************/
uint8_t a_28byj_48_step_angle(motor_step_mode_t step_mode, float angle, uint8_t direction) {
    const uint8_t *step_sequence = step_mode == STEP_MODE_HALF ? step_sequence_half : step_sequence_full;
    uint8_t step_count = step_mode == STEP_MODE_HALF ? 8 : 4;
    float steps_per_revolution = step_mode == STEP_MODE_HALF ? 4096.0 : 2048.0;

    uint16_t total_steps = (uint16_t)((angle / 360.0) * steps_per_revolution);

    for (uint16_t i = 0; i < total_steps; i++) {
        if (direction) {
            current_step = (current_step + 1) % step_count;
        } else {
            current_step = (current_step - 1 + step_count) % step_count;
        }

        uint8_t step_value = step_sequence[current_step];
        a_28byj_48_update_pwm(step_value, 100);
        delay_us(1000);
    }

    return 0;
}

/**********************************************************************
 * 函数名称： a_28byj_48_continuous_rotation
 * 功能描述： 旋转角度
 * 输入参数： step_mode - 步进模式
 *           speed_rpm - 速度
 *           direction - 方向
 * 输出参数： 无
 * 返 回 值： 0 - 成功, 其他 - 失败
 * 修改日期：      版本号     修改人	      修改内容
 * -----------------------------------------------
 * 2024/07/18	     V1.1	  韦东山	      创建
 ***********************************************************************/
void a_28byj_48_continuous_rotation(motor_step_mode_t step_mode, float speed_rpm, uint8_t direction)
{
    uint16_t time_delay_us = a_28byj_48_set_speed(step_mode, speed_rpm);

    while (1) {
        a_28byj_48_rotate(step_mode, time_delay_us, direction);
    }
}

/**********************************************************************
 * 函数名称： a_28byj_48_toggle_direction
 * 功能描述： 翻转方向
 * 输入参数： current_direction - 当前方向
 * 输出参数： 无
 * 返 回 值： 0 - 成功, 其他 - 失败
 * 修改日期：      版本号     修改人	      修改内容
 * -----------------------------------------------
 * 2024/07/18	     V1.1	  韦东山	      创建
 ***********************************************************************/
void a_28byj_48_toggle_direction(uint8_t *current_direction)
{
    *current_direction = (*current_direction == 1) ? 0 : 1;
}

/**********************************************************************
 * 函数名称： a_28byj_48_rotation_clockwise
 * 功能描述： 顺时针旋转
 * 输入参数： step_mode - 步进模式
 *           time_delay_us - 延时
 * 输出参数： 无
 * 返 回 值： 0 - 成功, 其他 - 失败
 * 修改日期：      版本号     修改人	      修改内容
 * -----------------------------------------------
 * 2024/07/18	     V1.1	  韦东山	      创建
 ***********************************************************************/
uint8_t a_28byj_48_rotation_clockwise(motor_step_mode_t step_mode, uint16_t time_delay_us) {
    return a_28byj_48_rotate(step_mode, time_delay_us, 1);
}

/**********************************************************************
 * 函数名称： a_28byj_48_rotation_counterclockwise
 * 功能描述： 逆时针旋转
 * 输入参数： step_mode - 步进模式
 *           time_delay_us - 延时
 * 输出参数： 无
 * 返 回 值： 0 - 成功, 其他 - 失败
 * 修改日期：      版本号     修改人	      修改内容
 * -----------------------------------------------
 * 2024/07/18	     V1.1	  韦东山	      创建
 ***********************************************************************/
uint8_t a_28byj_48_rotation_counterclockwise(motor_step_mode_t step_mode, uint16_t time_delay_us) {
    return a_28byj_48_rotate(step_mode, time_delay_us, 0);
}


/**
 * a_28byj_48_position_control
 * Move the motor to a specific position in steps.
 *
 * @param step_mode: The step mode (STEP_MODE_FULL or STEP_MODE_HALF).
 * @param target_position: The desired position in steps.
 * @param current_position: Pointer to the current position in steps.
 * @param time_delay_us: Delay between steps for speed control.
 *
 * @return 0 if successful, 1 if an error occurs.
 */
uint8_t a_28byj_48_position_control(motor_step_mode_t step_mode, int32_t target_position, int32_t *current_position, uint16_t time_delay_us)
{
    int32_t steps_to_move = target_position - *current_position; // Calculate the difference
    uint8_t direction = (steps_to_move > 0) ? 1 : 0; // Determine direction
    steps_to_move = abs(steps_to_move); // Get the absolute number of steps to move

    for (int32_t i = 0; i < steps_to_move; i++) {
        // Rotate one step in the determined direction
        a_28byj_48_rotate(step_mode, time_delay_us, direction);
        *current_position += (direction ? 1 : -1); // Update current position
    }

    return 0; // Success
}


/**
 * a_28byj_48_microstep_drive
 * Drive the motor in microstep mode for smoother motion.
 *
 * @param step_mode: The step mode (STEP_MODE_FULL or STEP_MODE_HALF).
 * @param microstep_count: Number of microsteps to perform.
 * @param time_delay_us: Delay between microsteps for speed control.
 * @param direction: Direction of rotation (1 for clockwise, 0 for counterclockwise).
 *
 * @return 0 if successful, 1 if an error occurs.
 */
uint8_t a_28byj_48_microstep_drive(motor_step_mode_t step_mode, uint16_t microstep_count, uint16_t time_delay_us, uint8_t direction)
{
    uint16_t microsteps_per_step = 16; // Example: Divide each step into 16 microsteps
    uint16_t total_steps = microstep_count / microsteps_per_step;

    for (uint16_t step = 0; step < total_steps; step++) {
        for (uint16_t microstep = 0; microstep < microsteps_per_step; microstep++) {
            // Perform a fraction of the step
            a_28byj_48_rotate(step_mode, time_delay_us / microsteps_per_step, direction);
        }
    }

    return 0; // Success
}


/**
 * a_28byj_48_accel_decel_drive
 * Drive the motor with acceleration and deceleration.
 *
 * @param step_mode: The step mode (STEP_MODE_FULL or STEP_MODE_HALF).
 * @param total_steps: Total number of steps to move.
 * @param max_speed_rpm: Maximum speed in RPM.
 * @param acceleration: Steps to accelerate to max speed.
 * @param deceleration: Steps to decelerate from max speed.
 * @param direction: Direction of rotation (1 for clockwise, 0 for counterclockwise).
 *
 * @return 0 if successful, 1 if an error occurs.
 */
uint8_t a_28byj_48_accel_decel_drive(motor_step_mode_t step_mode, uint16_t total_steps, float max_speed_rpm, uint16_t acceleration, uint16_t deceleration, uint8_t direction)
{
    uint16_t time_delay_us;
    uint16_t current_speed_step = 0;

    // Accelerate
    for (uint16_t step = 0; step < acceleration && step < total_steps; step++) {
        current_speed_step++;
        time_delay_us = a_28byj_48_set_speed(step_mode, (max_speed_rpm * current_speed_step) / acceleration);
        a_28byj_48_rotate(step_mode, time_delay_us, direction);
    }

    // Constant speed
    for (uint16_t step = acceleration; step < total_steps - deceleration; step++) {
        a_28byj_48_rotate(step_mode, time_delay_us, direction);
    }

    // Decelerate
    for (uint16_t step = 0; step < deceleration && step < total_steps; step++) {
        current_speed_step--;
        time_delay_us = a_28byj_48_set_speed(step_mode, (max_speed_rpm * current_speed_step) / deceleration);
        a_28byj_48_rotate(step_mode, time_delay_us, direction);
    }

    return 0; // Success
}


/**********************************************************************
 * 函数名称： a_28byj_84_test
 * 功能描述： 步进电机旋转固定角度测试程序
 * 输入参数： 无
 * 输出参数： 无
 * 返 回 值： 无
 * 修改日期        版本号     修改人        修改内容
 * -----------------------------------------------
 * 2024/07/18        V1.1     韦东山       创建
 ***********************************************************************/
void a_28byj_84_test(void)
{
    a_28byj_48_init(&htim4);

    motor_step_mode_t step_mode = STEP_MODE_HALF; // Set the desired step mode
    uint16_t time_delay_us = 1000; // Set delay between steps

    for (uint8_t i = 0; i < 100; i++)
    {
        a_28byj_48_step_angle(step_mode, 90, 1);
        delay_s(2);
    }
   
}

// Function to perform the operation within a range
void perform_motion_within_range(float start_angle, float end_angle, int repetitions)
{
    for (int repeat = 0; repeat < repetitions; repeat++)
    {
        float speed_rpm = 5.0;       // Initial speed
        float speed_increment = 5.0; // Speed increment for each 30-degree section

        for (float angle = start_angle; angle < end_angle; angle += 30)
        {
            // Calculate speed for this range
            uint16_t time_delay_us = a_28byj_48_set_speed(STEP_MODE_HALF, speed_rpm);

            // Perform back-and-forth motion 5 times in the current 30-degree range
            for (int swing = 0; swing < 5; swing++)
            {
                a_28byj_48_step_angle(STEP_MODE_HALF, 30, 1); // Forward
                a_28byj_48_step_angle(STEP_MODE_HALF, 30, 0); // Backward
            }

            speed_rpm += speed_increment; // Increase speed for the next range
        }

        // Perform mirror motion from end_angle back to start_angle
        for (float angle = end_angle - 30; angle >= start_angle; angle -= 30)
        {
            speed_rpm -= speed_increment; // Decrease speed for the reverse range
            uint16_t time_delay_us = a_28byj_48_set_speed(STEP_MODE_HALF, speed_rpm);

            // Perform back-and-forth motion 5 times in the current 30-degree range
            for (int swing = 0; swing < 5; swing++)
            {
                a_28byj_48_step_angle(STEP_MODE_HALF, 30, 1); // Forward
                a_28byj_48_step_angle(STEP_MODE_HALF, 30, 0); // Backward
            }
        }
    }
}


/**********************************************************************
 * 函数名称： test_motor_motion
 * 功能描述： 步进电机功能测试程序
 * 输入参数： 无
 * 输出参数： 无
 * 返 回 值： 无
 * 修改日期        版本号     修改人        修改内容
 * -----------------------------------------------
 * 2024/07/18        V1.1     韦东山       创建
 ***********************************************************************/
void test_motor_motion(void) {

    a_28byj_48_init(&htim4);

    int32_t current_position = 0;

    while (1)
    {
        // Perform the operation from 0° to 180°
        perform_motion_within_range(0, 180, 3);

        // Perform the operation from 180° to 360°
        perform_motion_within_range(180, 360, 1);
    }
}
