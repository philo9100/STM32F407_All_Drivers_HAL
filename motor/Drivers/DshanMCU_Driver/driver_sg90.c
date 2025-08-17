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


#include "driver_sg90.h"
#include "tim.h"

/**
 * @brief Timer handle definition
 */
static TIM_HandleTypeDef sg90_tim_handle;

#define SG90_GPIO_Port          GPIOB           /* Timer pin port used by SG90 */
#define SG90_GPIO_Pin           GPIO_PIN_15     /* Timer pin used by SG90 */

#define SG90_IN1                TIM_CHANNEL_2   /* Timer channel for outputting PWM signal */

#define SG90_MIN_PULSE_WIDTH    100             /* Minimum pulse width period obtained by test 200 us */
#define SG90_MAX_PULSE_WIDTH    1200            /* Maximum pulse width period obtained by test 1200 us */
#define SG90_MIN_ANGLE          0               /* Minimum rotation angle */
#define SG90_MAX_ANGLE          180             /* Maximum rotation angle */

#define TIMER_FREQUENCY         1000000         /* Timer counter frequency 1 MHz */

/**********************************************************************
 * 函数名称： sg90_init
 * 功能描述： sg90的初始化函数
 * 输入参数： tim_handle - 定时器句柄
 * 输出参数： 无
 * 返 回 值： 0 - 成功, 其他 - 失败
 * 修改日期：      版本号     修改人	      修改内容
 * -----------------------------------------------
 * 2024/07/18	     V1.1	  韦东山	      创建
 ***********************************************************************/
uint8_t sg90_init(TIM_HandleTypeDef *tim_handle)
{
    sg90_tim_handle = *tim_handle;
    TIM_OC_InitTypeDef sConfig = {0};

    /* Configure timer for 1 MHz frequency */
    sg90_tim_handle.Init.Prescaler = (SystemCoreClock / TIMER_FREQUENCY) - 1;
    sg90_tim_handle.Init.CounterMode = TIM_COUNTERMODE_UP;
    sg90_tim_handle.Init.Period = 20000 - 1;                                    /* Provides 20ms PWM cycle */
    sg90_tim_handle.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    sg90_tim_handle.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    if (HAL_TIM_PWM_Init(&sg90_tim_handle) != HAL_OK)
    {
        return 1;                                                               /* Initialization failed */
    }

    /* Configure PWM channel */
    sConfig.OCMode = TIM_OCMODE_PWM1;
    sConfig.Pulse = SG90_MIN_PULSE_WIDTH;                                       /* Default Starting at 0� */ 
    sConfig.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfig.OCFastMode = TIM_OCFAST_DISABLE;
    if (HAL_TIM_PWM_ConfigChannel(&sg90_tim_handle, &sConfig, SG90_IN1) != HAL_OK)
    {
        return 2;                                                               /* Channel configuration failed */
    }

    HAL_TIM_PWM_Start(&sg90_tim_handle, SG90_IN1);
    
    /* Initialization success */
    return 0;
}

/**********************************************************************
 * 函数名称： sg90_set_angle
 * 功能描述： sg90设置旋转角度
 * 输入参数： angle - 目标角度
 * 输出参数： 无
 * 返 回 值： 无
 * 修改日期：      版本号     修改人	      修改内容
 * -----------------------------------------------
 * 2024/07/18	     V1.1	  韦东山	      创建
 ***********************************************************************/
uint8_t sg90_set_angle(uint8_t angle)
{
    if (angle < SG90_MIN_ANGLE)
    {
        angle = SG90_MIN_ANGLE;
    }
    else if(angle > SG90_MAX_ANGLE)
    {
        angle = SG90_MAX_ANGLE;
    }
    
    /* Calculate the corresponding pulse width */
    /* 
    (SG90_MAX_PULSE_WIDTH - SG90_MIN_PULSE_WIDTH) / (SG90_MAX_ANGLE - SG90_MIN_ANGLE) 
    equals to the pulse width corresponding to per degree 
    */
    uint32_t pulse_width = SG90_MIN_PULSE_WIDTH +
                            ((SG90_MAX_PULSE_WIDTH - SG90_MIN_PULSE_WIDTH) / (SG90_MAX_ANGLE - SG90_MIN_ANGLE)) * angle;

    /* Set the pulse width */
    __HAL_TIM_SET_COMPARE(&sg90_tim_handle, SG90_IN1, pulse_width);

    return 0;
}

/**********************************************************************
 * 函数名称： sg90_test
 * 功能描述： sg90测试程序
 * 输入参数： 无
 * 输出参数： 无
 *            无
 * 返 回 值： 无
 * 修改日期        版本号     修改人        修改内容
 * -----------------------------------------------
 * 2024/07/18        V1.1     韦东山       创建
 ***********************************************************************/
void sg90_test(void)
{
    sg90_init(&htim12);

    while (1)
    {
        /************* 功能测试 *****************/
        for (uint8_t i = 0; i < 3; i++)
        {
            sg90_set_angle(0);
            HAL_Delay(200);
            sg90_set_angle(180);
            HAL_Delay(200);

            // 进行测试调节
            for (uint8_t angle = 0; angle <= 180; angle += 30)
            {
                sg90_set_angle(angle);
                HAL_Delay(300);
            }
        }

    }
}
