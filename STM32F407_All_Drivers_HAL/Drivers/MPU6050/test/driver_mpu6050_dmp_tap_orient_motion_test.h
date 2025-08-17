#ifndef DRIVER_MPU6050_DMP_TAP_ORIENT_MOTION_TEST_H
#define DRIVER_MPU6050_DMP_TAP_ORIENT_MOTION_TEST_H

#include "driver_mpu6050_interface.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @addtogroup mpu6050_test_driver
 * @{
 */

/**
 * @brief  dmp tap orient motion test irq
 * @return status code
 *         - 0 success
 *         - 1 run failed
 * @note   none
 */
uint8_t mpu6050_dmp_tap_orient_motion_test_irq_handler(void);

/**
 * @brief     dmp test
 * @param[in] addr is the iic device address
 * @return    status code
 *            - 0 success
 *            - 1 test failed
 * @note      none
 */
uint8_t mpu6050_dmp_tap_orient_motion_test(mpu6050_address_t addr);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif
