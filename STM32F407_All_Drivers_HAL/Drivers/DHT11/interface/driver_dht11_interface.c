#include "driver_dht11_interface.h"

// static uint32_t GPIOC_IDR_ADDR = (((0x40000000UL + 0x00020000UL) + 0x0800UL) + 0x0010UL);

// static uint32_t GPIOC_ODR_ADDR = (((0x40000000UL + 0x00020000UL) + 0x0800UL) + 0x0014UL); 

/**
 * @brief  interface bus init
 * @return status code
 *         - 0 success
 *         - 1 bus init failed
 * @note   none
 */
uint8_t dht11_interface_init(void)
{
    HAL_GPIO_WritePin(DHT11_Data_GPIO_Port, DHT11_Data_Pin, GPIO_PIN_SET);

    return 0;
}

/**
 * @brief  interface bus deinit
 * @return status code
 *         - 0 success
 *         - 1 bus deinit failed
 * @note   none
 */
uint8_t dht11_interface_deinit(void)
{
    /* gpio deinit */
    HAL_GPIO_DeInit(DHT11_Data_GPIO_Port, DHT11_Data_Pin);

    return 0;
}

/**
 * @brief      interface bus read
 * @param[out] *value points to a value buffer
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
uint8_t dht11_interface_read(uint8_t *value)
{
    *value = HAL_GPIO_ReadPin(DHT11_Data_GPIO_Port, DHT11_Data_Pin);

    return 0;
}

/**
 * @brief     interface bus write
 * @param[in] value is the written value
 * @return    status code
 *            - 0 success
 *            - 1 write failed
 * @note      none
 */
uint8_t dht11_interface_write(uint8_t value)
{
    if (value)
    {
        HAL_GPIO_WritePin(DHT11_Data_GPIO_Port, DHT11_Data_Pin, GPIO_PIN_SET);
    }
    else
    {
        HAL_GPIO_WritePin(DHT11_Data_GPIO_Port, DHT11_Data_Pin, GPIO_PIN_RESET);
    }

    return 0;
}

/**
 * @brief     interface delay ms
 * @param[in] ms
 * @note      none
 */
void dht11_interface_delay_ms(uint32_t ms)
{
    delay_ms(ms);
}

/**
 * @brief     interface delay us
 * @param[in] us
 * @note      none
 */
void dht11_interface_delay_us(uint32_t us)
{
    delay_us(us);
}

/**
 * @brief interface enable the interrupt
 * @note  none
 */
void dht11_interface_enable_irq(void)
{
    /* 内联函数 用于直接操作处理器的中断控制寄存器 开启全局中断 恢复所有已启用的中断 */
    __enable_irq();
}

/**
 * @brief interface disable the interrupt
 * @note  none
 */
void dht11_interface_disable_irq(void)
{
    /* 内联函数 用于直接操作处理器的中断控制寄存器 禁用全局中断 禁用所有已启用的中断请求（不包括异常，如硬故障） */
    __disable_irq();
}

/**
 * @brief     interface print format data
 * @param[in] fmt is the format data
 * @note      none
 */
void dht11_interface_debug_print(const char *const fmt, ...)
{
    printf(fmt);
}
