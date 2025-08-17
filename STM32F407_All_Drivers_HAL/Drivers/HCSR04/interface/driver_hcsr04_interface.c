#include "driver_hcsr04_interface.h"

/**
 * @brief  interface trig init
 * @return status code
 *         - 0 success
 *         - 1 trig init failed
 * @note   none
 */
uint8_t hcsr04_interface_trig_init(void)
{
    // HAL_GPIO_WritePin(SR04_TRIG_GPIO_Port, SR04_TRIG_Pin, GPIO_PIN_SET);
    return 0;
}

/**
 * @brief  interface trig deinit
 * @return status code
 *         - 0 success
 *         - 1 trig deinit failed
 * @note   none
 */
uint8_t hcsr04_interface_trig_deinit(void)
{
    return 0;
}

/**
 * @brief     interface trig write
 * @param[in] value is the written value
 * @return    status code
 *            - 0 success
 *            - 1 trig write failed
 * @note      none
 */
uint8_t hcsr04_interface_trig_write(uint8_t value)
{
    HAL_GPIO_WritePin(SR04_TRIG_GPIO_Port, SR04_TRIG_Pin, value);
    return 0;
}

/**
 * @brief  interface echo init
 * @return status code
 *         - 0 success
 *         - 1 echo init failed
 * @note   none
 */
uint8_t hcsr04_interface_echo_init(void)
{
    return 0;
}

/**
 * @brief  interface echo deinit
 * @return status code
 *         - 0 success
 *         - 1 trig echo failed
 * @note   none
 */
uint8_t hcsr04_interface_echo_deinit(void)
{
    return 0;
}

/**
 * @brief      interface echo read
 * @param[out] *value points to a value buffer
 * @return     status code
 *             - 0 success
 *             - 1 echo read failed
 * @note       none
 */
uint8_t hcsr04_interface_echo_read(uint8_t *value)
{
    *value = HAL_GPIO_ReadPin(SR04_ECHO_GPIO_Port, SR04_ECHO_Pin);
    return 0;
}

/**
 * @brief      interface timestamp read
 * @param[out] *t points to a time structure
 * @return     status code
 *             - 0 success
 *             - 1 timestamp read failed
 * @note       none
 */
uint8_t hcsr04_interface_timestamp_read(hcsr04_time_t *t)
{
    t->millisecond = get_timestamp_ms();
    t->microsecond = get_timestamp_us();
    return 0;
}

/**
 * @brief     interface delay us
 * @param[in] us
 * @note      none
 */
void hcsr04_interface_delay_us(uint32_t us)
{
    delay_us(us);
}

/**
 * @brief     interface delay ms
 * @param[in] ms
 * @note      none
 */
void hcsr04_interface_delay_ms(uint32_t ms)
{
    delay_ms(ms);
}

/**
 * @brief     interface print format data
 * @param[in] fmt is the format data
 * @note      none
 */
void hcsr04_interface_debug_print(const char *const fmt, ...)
{
    printf(fmt);
}
