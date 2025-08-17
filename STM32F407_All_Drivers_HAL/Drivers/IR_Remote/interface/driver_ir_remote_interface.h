#ifndef __DRIVER_IR_REMOTE_INTERFACE_H__
#define __DRIVER_IR_REMOTE_INTERFACE_H__

#include "driver_ir_remote.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @defgroup ir_remote_interface_driver ir_remote interface driver function
 * @brief    ir_remote interface driver modules
 * @ingroup  ir_remote_driver
 * @{
 */

/**
 * @brief     interface timestamp read
 * @param[in] *t points to an ir_remote_time structure
 * @return    status code
 *            - 0 success
 *            - 1 read failed
 * @note      none
 */
uint8_t ir_remote_interface_timestamp_read(ir_remote_time_t *t);

/**
 * @brief     interface delay ms
 * @param[in] ms
 * @note      none
 */
void ir_remote_interface_delay_ms(uint32_t ms);

/**
 * @brief     interface print format data
 * @param[in] fmt is the format data
 * @note      none
 */
void ir_remote_interface_debug_print(const char *const fmt, ...);

/**
 * @brief     interface receive callback
 * @param[in] *data points to an ir_remote_t structure
 * @note      none
 */
void ir_remote_interface_receive_callback(ir_remote_t *data);


uint8_t ir_remote_interface_timer_init(void);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif
