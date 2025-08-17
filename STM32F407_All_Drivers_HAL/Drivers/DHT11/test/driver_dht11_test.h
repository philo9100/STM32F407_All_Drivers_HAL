#ifndef __DRIVER_DHT11_TEST_H__
#define __DRIVER_DHT11_TEST_H__

#include "driver_dht11_interface.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @defgroup dht11_test_driver dht11 test driver function
 * @brief    dht11 test driver modules
 * @ingroup  dht11_driver
 * @{
 */

/**
 * @brief     read test
 * @param[in] times is the test times
 * @return    status code
 *            - 0 success
 *            - 1 read failed
 * @note      none
 */
uint8_t dht11_read_test(uint32_t times);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif
