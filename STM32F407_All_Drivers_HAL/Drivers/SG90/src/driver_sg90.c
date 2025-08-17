#include "driver_sg90.h"

/**
 * @brief Timer handle definition
 */
static TIM_HandleTypeDef sg90_tim_handle;

#define SG90_GPIO_Port          GPIOB
#define SG90_GPIO_Pin           GPIO_PIN_15

#define SG90_IN1                TIM_CHANNEL_2


#define SG90_MIN_PULSE_WIDTH    200             /* 0° 对应的脉冲宽度单位为 500 us */
#define SG90_MAX_PULSE_WIDTH    1200            /* 180° 对应的脉冲宽度单位为 2500 us */
#define SG90_MIN_ANGLE          0               /* 最小角度 */
#define SG90_MAX_ANGLE          180             /* 最大角度 */

#define TIMER_FREQUENCY         1000000         /* 定时器计数器频率为 1 MHz（1us为一个周期）*/

/* 
    舵机的控制信号为周期等于 20ms 的脉宽调制（PWM）信号，其中脉冲宽度从 0.5ms-2.5ms 相对应 
    舵盘的角度从 0-180 度，呈线性变化。也就是说，给舵机提供一定的脉宽，它的输出轴就会保持在一个相对应的角度上
    无论外界转矩怎么改变，直到给它提供另外的脉宽信号，它才会改变输出角度到新的对应的位置上。

    舵机内部有一个基准电路，需要提供周期是 20ms 的信号，宽度 1.5ms 为基准信号，通过比较器将外加信号与基准信号相比较
    判断出方向和大小，从而产生电机的转动。

    控制电路板接受来自信号线相应地 PWM 控制信号，进而控制电机转动，电机带动一系列齿轮组，减速后传动至输出舵盘。
    舵机的输出轴和位置反馈电位计是相连的，舵盘转动的同时，带动位置反馈电位计，电位计将输出一个电压信号到控制电路板，进行反馈
    然后控制电路板根据所在位置决定电机的转动方向和速度，从而达到目标位置后停止。

    舵机的控制需要MCU产生一个周期为 20ms 的脉冲信号，以 0.5ms 到 2.5ms 的高电平来控制舵机的转动角度

    SG90为模拟舵机：需要不断发送相应角度的PWM信号，才能旋转到指定位置
*/


/**
 * @brief 
 * @param tim_handle 
 * @return 
 */
uint8_t sg90_init(TIM_HandleTypeDef *tim_handle)
{
    sg90_tim_handle = *tim_handle;
    TIM_OC_InitTypeDef sConfig = {0};

    /* Configure timer for 1 MHz frequency */
    sg90_tim_handle.Init.Prescaler = (SystemCoreClock / TIMER_FREQUENCY) - 1;
    sg90_tim_handle.Init.CounterMode = TIM_COUNTERMODE_UP;
    sg90_tim_handle.Init.Period = 20000 - 1; /* provides 20ms PWM cycle */
    sg90_tim_handle.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    sg90_tim_handle.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    if (HAL_TIM_PWM_Init(&sg90_tim_handle) != HAL_OK) {
        return 1; /* Initialization failed */
    }

    sConfig.OCMode = TIM_OCMODE_PWM1;
    sConfig.Pulse = SG90_MIN_PULSE_WIDTH; /* Default Starting at 0° */ 
    sConfig.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfig.OCFastMode = TIM_OCFAST_DISABLE;
    if (HAL_TIM_PWM_ConfigChannel(&sg90_tim_handle, &sConfig, SG90_IN1) != HAL_OK)
    {
        return 2; /* Channel configuration failed */
    }

    HAL_TIM_PWM_Start(&sg90_tim_handle, SG90_IN1);
    
    /* Initialization success */
    return 0;
}

/**
 * @brief 
 * @param angle 
 * @return 
 */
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

uint8_t testwidth(void)
{
    uint32_t pulse_width = 200;
    __HAL_TIM_SET_COMPARE(&sg90_tim_handle, SG90_IN1, pulse_width);
    while (1)
    {
        pulse_width += 20;
        __HAL_TIM_SET_COMPARE(&sg90_tim_handle, SG90_IN1, pulse_width);
        HAL_Delay(500);
    }   
}

