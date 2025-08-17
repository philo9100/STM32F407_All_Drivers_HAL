// #include "driver_ls0603rgb_test.h"

// void LS0603RGB_Test(void)
// {
//     LS0603RGB_Init(LS0603RGB_R);
//     LS0603RGB_Init(LS0603RGB_G);
//     LS0603RGB_Init(LS0603RGB_B);

//     // HAL_Delay(500);

//     // LS0603RGB_ON(LS0603RGB_G);
//     // HAL_Delay(500);

//     // LS0603RGB_OFF(LS0603RGB_G);
//     // HAL_Delay(500);

//     // LS0603RGB_ON(LS0603RGB_B);
//     // HAL_Delay(500);

//     // LS0603RGB_OFF(LS0603RGB_B);
//     // HAL_Delay(500);

//     // LS0603RGB_Breathing_Sin(LS0603RGB_R, 888, 6);

//     // LS0603RGB_Breathing_Sin(LS0603RGB_G, 888, 9);
//     // LS0603RGB_Breathing_Sin(LS0603RGB_B, 60000, 20);

//     // uint32_t TIM_CHANNEL[3] = {
//     //     LS0603RGB_R,
//     //     LS0603RGB_G,
//     //     LS0603RGB_B
//     // };

//     // LS0603RGB_Breathing_Exp(TIM_CHANNEL, 3, 4);

//     // LS0603RGB_Blinking(TIM_CHANNEL, 3, 100, 100);

//     // HAL_Delay(HAL_MAX_DELAY);

//     RGB_Color color1 = {255, 0, 0};

//     RGB_Color color2 = {0, 0, 243};

//     // RGB_Color color2 = {0, 0, 255};

//     // LS0603RGB_SetColor(color1);
//     // HAL_Delay(1000);
//     // LS0603RGB_SetColor(color2);

//     // LS0603RGB_Breathing_liner(color1, BREATHING_SYNC, 40);

//     // LS0603RGB_Blinking(color1, 200, 200);

//     LS0603RGB_Fading_Transition(color1, color2, linear_interpolation, 100, 0.02, 20, 2);

//     // LS0603RGB_Breathing_Sine(color1, 0.7, 100);

//     // for (uint8_t i = 0; i < 10; i++)
//     // {
//     //     // LS0603RGB_Decrease(color1, 10 * i);
//     //     LS0603RGB_Increase(color1, 10 * i);
//     //     HAL_Delay(2000);
//     // }
//     // for (uint8_t i = 0; i < 10; i++)
//     // {
//     //     LS0603RGB_Decrease(color1, i * 10);
//     //     HAL_Delay(2000);
//     // }
    

//     // LS0603RGB_Fading_Transition(color1, color2, 5000, 1);
// }
