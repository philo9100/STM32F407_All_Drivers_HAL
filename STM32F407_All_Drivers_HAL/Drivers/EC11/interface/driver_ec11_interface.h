#ifndef __DRIVER_EC11_INTERFACE_H__
#define __DRIVER_EC11_INTERFACE_H__


#include "driver_ec11.h"

#ifdef __cplusplus
extern "C" {
#endif


uint8_t ec11_interface_timestamp_read(ec11_time_t *t);

uint8_t ec11_interface_key_read(uint8_t *value);

uint8_t ec11_interface_s2_read(uint8_t *value);

void ec11_interface_delay_us(uint32_t us);

void ec11_interface_delay_ms(uint32_t ms);

void ec11_interface_debug_print(const char *const fmt, ...);



#ifdef __cplusplus
}
#endif

#endif