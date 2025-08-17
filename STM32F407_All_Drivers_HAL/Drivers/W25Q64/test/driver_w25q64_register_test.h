#ifndef __DRIVER_W25QXX_REGISTER_TEST_H__
#define __DRIVER_W25QXX_REGISTER_TEST_H__

#include "driver_w25q64_interface.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @defgroup w25q64_test_driver w25q64 test driver function
 * @brief    w25q64 test driver modules
 * @ingroup  w25q64_driver
 * @{
 */

/**
 * @brief     register test
 * @param[in] type is the chip type
 * @param[in] interface is the chip interface
 * @param[in] dual_quad_spi_enable is a bool value
 * @return    status code
 *            - 0 success
 *            - 1 test failed
 * @note      none
 */
uint8_t w25q64_register_test(w25q64_type_t type, w25q64_interface_t interface, w25q64_bool_t dual_quad_spi_enable);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif
