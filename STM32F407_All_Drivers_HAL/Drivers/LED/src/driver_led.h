#ifndef __DRIVER_LED_H__
#define __DRIVER_LED_H__

/* 移植驱动时，要包含有如下头文件 */

// #include "stdio.h"
// #include "stdlib.h"
// #include "stdint.h"
// #include "string.h"

/* 上面这些头文件我已经添加进 main.h 中 */

#include "main.h"

#ifdef __cplusplus
extern "C"
{
#endif

/* 移植驱动时，只需要修改 LED 所在 GPIOx 外设的寄存器地址和引脚，在 driver_led_interface.c 中实现接口即可 */
#define LED0_Pin GPIO_PIN_9
#define LED1_Pin GPIO_PIN_10
#define LED0_GPIO_Port (0x40000000UL + 0x00020000UL + 0x1400UL) /* GPIOF 外设寄存器地址 */
#define LED1_GPIO_Port (0x40000000UL + 0x00020000UL + 0x1400UL) /* GPIOF 外设寄存器地址 */

typedef enum
{
    LED_PIN_STATE_SET = 0x01,
    LED_PIN_STATE_RESET = 0x00,
} led_pin_state_t;

typedef struct led_s
{
    uint32_t GPIO; /* GPIOx 外设寄存器地址 */
    uint16_t GPIO_Pin;
} led_t;

typedef struct led_handle_s
{
    uint8_t (*gpio_init)(void);
    uint8_t (*gpio_deinit)(void);
    uint8_t (*gpio_write)(uint32_t GPIO_Port, uint16_t GPIO_Pin, uint8_t GPIO_State);
    uint8_t (*gpio_read)(uint32_t GPIO_Port, uint16_t GPIO_Pin);
    uint8_t (*gpio_toggle)(uint32_t GPIO_Port, uint16_t GPIO_Pin);
    void (*delay_us)(uint16_t us);
    void (*delay_ms)(uint16_t ms);
    void (*debug_printf)(const char *fmt, ...);
    uint8_t inited;

} led_handle_t;

#define DRIVER_LED_REGISTER_INIT(HANDLE, STRUCTURE)     memset(HANDLE, 0, sizeof(STRUCTURE))

#define DRIVER_LED_REGISTER_GPIO_INIT(HANDLE, FUC)      (HANDLE)->gpio_init = FUC

#define DRIVER_LED_REGISTER_GPIO_DEINIT(HANDLE, FUC)    (HANDLE)->gpio_deinit = FUC

#define DRIVER_LED_REGISTER_GPIO_WRITE(HANDLE, FUC)     (HANDLE)->gpio_write = FUC

#define DRIVER_LED_REGISTER_GPIO_READ(HANDLE, FUC)      (HANDLE)->gpio_read = FUC

#define DRIVER_LED_REGISTER_GPIO_TOGGLE(HANDLE, FUC)    (HANDLE)->gpio_toggle = FUC

#define DRIVER_LED_REGISTER_DELAY_US(HANDLE, FUC)       (HANDLE)->delay_us = FUC

#define DRIVER_LED_REGISTER_DELAY_MS(HANDLE, FUC)       (HANDLE)->delay_ms = FUC

#define DRIVER_LED_REGISTER_DEBUG_PRINTF(HANDLE, FUC)   (HANDLE)->debug_printf = FUC

uint8_t led_init(led_handle_t *handle);

uint8_t led_deinit(led_handle_t *handle);

uint8_t led_on(led_handle_t *handle, led_t *led);

uint8_t led_off(led_handle_t *handle, led_t *led);

uint8_t led_toggle(led_handle_t *handle, led_t *led);

uint8_t led_blinking(led_handle_t *handle, led_t *led, uint16_t on_time, uint16_t off_time);

#ifdef __cplusplus
}
#endif

#endif
