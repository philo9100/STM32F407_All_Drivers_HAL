#include "driver_ec11_interface.h"

static uint64_t gs_microseconds = 0;


uint8_t ec11_interface_timestamp_read(ec11_time_t *t)
{
    t->ms = get_timestamp_ms();
    t->us = get_timestamp_us();
    return 0;
}

uint8_t ec11_interface_key_read(uint8_t *value)
{
    *value = HAL_GPIO_ReadPin(EC11_KEY_GPIO_Port, EC11_KEY_Pin);
    return 0;
}

uint8_t ec11_interface_s2_read(uint8_t *value)
{
    *value = HAL_GPIO_ReadPin(EC11_S2_GPIO_Port, EC11_S2_Pin);
    return 0;
}


void ec11_interface_delay_us(uint32_t us)
{
    delay_us(us);
}


void ec11_interface_delay_ms(uint32_t ms)
{
    delay_ms(ms);
}

void ec11_interface_debug_print(const char *const fmt, ...)
{
    printf(fmt);
}
