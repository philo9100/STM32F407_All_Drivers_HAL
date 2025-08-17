#include "driver_drv8833.h"


static TIM_HandleTypeDef drv8833_tim_handle;

#define DRV8833_BIN1             TIM_CHANNEL_1
#define DRV8833_BIN2             TIM_CHANNEL_2

#define DRV8833_GPIO_Port        GPIOD
#define DRV8833_GPIO_Pin_BIN1    GPIO_PIN_12
#define DRV8833_GPIO_Pin_BIN1    GPIO_PIN_13


uint8_t drv8833_init(TIM_HandleTypeDef *tim_handle)
{
    drv8833_tim_handle = *tim_handle;
    // bin1.Instance = TIM4;
    // bin1.Init.Prescaler = 7-1;
    // bin1.Init.CounterMode = TIM_COUNTERMODE_UP;
    // bin1.Init.Period = 500-1;
    // bin1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    // bin1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    // if (HAL_TIM_Base_Init(&bin1) != HAL_OK)
    // {
    //     return 1;
    // }
    // return 0;
    
}


uint8_t drv8833_rotation_clockwise(uint8_t speed)
{
    TIM_OC_InitTypeDef sConfigOC = {0};
    uint16_t ARR = __HAL_TIM_GET_AUTORELOAD(&drv8833_tim_handle);

    if (speed > ARR)
    {
        speed = ARR;
    }
    
    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_ENABLE;

    sConfigOC.Pulse = (uint32_t)speed;
    if (HAL_TIM_PWM_ConfigChannel(&drv8833_tim_handle, &sConfigOC, DRV8833_BIN1) != HAL_OK)
    {
        return 1;
    }
    sConfigOC.Pulse = 0;
    if (HAL_TIM_PWM_ConfigChannel(&drv8833_tim_handle, &sConfigOC, DRV8833_BIN2) != HAL_OK)
    {
        return 2;
    }

    HAL_TIM_PWM_Start(&drv8833_tim_handle, DRV8833_BIN1);
    HAL_TIM_PWM_Start(&drv8833_tim_handle, DRV8833_BIN2);
    
    return 0;
}

uint8_t drv8833_rotation_counterclockwise(uint8_t speed)
{
    TIM_OC_InitTypeDef sConfigOC = {0};
    uint16_t ARR = __HAL_TIM_GET_AUTORELOAD(&drv8833_tim_handle);

    if (speed > ARR)
    {
        speed = ARR;
    }
    
    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_ENABLE;

    sConfigOC.Pulse = (uint32_t)speed;
    if (HAL_TIM_PWM_ConfigChannel(&drv8833_tim_handle, &sConfigOC, DRV8833_BIN2) != HAL_OK)
    {
        return 1;
    }
    sConfigOC.Pulse = 0;
    if (HAL_TIM_PWM_ConfigChannel(&drv8833_tim_handle, &sConfigOC, DRV8833_BIN1) != HAL_OK)
    {
        return 2;
    }

    HAL_TIM_PWM_Start(&drv8833_tim_handle, DRV8833_BIN1);
    HAL_TIM_PWM_Start(&drv8833_tim_handle, DRV8833_BIN2);
    
    return 0;
}

uint8_t drv8833_rotation_inertial(void)
{
    if(HAL_TIM_PWM_Stop(&drv8833_tim_handle, DRV8833_BIN1) != HAL_OK)
    {
        return 1;
    }

    if (HAL_TIM_PWM_Stop(&drv8833_tim_handle, DRV8833_BIN1) != HAL_OK)
    {
        return 2;
    }

    return 0;
} 

uint8_t drv8833_rotation_break(void)
{
    TIM_OC_InitTypeDef sConfigOC = {0};
    uint32_t ARR = __HAL_TIM_GET_AUTORELOAD(&drv8833_tim_handle);

    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_ENABLE;

    sConfigOC.Pulse = ARR;
    if (HAL_TIM_PWM_ConfigChannel(&drv8833_tim_handle, &sConfigOC, DRV8833_BIN2) != HAL_OK)
    {
        return 1;
    }
    sConfigOC.Pulse = ARR;
    if (HAL_TIM_PWM_ConfigChannel(&drv8833_tim_handle, &sConfigOC, DRV8833_BIN1) != HAL_OK)
    {
        return 2;
    }

    HAL_TIM_PWM_Start(&drv8833_tim_handle, DRV8833_BIN1);
    HAL_TIM_PWM_Start(&drv8833_tim_handle, DRV8833_BIN2);
    
    return 0;

}

