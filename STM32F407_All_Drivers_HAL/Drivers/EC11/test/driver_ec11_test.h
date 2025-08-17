#ifndef __DRIVER_EC11_TEST_H__
#define __DRIVER_EC11_TEST_H__

#include "driver_ec11_interface.h"

#ifdef __cplusplus
extern "C" {
#endif


uint8_t ec11_test_key_irq_handler(void);

uint8_t ec11_test_s1_irq_handler(void);

uint8_t ec11_test_s2_read_ird_handler(void);

uint8_t ec11_test(uint32_t times);



#ifdef __cplusplus
}
#endif

#endif