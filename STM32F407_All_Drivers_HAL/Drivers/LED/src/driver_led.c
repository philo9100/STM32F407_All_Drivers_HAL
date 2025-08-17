#include "driver_led.h"


uint8_t led_init(led_handle_t *handle)
{
    if (handle == NULL)
    {
        return 2;
    }
    if (handle->debug_printf == NULL)
    {
        return 3;
    }
    if (handle->gpio_init == NULL)
    {
        handle->debug_printf("led: gpio_init is NULL\r\n");
        return 3;
    }
    if (handle->gpio_deinit == NULL)
    {
        handle->debug_printf("led: gpio_deinit is NULL\r\n");
        return 3;
    }
    if (handle->gpio_write == NULL)
    {
        handle->debug_printf("led: gpio_write is NULL\r\n");
        return 3;
    }
    if (handle->gpio_read == NULL)
    {
        handle->debug_printf("led: gpio_read is NULL\r\n");
        return 3;
    }
    if (handle->gpio_toggle == NULL)
    {
        handle->debug_printf("led: gpio_toggle is NULL\r\n");
        return 3;
    }

    if (handle->gpio_init() != 0)
    {
        handle->debug_printf("led: gpio_init failed\r\n");
        return 1;
    }

    handle->inited = 1;
    return 0;
}

uint8_t led_deinit(led_handle_t *handle)
{
    if (handle == NULL) /* check handle */
    {
        return 2; /* return error */
    }
    if (handle->inited != 1) /* check handle initialization */
    {
        return 3; /* return error */
    }

    if (handle->gpio_deinit() != 0)
    {
        handle->debug_printf("led: gpio_deinit failed\r\n");
        return 1;
    }

    handle->inited = 0;
    return 0;
}

static uint8_t led_inited(led_handle_t *handle)
{
    if (handle == NULL)
    {
        return 2;
    }
    if (handle->inited != 1)
    {
        return 3;
    }
    return 0;
}

static uint8_t led_write_pin(led_handle_t *handle, led_t *led, led_pin_state_t Pin_State)
{
    if (led_inited(handle))
    {
        return 1;
    }

    if (handle->gpio_write(led->GPIO, led->GPIO_Pin, Pin_State) != 0)
    {
        handle->debug_printf("led: gpio_write failed\r\n");
        return 1;
    }

    return 0;
}

uint8_t led_on(led_handle_t *handle, led_t *led)
{
    if (led_write_pin(handle, led, LED_PIN_STATE_RESET) != 0)
    {
        handle->debug_printf("led: led_on failed\r\n");
        return 1;
    }
    return 0;
}

uint8_t led_off(led_handle_t *handle, led_t *led)
{
    if (led_write_pin(handle, led, LED_PIN_STATE_SET) != 0)
    {
        handle->debug_printf("led: led_off failed\r\n");
        return 1;
    }
    return 0;
}

uint8_t led_toggle(led_handle_t *handle, led_t *led)
{
    if (led_inited(handle))
    {
        return 1;
    }

    if (handle->gpio_toggle(led->GPIO, led->GPIO_Pin) != 0)
    {
        handle->debug_printf("led: gpio_toggle failed\r\n");
        return 1;
    }
    return 0;
}

uint8_t led_blinking(led_handle_t *handle, led_t *led, uint16_t on_time, uint16_t off_time)
{
    if (led_inited(handle))
    {
        return 1;
    }
    
    if (handle->gpio_toggle(led->GPIO, led->GPIO_Pin) != 0)
    {
        handle->debug_printf("led: gpio_toggle failed\r\n");
        return 1;
    }
    handle->delay_ms(on_time);
    
    if (handle->gpio_toggle(led->GPIO, led->GPIO_Pin) != 0)
    {
        handle->debug_printf("led: gpio_toggle failed\r\n");
        return 1;
    }
    handle->delay_ms(off_time);

    return 0;
}
