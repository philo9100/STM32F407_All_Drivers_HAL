#ifndef __DRIVER_DRV8833_H__
#define __DRIVER_DRV8833_H__

#include "main.h"
#include "tim.h"

#ifdef __cplusplus
extern "C" {
#endif

uint8_t drv8833_init(TIM_HandleTypeDef *tim_handle);

uint8_t drv8833_rotation_clockwise(uint8_t speed);
uint8_t drv8833_rotation_counterclockwise(uint8_t speed);
uint8_t drv8833_rotation_inertial(void);
uint8_t drv8833_rotation_break(void);


#ifdef __cplusplus
}
#endif

#endif


