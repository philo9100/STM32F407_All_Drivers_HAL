#include "driver_ir_remote_interface.h"
#include "timestamp.h"
#include "delay.h"
#include "stdarg.h"

/**
 * @brief timer var definition
 */
static uint64_t gs_second = 0;

/**
 * @brief timer callback
 * @param us is the timer cnt
 */
static void gs_tim_irq(uint32_t us)
{   
    gs_second += us / 1000000;
}

/**
 * @brief interface timer init
 * @param  
 * @return 0 - success  1 - failed
 */
uint8_t ir_remote_interface_timer_init(void)
{
    /* timer init */
    if (tim_init(1000000, gs_tim_irq) != 0)
    {
        return 1;
    }
    
    /* timer start */
    if (tim_start() != 0)
    {
        return 1;
    }
    
    return 0;
} 

/**
 * @brief     interface timestamp read
 * @param[in] *t points to an ir_remote_time structure
 * @return    status code
 *            - 0 success
 *            - 1 read failed
 * @note      none
 */
uint8_t ir_remote_interface_timestamp_read(ir_remote_time_t *t)
{
    t->s = gs_second;
    t->us = tim_get_handle()->Instance->CNT;
    return 0;
}

/**
 * @brief     interface delay ms
 * @param[in] ms
 * @note      none
 */
void ir_remote_interface_delay_ms(uint32_t ms)
{
    delay_ms((uint16_t)ms);
}

/**
 * @brief     interface print format data
 * @param[in] fmt is the format data
 * @note      none
 */
void ir_remote_interface_debug_print(const char *const fmt, ...)
{
    // char str[256];
    // uint16_t len;
    // va_list args;
    
    // memset((char *)str, 0, sizeof(char) * 256); 
    // va_start(args, fmt);
    // vsnprintf((char *)str, 255, (char const *)fmt, args);
    // va_end(args);
    
    // len = strlen((char *)str);
    // extern UART_HandleTypeDef huart1;
    // HAL_UART_Transmit_IT(&huart1, (uint8_t *)str, len);
    printf(fmt);
    // fflush(stdout);
}

/**
 * @brief     interface receive callback
 * @param[in] *data points to an ir_remote_t structure
 * @note      none
 */
void ir_remote_interface_receive_callback(ir_remote_t *data)
{
    switch (data->status)
    {
        case IR_REMOTE_STATUS_OK :
        {
            ir_remote_interface_debug_print("ir_remote: irq ok.\n");
            // ir_remote_interface_debug_print("ir_remote: add is 0x%02X and cmd is 0x%02X.\n", data->address, data->command);
            uint8_t add = data->address;
            uint8_t cmd = data->command;
            ir_remote_interface_debug_print("ir_remote: add is 0x%02x and cmd is 0x%02x.\r\n", add, cmd);

            break;
        }
        case IR_REMOTE_STATUS_REPEAT :
        {
            ir_remote_interface_debug_print("ir_remote: irq repeat.\n");
            ir_remote_interface_debug_print("ir_remote: add is 0x%02X and cmd is 0x%02X.\n", data->address, data->command);
            
            break;
        }
        case IR_REMOTE_STATUS_ADDR_ERR :
        {
            ir_remote_interface_debug_print("ir_remote: irq addr error.\n");
            
            break;
        }
        case IR_REMOTE_STATUS_CMD_ERR :
        {
            ir_remote_interface_debug_print("ir_remote: irq cmd error.\n");
            
            break;
        }
        case IR_REMOTE_STATUS_FRAME_INVALID :
        {
            ir_remote_interface_debug_print("ir_remote: irq frame invalid.\n");
            
            break;
        }
        default :
        {
            ir_remote_interface_debug_print("ir_remote: irq unknown status.\n");
            
            break;
        }
    }
}
