#ifndef __DRIVER_SG90_H__
#define __DRIVER_SG90_H__

#include "main.h"
#include "tim.h"

#ifdef __cplusplus
extern "C" {
#endif


uint8_t sg90_init(TIM_HandleTypeDef *tim_handle);

uint8_t sg90_set_angle(uint8_t angle);

uint8_t testwidth(void);

#ifdef __cplusplus
}
#endif


#endif

