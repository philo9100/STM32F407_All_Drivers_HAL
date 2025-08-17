#include "driver_ir_remote_test.h"

static ir_remote_handle_t gs_handle;        /**< ir_remote handle */
static volatile uint8_t gs_flag;            /**< flag */

/**
 * @brief  receive test irq
 * @return status code
 *         - 0 success
 *         - 1 run failed
 * @note   none
 */
uint8_t ir_remote_receive_test_irq_handler(void)
{
    // ir_remote_irq_handler(&gs_handle);
    if (ir_remote_irq_handler(&gs_handle) != 0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

/**
 * @brief     interface receive callback
 * @param[in] *data points to an ir_remote_t structure
 * @note      none
 */
static void a_receive_callback(ir_remote_t *data)
{
    switch (data->status)
    {
        case IR_REMOTE_STATUS_OK :
        {
            ir_remote_interface_debug_print("ir_remote: irq ok.\r\n");
            // ir_remote_interface_debug_print("ir_remote: add is 0x%02X and cmd is 0x%02X.\r\n", data->address, data->command);
            uint8_t add = data->address;
            uint8_t cmd = data->command;
            ir_remote_interface_debug_print("ir_remote: add is 0x%02x and cmd is 0x%02x.\r\n", add, cmd);
            switch (cmd)
            {
            case 0x07:
                ir_remote_interface_debug_print("|<< |<< |<<\r\n");
                break;
            case 0x08:
                ir_remote_interface_debug_print("444444\r\n");
                break;
            case 0x09:
                ir_remote_interface_debug_print(">>|  >>|  >>|\r\n");
                break; 
            case 0x0c:
                ir_remote_interface_debug_print("111111\r\n");
                break;    
            case 0x0d:
                ir_remote_interface_debug_print("cccccc\r\n");
                break;
            case 0x15:
                ir_remote_interface_debug_print(">>>>>>\r\n");
                break;
            case 0x16:
                ir_remote_interface_debug_print("000000\r\n");
                break;
            case 0x18:
                ir_remote_interface_debug_print("222222\r\n");
                break;
            case 0x19:
                ir_remote_interface_debug_print("-------\r\n");
                break;
            case 0x1c:
                ir_remote_interface_debug_print("555555\r\n");
                break;
            case 0x40:
                ir_remote_interface_debug_print("+++++++++++++++++\r\n");
                break;
            case 0x42:
                ir_remote_interface_debug_print("7777777777777777777\r\n");
                break;
            case 0x43:
                ir_remote_interface_debug_print("back  back  back\r\n");
                break;
            case 0x45:
                ir_remote_interface_debug_print("power power power\r\n");
                break;
            case 0x44:
                ir_remote_interface_debug_print("test test test\r\n");
                break;
            case 0x47:
                ir_remote_interface_debug_print("menu  menu  menu\r\n");
                break;
            case 0x4a:
                ir_remote_interface_debug_print("999999999999999999\r\n");
                break;
            case 0x5e:
                ir_remote_interface_debug_print("33333333333333333\r\n");
                break;
            case 0x5a:
                ir_remote_interface_debug_print("66666666666666\r\n");
                break;
            case 0x52:
                ir_remote_interface_debug_print("8888888888888888\r\n");
                break;
            default:
                break;
            }

            gs_flag = 1;
            
            break;
        }
        case IR_REMOTE_STATUS_REPEAT :
        {
            ir_remote_interface_debug_print("ir_remote: irq repeat.\r\n");
            ir_remote_interface_debug_print("ir_remote: add is 0x%02X and cmd is 0x%02X.\r\n", data->address, data->command);
            
            break;
        }
        case IR_REMOTE_STATUS_ADDR_ERR :
        {
            ir_remote_interface_debug_print("ir_remote: irq addr error.\r\n");
            
            break;
        }
        case IR_REMOTE_STATUS_CMD_ERR :
        {
            ir_remote_interface_debug_print("ir_remote: irq cmd error.\r\n");
            
            break;
        }
        case IR_REMOTE_STATUS_FRAME_INVALID :
        {
            ir_remote_interface_debug_print("ir_remote: irq frame invalid.\r\n");
            
            break;
        }
        default :
        {
            ir_remote_interface_debug_print("ir_remote: irq unknown status.\r\n");
            
            break;
        }
    }

    if (data->status == IR_REMOTE_STATUS_OK)
    {   
        extern TIM_HandleTypeDef htim3;
        ir_remote_send_init(&htim3, TIM_CHANNEL_2);
        ir_remote_send_frame_data(data);
        ir_remote_interface_debug_print("ir_remote: send ok.\r\n");
    }
    
}

/**
 * @brief     receive test
 * @param[in] times is the test times
 * @return    status code
 *            - 0 success
 *            - 1 test failed
 * @note      none
 */
uint8_t ir_remote_receive_test(uint32_t times)
{
    uint8_t res;
    uint16_t timeout;
    uint32_t i;
    ir_remote_info_t info;
    
    /* link interface function */
    DRIVER_IR_REMOTE_LINK_INIT(&gs_handle, ir_remote_handle_t);
    DRIVER_IR_REMOTE_LINK_TIMESTAMP_READ(&gs_handle, ir_remote_interface_timestamp_read);
    DRIVER_IR_REMOTE_LINK_DELAY_MS(&gs_handle, ir_remote_interface_delay_ms);
    DRIVER_IR_REMOTE_LINK_DEBUG_PRINT(&gs_handle, ir_remote_interface_debug_print);
    DRIVER_IR_REMOTE_LINK_RECEIVE_CALLBACK(&gs_handle, a_receive_callback);
    
    /* get information */
    res = ir_remote_info(&info);
    if (res != 0)
    {
        ir_remote_interface_debug_print("ir_remote: get info failed.\r\n");
       
        return 1;
    }
    else
    {
        /* print chip info */
        ir_remote_interface_debug_print("ir_remote: chip is %s.\r\n", info.chip_name);
        // ir_remote_interface_debug_print("ir_remote: manufacturer is %s.\r\n", info.manufacturer_name);
        // ir_remote_interface_debug_print("ir_remote: interface is %s.\r\n", info.interface);
        // ir_remote_interface_debug_print("ir_remote: driver version is %d.%d.\r\n", info.driver_version / 1000, (info.driver_version % 1000) / 100);
        // ir_remote_interface_debug_print("ir_remote: min supply voltage is %0.1fV.\r\n", info.supply_voltage_min_v);
        // ir_remote_interface_debug_print("ir_remote: max supply voltage is %0.1fV.\r\n", info.supply_voltage_max_v);
        // ir_remote_interface_debug_print("ir_remote: max current is %0.2fmA.\r\n", info.max_current_ma);
        // ir_remote_interface_debug_print("ir_remote: max temperature is %0.1fC.\r\n", info.temperature_max);
        // ir_remote_interface_debug_print("ir_remote: min temperature is %0.1fC.\r\n", info.temperature_min);
    }
    
    /* init */
    res = ir_remote_init(&gs_handle);
    if (res != 0)
    {
        ir_remote_interface_debug_print("ir_remote: init failed.\r\n");
       
        return 1;
    }
    
    /* start receive test */
    ir_remote_interface_debug_print("ir_remote: start receive test.\r\n");
    
    /* loop */
    for (i = 0; i < times; i++)
    {
        /* 5s timeout */
        timeout = 500;
        
        /* init 0 */
        gs_flag = 0;
        
        /* check timeout */
        while (timeout != 0)
        {
            /* check the flag */
            /* 判断红外接收器的引脚是否产生中断 */
            if (gs_flag != 0)
            {
                break;
            }
            
            /* timeout -- */
            timeout--;
            
            /* delay 10ms */
            ir_remote_interface_delay_ms(10);
        }
        
        /* check the timeout */
        /* 判断是由于超时结束的循环，还是由于中断结束的循环 */
        if (timeout == 0)
        {
            /* receive timeout */
            ir_remote_interface_debug_print("ir_remote: receive timeout.\r\n");
            (void)ir_remote_deinit(&gs_handle);
                
            return 1;
        }
    }
    
    /* finish receive test */
    ir_remote_interface_debug_print("ir_remote: finish receive test.\r\n");
    (void)ir_remote_deinit(&gs_handle);
    
    return 0;
}
