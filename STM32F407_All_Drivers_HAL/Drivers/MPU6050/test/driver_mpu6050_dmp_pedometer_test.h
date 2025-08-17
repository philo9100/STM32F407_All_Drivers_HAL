#ifndef DRIVER_MPU6050_DMP_PEDOMETER_TEST_H
#define DRIVER_MPU6050_DMP_PEDOMETER_TEST_H

#include "driver_mpu6050_interface.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @addtogroup mpu6050_test_driver
 * @{
 */

/**
 * @brief  dmp pedometer test irq
 * @return status code
 *         - 0 success
 *         - 1 run failed
 * @note   none
 */
uint8_t mpu6050_dmp_pedometer_test_irq_handler(void);

/**
 * @brief     dmp pedometer test
 * @param[in] addr is the iic device address
 * @param[in] times is the test times
 * @return    status code
 *            - 0 success
 *            - 1 test failed
 * @note      none
 */
uint8_t mpu6050_dmp_pedometer_test(mpu6050_address_t addr, uint32_t times);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif
