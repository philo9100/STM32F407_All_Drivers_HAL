#include "driver_led_test.h"

void led_test(void)
{
    uint8_t res;
    led_handle_t handle;
    led_t led0 = {LED0_GPIO_Port, LED0_Pin};
    led_t led1 = {LED1_GPIO_Port, LED1_Pin};

    DRIVER_LED_REGISTER_INIT(&handle, led_handle_t);
    DRIVER_LED_REGISTER_GPIO_INIT(&handle, led_interface_gpio_init);
    DRIVER_LED_REGISTER_GPIO_DEINIT(&handle, led_interface_gpio_deinit);
    DRIVER_LED_REGISTER_GPIO_WRITE(&handle, led_interface_gpio_write); 
    DRIVER_LED_REGISTER_GPIO_READ(&handle, led_interface_gpio_read);
    DRIVER_LED_REGISTER_GPIO_TOGGLE(&handle, led_interface_gpio_toggle);
    DRIVER_LED_REGISTER_DELAY_US(&handle, led_interface_delay_us);
    DRIVER_LED_REGISTER_DELAY_MS(&handle, led_interface_delay_ms);
    DRIVER_LED_REGISTER_DEBUG_PRINTF(&handle, led_interface_debug_printf);  


    res = led_init(&handle);
    if (res != 0)
    {
        led_interface_debug_printf("led init failed");
    }

    // for (uint8_t i = 0; i < 3; i++)
    // {
    //     led_on(&handle, &led0);
    //     led_on(&handle, &led1);

    //     led_interface_delay_ms(5000);

    //     led_off(&handle, &led0);
    //     led_off(&handle, &led1);
    // }
    
    for (uint8_t i = 0; i < 3; i++)
    {
        led_toggle(&handle, &led0);
        delay_ms(1000);
        led_toggle(&handle, &led1);
        delay_ms(1000);
    }
    
    for (uint8_t i = 0; i < 5; i++)
    {
        led_blinking(&handle, &led0, 1000, 1000);
    }
    
}