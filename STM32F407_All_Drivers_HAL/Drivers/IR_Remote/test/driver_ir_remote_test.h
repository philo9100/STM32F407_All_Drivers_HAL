#ifndef __DRIVER_IR_REMOTE_RECEIVE_TEST_H__
#define __DRIVER_IR_REMOTE_RECEIVE_TEST_H__

#include "driver_ir_remote_interface.h"
#include "driver_ir_remote_send.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @defgroup ir_remote_test_driver ir_remote test driver function
 * @brief    ir_remote test driver modules
 * @ingroup  ir_remote_driver
 * @{
 */

/**
 * @brief  receive test irq
 * @return status code
 *         - 0 success
 *         - 1 run failed
 * @note   none
 */
uint8_t ir_remote_receive_test_irq_handler(void);

/**
 * @brief     receive test
 * @param[in] times is the test times
 * @return    status code
 *            - 0 success
 *            - 1 test failed
 * @note      none
 */
uint8_t ir_remote_receive_test(uint32_t times);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif
