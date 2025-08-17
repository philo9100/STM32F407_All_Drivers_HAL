#include "driver_led_interface.h"

/**
 * 实现 led 所在硬件操作 GPIO 外设的接口即可
 */


uint8_t led_interface_gpio_init(void)
{
    // GPIO_InitTypeDef GPIO_InitStruct = {0};

    // /* GPIO Ports Clock Enable */
    // __HAL_RCC_GPIOF_CLK_ENABLE();

    // /*Configure GPIO pin Output Level */
    // HAL_GPIO_WritePin(GPIOF, GPIO_PIN_9 | GPIO_PIN_10, GPIO_PIN_RESET);

    // /*Configure GPIO pin : PF9|10 */
    // GPIO_InitStruct.Pin = LED0_Pin | LED1_Pin;
    // GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    // GPIO_InitStruct.Pull = GPIO_NOPULL;
    // GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    // HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

    /* 上面注释的这一堆流程都在下面这个函数中实现了 */
    MX_GPIO_Init();

    return 0;
}

uint8_t led_interface_gpio_deinit(void)
{
    HAL_GPIO_DeInit(GPIOF, LED0_Pin | LED1_Pin);
    return 0;
}

/**
 * @brief
 * @param GPIO_Port GPIO 外设地址
 * @param GPIO_Pin  GPIO 引脚
 * @param GPIO_State
 * @return
 */
uint8_t led_interface_gpio_write(uint32_t GPIO_Port, uint16_t GPIO_Pin, uint8_t GPIO_State)
{
    if (GPIO_State == LED_PIN_STATE_RESET)
    {
        HAL_GPIO_WritePin((GPIO_TypeDef*)GPIO_Port, GPIO_Pin, GPIO_PIN_RESET);
    }
    else
    {
        HAL_GPIO_WritePin((GPIO_TypeDef*)GPIO_Port, GPIO_Pin, GPIO_PIN_SET);
    }
    return 0;
}

uint8_t led_interface_gpio_read(uint32_t GPIO_Port, uint16_t GPIO_Pin)
{
    return HAL_GPIO_ReadPin((GPIO_TypeDef*)GPIO_Port, GPIO_Pin);
}

uint8_t led_interface_gpio_toggle(uint32_t GPIO_Port, uint16_t GPIO_Pin)
{
    HAL_GPIO_TogglePin((GPIO_TypeDef*)GPIO_Port, GPIO_Pin);
    return 0;
}

void led_interface_delay_ms(uint16_t ms)
{
    delay_ms(ms);
}

void led_interface_delay_us(uint16_t us)
{
    delay_us(us);
}

void led_interface_debug_printf(const char *fmt, ...)
{
    printf(fmt);
}