#ifndef __DRIVER_IR_REMOTE_SEND_H__
#define __DRIVER_IR_REMOTE_SEND_H__

#include "main.h"
#include "driver_ir_remote.h"

#ifdef __cplusplus
extern "C" {
#endif


uint8_t ir_remote_send_init(TIM_HandleTypeDef *ir_remote_send_tim, uint32_t tim_pwm_channel);

uint8_t ir_remote_send_deinit(TIM_HandleTypeDef *ir_remote_send_tim);

uint8_t ir_remote_send_frame_data(ir_remote_t *data);

uint8_t ir_remote_send_frame_repeat(void);

#ifdef __cplusplus
}
#endif

#endif

