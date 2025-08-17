#ifndef __DRIVER_28BYJ_48_H__
#define __DRIVER_28BYJ_48_H__

#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    STEP_MODE_HALF = 0x00,
    STEP_MODE_FULL = 0x01  
} motor_step_mode_t;

uint8_t a_28byj_48_init(TIM_HandleTypeDef *tim_handle);
uint8_t a_28byj_48_rotate(motor_step_mode_t step_mode, uint16_t time_delay_us, uint8_t direction);
uint8_t a_28byj_48_rotation_clockwise(motor_step_mode_t step_mode, uint16_t speed);
uint8_t a_28byj_48_rotation_counterclockwise(motor_step_mode_t step_mode, uint16_t time_delay_us);
void a_28byj_48_continuous_rotation(motor_step_mode_t step_mode, float speed_rpm, uint8_t direction);
uint8_t a_28byj_48_stop(void);
void a_28byj_48_toggle_direction(uint8_t *current_direction);
uint8_t a_28byj_48_position_control(motor_step_mode_t step_mode, int32_t target_position, int32_t *current_position, uint16_t time_delay_us);
void a_28byj_48_lock_position(void);
uint16_t a_28byj_48_set_speed(motor_step_mode_t step_mode, float speed_rpm);
uint8_t a_28byj_48_step_angle(motor_step_mode_t step_mode, float angle, uint8_t direction);
uint8_t a_28byj_48_microstep_drive(motor_step_mode_t step_mode, uint16_t microstep_count, uint16_t time_delay_us, uint8_t direction);
uint8_t a_28byj_48_accel_decel_drive(motor_step_mode_t step_mode, uint16_t total_steps, float max_speed_rpm, uint16_t acceleration, uint16_t deceleration, uint8_t direction);

#ifdef __cplusplus
}
#endif

#endif
