#ifndef DRIVER_MPU6050_REGISTER_TEST_H
#define DRIVER_MPU6050_REGISTER_TEST_H

#include "driver_mpu6050_interface.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @defgroup mpu6050_test_driver mpu6050 test driver function
 * @brief    mpu6050 test driver modules
 * @ingroup  mpu6050_driver
 * @{
 */

/**
 * @brief     register test
 * @param[in] addr is the iic device address
 * @return    status code
 *            - 0 success
 *            - 1 test failed
 * @note      none
 */
uint8_t mpu6050_register_test(mpu6050_address_t addr);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif
