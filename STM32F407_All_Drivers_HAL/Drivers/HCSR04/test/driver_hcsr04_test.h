#ifndef __DRIVER_HCSR04_READ_TEST_H__
#define __DRIVER_HCSR04_READ_TEST_H__

#include <driver_hcsr04_interface.h>

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @defgroup hcsr04_test_driver hcsr04 test driver function
 * @brief    hcsr04 test driver modules
 * @ingroup  hcsr04_driver
 * @{
 */

/**
 * @brief     read test
 * @param[in] times is the read times
 * @return    status code
 *            - 0 success
 *            - 1 test failed
 * @note      none
 */
uint8_t hcsr04_read_test(uint32_t times);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif
