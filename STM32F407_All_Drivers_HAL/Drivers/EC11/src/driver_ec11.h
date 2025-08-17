#ifndef __DRIVER_EC11_H__
#define __DRIVER_EC11_H__

#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif


typedef struct ec11_time_s
{
    uint32_t ms;
    uint32_t us;
} ec11_time_t;


typedef enum ec11_rotary_state_s
{
    EC11_ROTARY_STATE_FORWARD   =   0x01,
    EC11_ROTARY_STATE_BACKWARD  =   0x00,
} ec11_rotary_state_t;


typedef struct ec11_handle_s
{
    uint8_t (*key_init)(void);
    uint8_t (*key_deinit)(void);
    uint8_t (*s1_init)(void);
    uint8_t (*s1_deinit)(void);
    uint8_t (*s2_init)(void);
    uint8_t (*s2_deinit)(void);
    uint8_t (*timestamp_read)(ec11_time_t *t);
    uint8_t (*key_read)(uint8_t *value);
    uint8_t (*s2_read)(uint8_t *value);
    void (*delay_ms)(uint32_t ms);
    void (*delay_us)(uint32_t us);
    void (*debug_print)(const char *const fmt, ...);

    uint8_t inited;

    uint8_t ec11_key_cnt;
    uint8_t ec11_rotary_cnt_forward;
    uint8_t ec11_rotary_circle_cnt_forward;
    uint8_t ec11_rotary_cnt_backward;
    uint8_t ec11_rotary_circle_cnt_backward;
    // uint8_t ec11_key_last_state;
    uint8_t ec11_rotary_last_state;
    float ec11_rotary_speed;
    ec11_time_t last_time_key;
    ec11_time_t last_time_rotary;

} ec11_handle_t;


#define DRIVER_EC11_LINK_INIT(HANDLE, STRUCTURE)        memset(HANDLE, 0, sizeof(STRUCTURE))


#define DRIVER_EC11_LINK_TIMESTAMP_READ(HANDLE, FUC)    (HANDLE)->timestamp_read = FUC

#define DRIVER_EC11_LINK_KEY_READ(HANDLE, FUC)          (HANDLE)->key_read = FUC

#define DRIVER_EC11_LINK_S2_READ(HANDLE, FUC)           (HANDLE)->s2_read = FUC

#define DRIVER_EC11_LINK_DELAY_MS(HANDLE, FUC)          (HANDLE)->delay_ms = FUC
#define DRIVER_EC11_LINK_DELAY_US(HANDLE, FUC)          (HANDLE)->delay_us = FUC
#define DRIVER_EC11_LINK_DEBUG_PRINT(HANDLE, FUC)       (HANDLE)->debug_print = FUC




uint8_t ec11_init(ec11_handle_t *handle);

uint8_t ec11_key_irq_handler(ec11_handle_t *handle);

uint8_t ec11_s1_irq_handler(ec11_handle_t *handle);


#ifdef __cplusplus
}
#endif

#endif
