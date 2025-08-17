#ifndef __DRIVER_SSD1306_DISPLAY_TEST_H__
#define __DRIVER_SSD1306_DISPLAY_TEST_H__

#include "driver_ssd1306_interface.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @brief     display test
 * @param[in] interface is the interface type
 * @param[in] addr is the iic device address
 * @return    status code
 *            - 0 success
 *            - 1 test failed
 * @note      none
 */
uint8_t ssd1306_display_test(ssd1306_address_t addr);

uint8_t ssd1306_test(ssd1306_address_t addr);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif
