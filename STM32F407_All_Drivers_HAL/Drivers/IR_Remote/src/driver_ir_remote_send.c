#include "driver_ir_remote_send.h"
#include "driver_ir_remote.h"
#include "delay.h"

#define NEC_START_HIGH_US       9000    // 起始位高频脉冲持续时间 (9ms)
#define NEC_START_LOW_US        4500    // 起始位低电平持续时间 (4.5ms)
#define NEC_DATA_HIGH_US        562     // 数据位高频脉冲持续时间 (560µs)
#define NEC_DATA_LOW_0_US       562     // 数据位低电平持续时间 (逻辑0: 560µs)
#define NEC_DATA_LOW_1_US       1687    // 数据位低电平持续时间 (逻辑1: 1690µs)
#define NEC_STOP_HIGH_US        562     // 停止位高频脉冲持续时间 (560µs)
#define NEC_REPEAT_LOW_US       2250    // 重复位低电平持续时间 (2.25ms)
#define NEC_END_HIGH_US         562     // 停止位高频脉冲持续时间 (9ms)
#define NEC_REPEAT_GAP_US       40000   

/**
 * @brief
 */
static TIM_HandleTypeDef ir_remote_send_tim_handle;

static uint32_t ir_remote_send_tim_pwm_channel; 


uint8_t ir_remote_send_init(TIM_HandleTypeDef *ir_remote_send_tim, uint32_t tim_pwm_channel)
{
    if (ir_remote_send_tim == NULL)
    {
        return 2;
    }
    if (HAL_TIM_Base_DeInit(&ir_remote_send_tim_handle) != HAL_OK)
    {
        return 3;
    }

    TIM_OC_InitTypeDef sConfigOC;

    ir_remote_send_tim_handle.Instance = ir_remote_send_tim->Instance;
    ir_remote_send_tim_handle.Init.Prescaler = SystemCoreClock / 1000000 - 1;
    ir_remote_send_tim_handle.Init.CounterMode = TIM_COUNTERMODE_UP;
    ir_remote_send_tim_handle.Init.Period = 26 - 1;
    ir_remote_send_tim_handle.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    ir_remote_send_tim_handle.Init.RepetitionCounter = 0;
    ir_remote_send_tim_handle.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;

    if (HAL_TIM_PWM_Init(&ir_remote_send_tim_handle) != HAL_OK)
    {
        return 1;
    }

    // 配置 PWM 输出通道
    ir_remote_send_tim_pwm_channel = tim_pwm_channel;

    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = 13;                     // 占空比：50%（26 / 2） 占空比：25%（13 / 2）
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_ENABLE;
    HAL_TIM_PWM_ConfigChannel(&ir_remote_send_tim_handle, &sConfigOC, TIM_CHANNEL_2);

    // 启动 PWM 输出
    // HAL_TIM_PWM_Start(&ir_remote_send_tim_handle, TIM_CHANNEL_2);

    return 0;
}

uint8_t ir_remote_send_deinit(TIM_HandleTypeDef *ir_remote_send_tim)
{
    if (ir_remote_send_tim == NULL)
    {
        return 2;
    }
    if (HAL_TIM_Base_DeInit(ir_remote_send_tim) != HAL_OK)
    {
        return 3;
    }

    return 0;
}

static void ir_remote_send_bit(uint8_t bit)
{
    if (bit) // 发送逻辑 1
    {
        /* 为了方便移植，这里可以改为调用自己定义的接口 */
        HAL_TIM_PWM_Start(&ir_remote_send_tim_handle, ir_remote_send_tim_pwm_channel); // 开启 38kHz
        delay_us(NEC_DATA_HIGH_US);
        HAL_TIM_PWM_Stop(&ir_remote_send_tim_handle, ir_remote_send_tim_pwm_channel);  // 关闭 38kHz
        delay_us(NEC_DATA_LOW_1_US);
    }
    else // 发送逻辑 0
    {
        HAL_TIM_PWM_Start(&ir_remote_send_tim_handle, ir_remote_send_tim_pwm_channel); // 开启 38kHz
        delay_us(NEC_DATA_HIGH_US);                             // 高频脉冲持续 562.5μs
        HAL_TIM_PWM_Stop(&ir_remote_send_tim_handle, ir_remote_send_tim_pwm_channel);  // 关闭 38kHz
        delay_us(NEC_DATA_LOW_0_US);                             // 低电平持续 562.5μs
    }
}

uint8_t ir_remote_send_frame_data(ir_remote_t *data)
{
    uint8_t i;
    uint32_t frame;

    frame |= (data->address & 0xFF);             // 地址
    frame |= ((~(data->address) & 0xFF) << 8);   // 地址反码
    frame |= (data->command & 0xFF) << 16;       // 命令
    frame |= ((~(data->command) & 0xFF) << 24);  // 命令反码

    // 发送起始信号
    HAL_TIM_PWM_Start(&ir_remote_send_tim_handle, ir_remote_send_tim_pwm_channel); // 开启 38kHz
    delay_us(NEC_START_HIGH_US);                             // 起始高频脉冲持续 9ms
    HAL_TIM_PWM_Stop(&ir_remote_send_tim_handle, ir_remote_send_tim_pwm_channel);  // 关闭 38kHz
    delay_us(NEC_START_LOW_US);                             // 起始低电平持续 4.5ms

    // 发送 32 位数据（LSB）
    for (i = 0; i < 32; i++)
    {
        ir_remote_send_bit((frame >> i) & 0x01); // 按位发送
    }

    // 发送停止信号
    HAL_TIM_PWM_Start(&ir_remote_send_tim_handle, ir_remote_send_tim_pwm_channel); // 开启 38kHz
    delay_us(NEC_END_HIGH_US);                             // 停止位高频脉冲持续 562.5μs
    HAL_TIM_PWM_Stop(&ir_remote_send_tim_handle, ir_remote_send_tim_pwm_channel);  // 关闭 38kHz

    return 0;
}

uint8_t ir_remote_send_frame_repeat(void)
{
    // 发送起始位
    HAL_TIM_PWM_Start(&ir_remote_send_tim_handle, ir_remote_send_tim_pwm_channel); // 开启 38kHz
    delay_us(NEC_START_HIGH_US);
    HAL_TIM_PWM_Stop(&ir_remote_send_tim_handle, ir_remote_send_tim_pwm_channel);  // 关闭 38kHz
    
    delay_us(NEC_REPEAT_LOW_US);

    // 发送停止位
    HAL_TIM_PWM_Start(&ir_remote_send_tim_handle, ir_remote_send_tim_pwm_channel); // 开启 38kHz
    delay_us(NEC_END_HIGH_US);                             // 停止位高频脉冲持续 562.5μs
    HAL_TIM_PWM_Stop(&ir_remote_send_tim_handle, ir_remote_send_tim_pwm_channel);  // 关闭 38kHz

    delay_us(NEC_REPEAT_GAP_US);

    return 0;
}
