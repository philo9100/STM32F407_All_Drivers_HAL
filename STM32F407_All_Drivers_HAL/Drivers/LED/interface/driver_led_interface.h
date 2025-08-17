#ifndef __DRIVER_LED_INTERFACE_H__
#define __DRIVER_LED_INTERFACE_H__

#include "driver_led.h"
#include "gpio.h"
#include "delay.h"


#ifdef __cplusplus
extern "C"
{
#endif

uint8_t led_interface_gpio_init(void);
uint8_t led_interface_gpio_deinit(void);
uint8_t led_interface_gpio_write(uint32_t GPIO_Port, uint16_t GPIO_Pin, uint8_t GPIO_State);
uint8_t led_interface_gpio_read(uint32_t GPIO_Port, uint16_t GPIO_Pin);
uint8_t led_interface_gpio_toggle(uint32_t GPIO_Port, uint16_t GPIO_Pin);

void led_interface_delay_ms(uint16_t ms);
void led_interface_delay_us(uint16_t us);
void led_interface_debug_printf(const char *fmt, ...);


#ifdef __cplusplus
}
#endif

#endif