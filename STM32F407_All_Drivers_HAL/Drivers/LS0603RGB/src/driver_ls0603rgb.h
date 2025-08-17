#ifndef __DRIVER_LS0603RGB_H__
#define __DRIVER_LS0603RGB_H__

#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif


extern TIM_HandleTypeDef htim2;

#define LS0603RGB_R TIM_CHANNEL_3
#define LS0603RGB_G TIM_CHANNEL_1
#define LS0603RGB_B TIM_CHANNEL_2

#define LS0603RGB_R_GPIO_Port GPIOA
#define LS0603RGB_G_GPIO_Port GPIOA
#define LS0603RGB_B_GPIO_Port GPIOB

#define LS0603RGB_R_Pin GPIO_PIN_2
#define LS0603RGB_G_Pin GPIO_PIN_15
#define LS0603RGB_B_Pin GPIO_PIN_3


// 颜色结构体表示RGB值
typedef struct {
    uint8_t R;  // 红色通道
    uint8_t G;  // 绿色通道
    uint8_t B;  // 蓝色通道
} RGB_Color;

typedef enum breathing_mode_s{
    BREATHING_SYNC  = 0x01,
    BREATHING_ASYNC = 0x02,
} breathing_mode_t;




void LS0603RGB_Init(uint32_t TIM_CHANNEL_x);

void LS0603RGB_ON(uint32_t TIM_CHANNEL_x);

void LS0603RGB_OFF(uint32_t TIM_CHANNEL_x);

void LS0603RGB_SetColor(RGB_Color color);

void LS0603RGB_Breathing_Sin(uint32_t TIM_CHANNEL_x, uint32_t breathing_period, uint8_t scale);

void LS0603RGB_Breathing_Exp(uint32_t* TIM_CHANNEL_x, uint8_t TIM_CHANNEL_Len, uint32_t breathing_period);

void LS0603RGB_blinking(uint32_t *TIM_CHANNEL_x, uint8_t TIM_CHANNEL_Len, uint32_t on_time, uint32_t off_time);

void LS0603RGB_Fading_transition(RGB_Color color1, RGB_Color color2, uint32_t transition_time_ms, uint8_t mode);

void LS0603RGB_Breathing_liner(RGB_Color base_color, breathing_mode_t mode, uint32_t delay);

// void LS0603RGB_Breathing_Sine(RGB_Color base_color, float_t frequency, uint32_t delay);

void LS0603RGB_Increase(RGB_Color color, int8_t step);

void LS0603RGB_Decrease(RGB_Color color, int8_t step);

void LS0603RGB_Breathing_Gradual_Sine(RGB_Color base_color, uint32_t breathing_period, uint8_t outer_scale, uint8_t inner_scale,uint32_t delay);

void LS0603RGB_Blinking(RGB_Color color, uint32_t on_time, uint32_t off_time);

float_t exp_interpolation(float_t t);
float_t linear_interpolation(float_t t);

void LS0603RGB_Fading_Transition(RGB_Color color1, RGB_Color color2, 
                                  float_t (*func_interpolation)(float_t t), 
                                  uint32_t transition_time, float_t scale, uint8_t delay, uint8_t mode);

#ifdef __cplusplus
}
#endif

#endif
