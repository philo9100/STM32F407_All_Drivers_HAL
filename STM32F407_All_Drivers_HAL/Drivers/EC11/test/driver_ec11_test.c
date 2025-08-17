#include "driver_ec11_test.h"

static ec11_handle_t gs_handle;
static volatile uint8_t gs_flag;


uint8_t ec11_test_key_irq_handler(void)
{
    if (ec11_key_irq_handler(&gs_handle) != 0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}


uint8_t ec11_test_s1_irq_handler(void)
{
    if (ec11_s1_irq_handler(&gs_handle) != 0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

uint8_t ec11_test_s2_read_ird_handler(void)
{
    uint8_t test;

    if (ec11_interface_s2_read(&test) != 0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}



uint8_t ec11_test(uint32_t times)
{
    uint8_t res;
    uint16_t timeout;



    DRIVER_EC11_LINK_INIT(&gs_handle, ec11_handle_t);
    DRIVER_EC11_LINK_TIMESTAMP_READ(&gs_handle, ec11_interface_timestamp_read);
    DRIVER_EC11_LINK_KEY_READ(&gs_handle, ec11_interface_key_read);
    DRIVER_EC11_LINK_S2_READ(&gs_handle, ec11_interface_s2_read);
    DRIVER_EC11_LINK_DELAY_MS(&gs_handle, ec11_interface_delay_ms);
    DRIVER_EC11_LINK_DELAY_US(&gs_handle, ec11_interface_delay_us);
    DRIVER_EC11_LINK_DEBUG_PRINT(&gs_handle, ec11_interface_debug_print);

    res = ec11_init(&gs_handle);
    if (res != 0)
    {
        ec11_interface_debug_print("ec11: init failed.\r\n");
       
        return 1;
    }
    
    ec11_interface_debug_print("ec11: start receive test.\r\n");

    for (uint8_t i = 0; i < times; i++)
    {
        timeout = 500;

        gs_flag = 0;

         /* check timeout */
        while (timeout != 0)
        {
            /* check the flag */
            if (gs_flag != 0)
            {
                break;
            }
            
            /* timeout -- */
            timeout--;
            
            /* delay 10ms */
            ir_remote_interface_delay_ms(10);
        }

        if (timeout == 0)
        {
            ec11_interface_debug_print("ec11: receive timeout.\r\n");

            return 1;
        }
    }
    
    ec11_interface_debug_print("ec11: finish receive test.\r\n");

    return 0;
}
