// #include "driver_ls0603rgb.h"

// /**************************************基础功能********************************************* */
// /**
//  * @brief 设置PWM占空比 可以调节亮度
//  * @param TIM_CHANNEL_x
//  * @param
//  */
// static void set_pwm_duty_cycle(uint32_t TIM_CHANNEL_x, uint32_t duty_cycle)
// {
//     __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_x, duty_cycle);
// }

// /**
//  * @brief 开始输出PWM信号
//  * @param
//  */
// void LS0603RGB_Init(uint32_t TIM_CHANNEL_x)
// {
//     // static uint8_t flag = 0;
//     // if (flag)
//     //     return;
//     // flag++;

//     // MX_TIM2_Init();
//     HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_x);
// }

// /**
//  * @brief 常亮
//  * @param TIM_CHANNEL_x
//  */
// void LS0603RGB_ON(uint32_t TIM_CHANNEL_x)
// {
//     uint32_t max_duty_cycle = __HAL_TIM_GET_AUTORELOAD(&htim2);
//     set_pwm_duty_cycle(TIM_CHANNEL_x, max_duty_cycle);
// }

// /**
//  * @brief 常暗
//  * @param TIM_CHANNEL_x
//  */
// void LS0603RGB_OFF(uint32_t TIM_CHANNEL_x)
// {
//     set_pwm_duty_cycle(TIM_CHANNEL_x, 0);
// }

// /***************************************************************
//  *
//  * ARR值过大会导致 PWM周期太长，会看到灯在闪烁，呼吸效果不明显
//  * 通过减小ARR的值减小PWM的周期，增大PWM的频率，实现LED灯肉眼不可见的闪烁频率
//  * 通过在快速的PWM周期里逐步增加减小占空比实现呼吸效果
//  *
//  * 本人的计数器分频为 720 - 1， ARR值为 66 - 1
//  *
//  *
//  * Sin 函数和Exp 函数实现的呼吸灯 breathing_period 决定了呼吸周期
//  *
//  * 如果呼吸周期太短，会导致呼吸不到最大幅度，也就是无法达到最亮或者最暗
//  * 呼吸周期太长，会导致呼吸时间变长，达到最大呼吸幅度后，无法快速幅度变化
//  *
//  * 建议通过从长的呼吸周期开始逐步递减直到可以达到最大呼吸幅度即可
//  *
//  * 再调节scale，或者指数系数 k，增加呼吸速度
//  *
//  * 以Exp 函数为例，本人在调参时，先将k值固定在 0.90 以便快速达到呼吸最值
//  * breathing_period 在 3 - 7 之间皆可达到肉眼不卡见的延时效果
//  * 以4为例，再调节 k值即可
//  *
//  * step 与 k 与 breathing_period 是相对关系，固定两个不动，先调谁都可
//  *
//  **************************************************************/

// #define M_PI 3.14159265358979323846

// /**
//  * @brief 正弦曲线 呼吸/心跳灯
//  * @param TIM_CHANNEL_x
//  * @param step 增加或减少占空比步幅
//  */
// void LS0603RGB_Breathing_Sin(uint32_t TIM_CHANNEL_x, uint32_t breathing_period, uint8_t scale)
// {
//     uint32_t duty_cycle = 0;
//     uint32_t max_duty_cycle = __HAL_TIM_GET_AUTORELOAD(&htim2); /* 获取ARR的值，得到最大可调节占空比 */
//     float angle = 0.0f;
//     float step = (2 * M_PI) / (breathing_period / ((float_t)scale)); /* step 步幅  控制间隔粒度 scale，scale越小，步幅变化越小，曲线数值变化越贴近正弦取线 */

//     // printf("max_duty_cycle = %d\r\n", max_duty_cycle);

//     while (1)
//     {
//         /* 使用正弦波生成平滑的占空比 */
//         duty_cycle = (uint32_t)(max_duty_cycle * (0.5f * (1 + sinf(angle + 0.5 * M_PI)))); /* 归一化的同时，将最大占空比映射到正弦函数的阈值 */

//         /* 调节占空比实现呼吸灯的效果 */
//         // set_pwm_duty_cycle(TIM_CHANNEL_x, duty_cycle);
//         __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_x, duty_cycle);

//         /* 增加角度，模拟时间变化 */
//         angle += step;

//         /* 角度超过2π时归零 */
//         if (angle >= 2 * M_PI)
//         {
//             angle = 0.0f;
//         }

//         /* 延时控制变化速率 */
//         HAL_Delay(100); /* 调整延时以优化流畅度，延时越小步长粒度越小，变化曲线越平滑 */
//     }
// }

// /**
//  * @brief
//  * @param TIM_CHANNEL_x
//  * @param breathing_period
//  */
// void LS0603RGB_Breathing_Exp(uint32_t *TIM_CHANNEL_x, uint8_t TIM_CHANNEL_Len, uint32_t breathing_period)
// {
//     uint32_t duty_cycle = 0;
//     uint32_t max_duty_cycle = __HAL_TIM_GET_AUTORELOAD(&htim2); // 最大占空比

//     float k = 0.985f;      // 调整呼吸速度，值越大变化越快
//     float step = 0.00211f; // 时间步进量，控制平滑度
//     float t = 0.0f;        // 时间变量
//     int direction = 1;     // 呼吸方向：1 表示上升，-1 表示下降

//     while (1)
//     {
//         /* 根据公式计算亮度 */
//         float brightness = max_duty_cycle * (1 - expf(-k * t));
//         duty_cycle = (uint32_t)brightness;

//         /* 调节PWM占空比 */
//         if (1 == TIM_CHANNEL_Len)
//         {
//             __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_x[0], duty_cycle);
//         }
//         else if (2 == TIM_CHANNEL_Len)
//         {
//             __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_x[0], duty_cycle);
//             __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_x[1], duty_cycle);
//         }
//         else if (3 == TIM_CHANNEL_Len)
//         {
//             __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_x[0], duty_cycle);
//             __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_x[1], duty_cycle);
//             __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_x[2], duty_cycle);
//         }

//         /* 时间步进 */
//         t += step * direction;

//         /* 判断亮度方向 */
//         if (t >= breathing_period || t <= 0.0f)
//         {
//             direction = -direction;                    // 反转方向
//             t = (t <= 0.0f) ? 0.0f : breathing_period; // 限制范围
//         }

//         /* 延时控制呼吸周期 */
//         HAL_Delay(5); // 可根据需要调整延时
//     }
// }

// // /**
// //  * 一次线性，非曲线呼吸灯
// //  */
// // void breathing_led_effect(void)
// // {
// //     uint32_t duty_cycle = 0;
// //     uint32_t max_duty_cycle = __HAL_TIM_GET_AUTORELOAD(&htim2); // 获取ARR值
// //     int32_t step = 1;

// //     while (1) {
// //         // 调整占空比实现呼吸灯效果
// //         set_pwm_duty_cycle(TIM_CHANNEL_1, duty_cycle); // 绿色
// //         set_pwm_duty_cycle(TIM_CHANNEL_2, duty_cycle); // 蓝色
// //         set_pwm_duty_cycle(TIM_CHANNEL_3, duty_cycle); // 红色

// //         duty_cycle += step; // 增加或减少占空比

// //         // 达到最大或最小占空比时反转增量
// //         if (duty_cycle == max_duty_cycle) {
// //             step = -1; // 降低亮度
// //         } else if (duty_cycle == 0) {
// //             step = 1; // 提高亮度
// //         }

// //         // 延时控制呼吸的速度
// //         HAL_Delay(20);
// //     }
// // }

// /**
//  * @brief 闪烁
//  * @param TIM_CHANNEL_x
//  * @param on_time
//  * @param off_time
//  */
// void LS0603RGB_blinking(uint32_t *TIM_CHANNEL_x, uint8_t TIM_CHANNEL_Len, uint32_t on_time, uint32_t off_time)
// {
//     if (1 == TIM_CHANNEL_Len)
//     {
//         while (1)
//         {
//             LS0603RGB_ON(TIM_CHANNEL_x[0]);
//             HAL_Delay(on_time);
//             LS0603RGB_OFF(TIM_CHANNEL_x[0]);
//             HAL_Delay(off_time);
//         }
//     }
//     else if (2 == TIM_CHANNEL_Len)
//     {
//         while (1)
//         {
//             LS0603RGB_ON(TIM_CHANNEL_x[0]);
//             LS0603RGB_ON(TIM_CHANNEL_x[1]);
//             HAL_Delay(on_time);
//             LS0603RGB_OFF(TIM_CHANNEL_x[0]);
//             LS0603RGB_OFF(TIM_CHANNEL_x[1]);
//             HAL_Delay(off_time);
//         }
//     }
//     else if (3 == TIM_CHANNEL_Len)
//     {
//         while (1)
//         {
//             LS0603RGB_ON(TIM_CHANNEL_x[0]);
//             LS0603RGB_ON(TIM_CHANNEL_x[1]);
//             LS0603RGB_ON(TIM_CHANNEL_x[2]);
//             HAL_Delay(on_time);
//             LS0603RGB_OFF(TIM_CHANNEL_x[0]);
//             LS0603RGB_OFF(TIM_CHANNEL_x[1]);
//             LS0603RGB_OFF(TIM_CHANNEL_x[2]);
//             HAL_Delay(off_time);
//         }
//     }
// }

// /************************************** 优化算法 **************************************** */

// /**
//  * @brief 通过RGB_Color结构体设置任意颜色
//  * @param color
//  */
// void LS0603RGB_SetColor(RGB_Color color)
// {
//     TIM_OC_InitTypeDef sConfigOC = {0};
//     uint32_t ARR = __HAL_TIM_GET_AUTORELOAD(&htim2); /* 最大占空比 */

//     /* 将占空比范围(0,max-duty-cycle) 映射到 RGB 的数值范围(0,255) */
//     uint32_t R_CCR = (uint32_t)((float_t)color.R / 255.0 * ARR);
//     uint32_t G_CCR = (uint32_t)((float_t)color.G / 255.0 * ARR);
//     uint32_t B_CCR = (uint32_t)((float_t)color.B / 255.0 * ARR);

//     sConfigOC.OCMode = TIM_OCMODE_PWM1;        /* 高电平为有效电平，当 0 < CNT <= CCR 时输出高电平，CCR < CNT <= ARR 时输出低电平 */
//     sConfigOC.OCPolarity = TIM_OCPOLARITY_LOW; /* 改变 PWM 模式的极性，用来反转电平输出 HIGH+/LOW- */
//     sConfigOC.OCFastMode = TIM_OCFAST_ENABLE;  /* 使能快速输出比较模式，快速更新CRR的值 */

//     sConfigOC.Pulse = R_CCR; /* 控制CCR的值 */
//     if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, LS0603RGB_R) != HAL_OK)
//     {
//         Error_Handler();
//     }
//     HAL_TIM_PWM_Start(&htim2, LS0603RGB_R);

//     sConfigOC.Pulse = G_CCR;
//     if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, LS0603RGB_G) != HAL_OK)
//     {
//         Error_Handler();
//     }
//     HAL_TIM_PWM_Start(&htim2, LS0603RGB_G);

//     sConfigOC.Pulse = B_CCR;
//     if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, LS0603RGB_B) != HAL_OK)
//     {
//         Error_Handler();
//     }
//     HAL_TIM_PWM_Start(&htim2, LS0603RGB_B);
// }

// void LS0603RGB_Increase(RGB_Color color, int8_t step)
// {
//     uint32_t ARR = __HAL_TIM_GET_AUTORELOAD(&htim2);

//     uint32_t R_BASE_CCR = (uint32_t)((float_t)color.R / 255.0 * ARR);
//     uint32_t G_BASE_CCR = (uint32_t)((float_t)color.G / 255.0 * ARR);
//     uint32_t B_BASE_CCR = (uint32_t)((float_t)color.B / 255.0 * ARR);

//     int32_t R_CCR = R_BASE_CCR;
//     int32_t G_CCR = G_BASE_CCR;
//     int32_t B_CCR = B_BASE_CCR;

//     if (R_CCR >= ARR)
//     {
//         R_CCR = ARR - 10;
//         return;
//     }
//     if (G_CCR >= ARR)
//     {
//         G_CCR = ARR - 10;
//         return;
//     }
//     if (B_CCR >= ARR)
//     {
//         B_CCR = ARR - 10;
//         return;
//     }

//     R_CCR += step;
//     G_CCR += step;
//     B_CCR += step;

//     printf("max_duty = %d R_d_c = %d\r\n", ARR, R_CCR);

//     __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_R, R_CCR);
//     __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_G, G_CCR);
//     __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_B, B_CCR);
// }

// void LS0603RGB_Decrease(RGB_Color color, int8_t step)
// {
//     uint32_t ARR = __HAL_TIM_GET_AUTORELOAD(&htim2);

//     uint32_t R_BASE_CCR = (uint32_t)((float_t)color.R / 255.0 * ARR);
//     uint32_t G_BASE_CCR = (uint32_t)((float_t)color.G / 255.0 * ARR);
//     uint32_t B_BASE_CCR = (uint32_t)((float_t)color.B / 255.0 * ARR);

//     int32_t R_CCR = R_BASE_CCR;
//     int32_t G_CCR = G_BASE_CCR;
//     int32_t B_CCR = B_BASE_CCR;

//     if (R_CCR <= 10)
//     {
//         R_CCR = 10;
//         return;
//     }
//     if (G_CCR <= 10)
//     {
//         G_CCR = 10;
//         return;
//     }
//     if (B_CCR <= 10)
//     {
//         B_CCR = 10;
//         return;
//     }

//     R_CCR -= step;
//     G_CCR -= step;
//     B_CCR -= step;

//     printf("ARR = %d R_CCR = %d\r\n", ARR, R_CCR);

//     __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_R, R_CCR);
//     __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_G, G_CCR);
//     __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_B, B_CCR);
// }

// /******************************* 呼吸灯灯优化算法 ********************************* */

// /**
//  * @brief 线性呼吸灯
//  * @param base_color
//  * @param mode  1 异步 2 同步
//  * @param delay
//  */
// void LS0603RGB_Breathing_liner(RGB_Color base_color, breathing_mode_t mode, uint32_t delay)
// {
//     uint32_t ARR = __HAL_TIM_GET_AUTORELOAD(&htim2);

//     uint32_t R_BASE_CCR = (uint32_t)((float_t)base_color.R / 255.0 * ARR);
//     uint32_t G_BASE_CCR = (uint32_t)((float_t)base_color.G / 255.0 * ARR);
//     uint32_t B_BASE_CCR = (uint32_t)((float_t)base_color.B / 255.0 * ARR);

//     int32_t R_CCR = R_BASE_CCR;
//     int32_t G_CCR = G_BASE_CCR;
//     int32_t B_CCR = B_BASE_CCR;

//     if (BREATHING_ASYNC == mode)
//     {
//         int8_t R_step = 1;
//         int8_t G_step = 1;
//         int8_t B_step = 1;

//         while (1)
//         {
//             if (R_CCR >= ARR)
//             {
//                 R_step = -1; /* 降低亮度 */
//             }
//             else if (R_CCR <= 0)
//             {
//                 R_step = 1; /* 提高亮度*/
//             }
//             if (G_CCR >= ARR)
//             {
//                 G_step = -1; /* 降低亮度 */
//             }
//             else if (G_CCR <= 0)
//             {
//                 G_step = 1; /* 提高亮度*/
//             }
//             if (B_CCR >= ARR)
//             {
//                 B_step = -1; /* 降低亮度 */
//             }
//             else if (B_CCR <= 0)
//             {
//                 B_step = 1; /* 提高亮度*/
//             }

//             R_CCR += R_step;
//             G_CCR += G_step;
//             B_CCR += B_step;

//             __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_R, R_CCR);
//             __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_G, G_CCR);
//             __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_B, B_CCR);

//             HAL_Delay(delay); /* 延时，控制呼吸效果的平滑度 */
//         }
//     }

//     if (BREATHING_SYNC == mode)
//     {
//         uint32_t MIN_BASE_CCR =
//             (R_BASE_CCR >= G_BASE_CCR ? G_BASE_CCR : R_BASE_CCR) >=
//                     B_BASE_CCR
//                 ? B_BASE_CCR
//                 : (R_BASE_CCR >= G_BASE_CCR ? G_BASE_CCR : R_BASE_CCR);

//         uint32_t MAX_BASE_CCR =
//             (R_BASE_CCR >= G_BASE_CCR ? R_BASE_CCR : G_BASE_CCR) >=
//                     B_BASE_CCR
//                 ? (R_BASE_CCR >= G_BASE_CCR ? G_BASE_CCR : R_BASE_CCR)
//                 : B_BASE_CCR;

//         int32_t MIN_CCR = MIN_BASE_CCR;
//         int32_t MAX_CCR = MAX_BASE_CCR;

//         int8_t All_step = 1;

//         while (1)
//         {
//             if (MAX_CCR >= ARR - 3)
//             {
//                 All_step = -1;
//             }
//             else if (MIN_CCR <= 3)
//             {
//                 All_step = 1;
//             }

//             R_CCR += All_step;
//             G_CCR += All_step;
//             B_CCR += All_step;
//             MIN_CCR += All_step;
//             MAX_CCR += All_step;

//             __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_R, R_CCR);
//             __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_G, G_CCR);
//             __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_B, B_CCR);

//             HAL_Delay(delay); /* 延时，控制呼吸效果的平滑度 */
//         }
//     }
// }

// /**
//  * @brief 渐进呼吸灯
//  * @param base_color
//  * @param breathing_period
//  * @param outer_scale
//  * @param inner_scale
//  * @param delay
//  *
//  * LS0603RGB_Breathing_Gradual_Sine(color1, 500, 1, 100, 70);
//  */
// void LS0603RGB_Breathing_Gradual_Sine(RGB_Color base_color, uint32_t breathing_period, uint8_t outer_scale, uint8_t inner_scale, uint32_t delay)
// {
//     uint32_t ARR = __HAL_TIM_GET_AUTORELOAD(&htim2);
//     float_t outer_angle = 0.00f;
//     float_t inner_angle = 0.00f;
//     float_t outer_scale_angle = (2 * M_PI) / (breathing_period / ((float_t)outer_scale)); /* step 步幅  控制间隔粒度 scale，scale越小，步幅变化越小，曲线数值变化越贴近正弦取线 */
//     float_t inner_scale_angle = (2 * M_PI) / (breathing_period / ((float_t)inner_scale)); /* step 步幅  控制间隔粒度 scale，scale越小，步幅变化越小，曲线数值变化越贴近正弦取线 */

//     /* 基础占空比计算（根据颜色分量比例） */
//     uint32_t R_BASE_CCR = (uint32_t)((float_t)base_color.R / 255.0 * ARR);
//     uint32_t G_BASE_CCR = (uint32_t)((float_t)base_color.G / 255.0 * ARR);
//     uint32_t B_BASE_CCR = (uint32_t)((float_t)base_color.B / 255.0 * ARR);

//     int32_t R_CCR = R_BASE_CCR;
//     int32_t G_CCR = G_BASE_CCR;
//     int32_t B_CCR = B_BASE_CCR;

//     while (1)
//     {
//         /* 使用正弦波生成平滑的占空比 */
//         if (outer_angle >= 2 * M_PI)
//         {
//             outer_angle = 0.00f;
//         }
//         if (inner_angle >= 2 * M_PI)
//         {
//             inner_angle = 0.00f;
//         }

//         outer_angle += outer_scale_angle;
//         inner_angle += inner_scale_angle;

//         /* 归一化的同时，将最大占空比映射到正弦函数的阈值 */
//         R_CCR = (uint32_t)(R_BASE_CCR * (0.5f * (1 + sinf(inner_angle + 0.5 * M_PI))));
//         R_BASE_CCR = (uint32_t)(ARR * (0.5f * (1 + sinf(outer_angle + 0.5 * M_PI))));
//         G_CCR = (uint32_t)(G_BASE_CCR * (0.5f * (1 + sinf(inner_angle + 0.5 * M_PI))));
//         G_BASE_CCR = (uint32_t)(ARR * (0.5f * (1 + sinf(outer_angle + 0.5 * M_PI))));
//         B_CCR = (uint32_t)(B_BASE_CCR * (0.5f * (1 + sinf(inner_angle + 0.5 * M_PI))));
//         B_BASE_CCR = (uint32_t)(ARR * (0.5f * (1 + sinf(outer_angle + 0.5 * M_PI))));

//         // 设置 PWM 占空比
//         __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_R, R_CCR);
//         __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_G, G_CCR);
//         __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_B, B_CCR);

//         // 延时控制平滑度
//         HAL_Delay(delay);
//     }
// }
// // void LS0603RGB_Breathing_Sine(RGB_Color base_color, float_t frequency, uint32_t delay)
// // {
// //     uint32_t max_duty_cycle = __HAL_TIM_GET_AUTORELOAD(&htim2);

// //     /* 基础占空比计算（根据颜色分量比例） */
// //     float_t R_ratio = (float_t)base_color.R / 255.0;
// //     float_t G_ratio = (float_t)base_color.G / 255.0;
// //     float_t B_ratio = (float_t)base_color.B / 255.0;

// //     float_t brightness = 0; // 亮度比例（0 ~ 1）
// //     // frequency = 0.01; // 呼吸周期频率（调整此值可改变呼吸周期速度）

// //     while (1)
// //     {
// //         // 使用正弦波计算亮度变化（归一化到 0 ~ 1）
// //         brightness = (sin(HAL_GetTick() * frequency) + 1) / 2.0;

// //         // 根据亮度比例调整各通道的占空比
// //         uint32_t R_duty_cycle = (uint32_t)(R_ratio * brightness * max_duty_cycle);
// //         uint32_t G_duty_cycle = (uint32_t)(G_ratio * brightness * max_duty_cycle);
// //         uint32_t B_duty_cycle = (uint32_t)(B_ratio * brightness * max_duty_cycle);

// //         // 设置 PWM 占空比
// //         __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_R, R_duty_cycle);
// //         __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_G, G_duty_cycle);
// //         __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_B, B_duty_cycle);

// //         // 延时控制平滑度
// //         HAL_Delay(delay);
// //     }
// // }

// /******************************** 闪烁优化算法 ************************************ */

// void LS0603RGB_Blinking(RGB_Color color, uint32_t on_time, uint32_t off_time)
// {
//     uint32_t ARR = __HAL_TIM_GET_AUTORELOAD(&htim2);

//     uint32_t R_BASE_CCR = (uint32_t)((float_t)color.R / 255.0 * ARR);
//     uint32_t G_BASE_CCR = (uint32_t)((float_t)color.G / 255.0 * ARR);
//     uint32_t B_BASE_CCR = (uint32_t)((float_t)color.B / 255.0 * ARR);

//     int32_t R_CCR = R_BASE_CCR;
//     int32_t G_CCR = G_BASE_CCR;
//     int32_t B_CCR = B_BASE_CCR;

//     while (1)
//     {
//         __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_R, R_CCR);
//         __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_G, G_CCR);
//         __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_B, B_CCR);

//         HAL_Delay(on_time);

//         __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_R, 0);
//         __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_G, 0);
//         __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_B, 0);

//         HAL_Delay(off_time);
//     }
// }

// /**********************************衰退渐变算法 ************************************ */

// /************************** 计算过渡比例 t 的几种算法 ********************* */

// float_t linear_interpolation(float_t t)
// {
//     float_t k = 1.0f;

//     if (k*t >= 1)
//     {
//        return 1;
//     }else if (k * t <= 0)
//     {
//         return 0;
//     }
//     return k * t;
// }


// float_t exp_interpolation(float_t t)
// {
//     float_t k = 0.985f;
//     return (1 - expf(-k * t));
// }

// /**
//  * @brief 非线性插值（使用正弦曲线）
//  *
//  * 正弦插值（Sine Interpolation）能使过渡效果非常平滑，尤其在颜色渐变的两端：
//  *
//  * f(t) = (1 - cosf(t * M_PI)) / 2.0f ,  f(t) 值域为[0,1]  cos(α + nΠ) = (+-)cos(α) α∈(0, Π/2)
//  *
//  * f(t) 在定义域[0, 1]内是增函数
//  *
//  * 其中，t 是渐变的时间比例（从0到1），cos 函数产生从慢到快，再从快到慢的自然变化。
//  *
//  * @param t
//  * @return
//  */
// float sine_interpolation(float t)
// {
//     return (1 - cosf(t * M_PI)) / 2.0f; /* [0, 1] 之间的平滑过渡 */
// }

// /* Ease-In 过渡
// 权重 t 小于0.5时 三次方加速权重
// */
// float ease_in(float t)
// {
//     return t * t * t; /* 立方插值 */
// }

// /* Ease-Out 过渡 */
// float ease_out(float t)
// {
//     return 1.0f - powf(1.0f - t, 3); // 立方插值的反向
// }

// // Ease-In, Ease-Out 组合过渡
// float ease_in_out(float t)
// {
//     if (t < 0.5f)
//         return 4.0f * t * t * t; // 前半段是加速的
//     else
//         return 1.0f - powf(-2.0f * t + 2.0f, 3) / 2.0f; // 后半段是减速的
// }

// /****************************************************************************** */

// /**
//  * @brief 线性插值混合两个颜色
//  * @param color1
//  * @param color2
//  * @param t 为权重因子 (0 到 1)
//  * @return 混合后的 RGB 结构体
//  */
// RGB_Color mix_colors_liner(RGB_Color color1, RGB_Color color2, float t)
// {
//     RGB_Color mixedColor;

//     // float_t k = 0.8;      /* 权重变化速率 k越大，权重变化越块 */
//     // float_t b = 0.5;
//     // float_t y = k * t + b;
//     float_t y = t;

//     /* 确保权重 y 在 0 到 1 之间 */
//     if (y < 0)
//         y = 0;
//     if (y > 1)
//         y = 1;

//     /* 通过加权平均计算混合颜色的RGB值 */
//     mixedColor.R = (uint8_t)(color1.R * (1 - y) + color2.R * y);
//     mixedColor.G = (uint8_t)(color1.G * (1 - y) + color2.G * y);
//     mixedColor.B = (uint8_t)(color1.B * (1 - y) + color2.B * y);

//     return mixedColor;
// }

// /**
//  * @brief 非线性（sine曲线）插值混合两种颜色
//  * @param color1
//  * @param color2
//  * @param t 渐变的时间比例 t
//  * @return
//  */
// RGB_Color mix_colors_sine(RGB_Color color1, RGB_Color color2, float t)
// {

//     float sine_t = sine_interpolation(t); /* 计算正弦插值权重系数 */

//     RGB_Color mixedColor;

//     /* 使用正弦插值系数作为权重计算混合颜色 */
//     mixedColor.R = (uint8_t)(color1.R * (1 - sine_t) + color2.R * sine_t);
//     mixedColor.G = (uint8_t)(color1.G * (1 - sine_t) + color2.G * sine_t);
//     mixedColor.B = (uint8_t)(color1.B * (1 - sine_t) + color2.B * sine_t);

//     return mixedColor;
// }


// /**
//  * @brief 衰退渐变
//  * @param color1 第一个颜色
//  * @param color2 第二个颜色
//  * @param func_interpolation 插值函数 可选 线性插值 sine插值 exp插值 更多插值算法还未实现
//  * @param transition_time 渐变时间
//  * @param scale 时间粒度
//  * @param delay 
//  * @param mode mode1 单向渐变 mode2 双向渐变 
//  * 
//  * func_interpolation 指向线性插值时，实验参数如下：
//  * LS0603RGB_Fading_Transition(color1, color2, linear_interpolation, 100, 0.02, 20, 2);
//  * 
//  */
// void LS0603RGB_Fading_Transition(RGB_Color color1, RGB_Color color2, 
//                                   float_t (*func_interpolation)(float_t t), 
//                                   uint32_t transition_time, float_t scale, uint8_t delay, uint8_t mode)
// {
//     uint32_t ARR = __HAL_TIM_GET_AUTORELOAD(&htim2);

//     /* 获取每个通道的初始 CCR 值 */
//     uint32_t COLOR1_R_BASE_CCR = (uint32_t)((float_t)color1.R / 255.0 * ARR);
//     uint32_t COLOR1_G_BASE_CCR = (uint32_t)((float_t)color1.G / 255.0 * ARR);
//     uint32_t COLOR1_B_BASE_CCR = (uint32_t)((float_t)color1.B / 255.0 * ARR);
//     int32_t COLOR1_R_CCR = COLOR1_R_BASE_CCR;
//     int32_t COLOR1_G_CCR = COLOR1_G_BASE_CCR;
//     int32_t COLOR1_B_CCR = COLOR1_B_BASE_CCR;

//     uint32_t COLOR2_R_BASE_CCR = (uint32_t)((float_t)color2.R / 255.0 * ARR);
//     uint32_t COLOR2_G_BASE_CCR = (uint32_t)((float_t)color2.G / 255.0 * ARR);
//     uint32_t COLOR2_B_BASE_CCR = (uint32_t)((float_t)color2.B / 255.0 * ARR);
//     int32_t COLOR2_R_CCR = COLOR2_R_BASE_CCR;
//     int32_t COLOR2_G_CCR = COLOR2_G_BASE_CCR;
//     int32_t COLOR2_B_CCR = COLOR2_B_BASE_CCR;

//     /* 获取每个通道需要渐变的最大最小值 */
//     int32_t MAX_R_CCR = COLOR1_R_CCR >= COLOR2_R_CCR ? COLOR1_R_CCR : COLOR2_R_CCR;
//     int32_t MIN_R_CCR = COLOR1_R_CCR >= COLOR2_R_CCR ? COLOR2_R_CCR : COLOR1_R_CCR;
//     int32_t MAX_G_CCR = COLOR1_G_CCR >= COLOR2_G_CCR ? COLOR1_G_CCR : COLOR2_G_CCR;
//     int32_t MIN_G_CCR = COLOR1_G_CCR >= COLOR2_G_CCR ? COLOR2_G_CCR : COLOR1_G_CCR;
//     int32_t MAX_B_CCR = COLOR1_B_CCR >= COLOR2_B_CCR ? COLOR1_B_CCR : COLOR2_B_CCR;
//     int32_t MIN_B_CCR = COLOR1_B_CCR >= COLOR2_B_CCR ? COLOR2_B_CCR : COLOR1_B_CCR;

//     /* 计算各个通道的 CCR 范围 */
//     int32_t R_CCR_RANGE = MAX_R_CCR - MIN_R_CCR;
//     int32_t G_CCR_RANGE = MAX_G_CCR - MIN_G_CCR;
//     int32_t B_CCR_RANGE = MAX_B_CCR - MIN_B_CCR;

//     /* 临时变量来存储每个通道当前的 CCR 值 */
//     int32_t tmp_R_CCR = 0;
//     int32_t tmp_G_CCR = 0;
//     int32_t tmp_B_CCR = 0;

//     /* 渐变时间 t 在线性插值下为了满足归一化 控制范围 [0, 1] */
//     float_t t = 0.0f;
//     while (1) /* 循环，控制渐变过程 */
//     {
//         /* 计算每个通道的插值 */
//         tmp_R_CCR = (int32_t)(R_CCR_RANGE * func_interpolation(t));
//         tmp_G_CCR = (int32_t)(G_CCR_RANGE * func_interpolation(t));
//         tmp_B_CCR = (int32_t)(B_CCR_RANGE * func_interpolation(t));

//         /* 更新每个通道的 CCR 值，确保逐步增加或减少 */
//         if (COLOR1_R_CCR < COLOR2_R_CCR)
//         {
//             __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_R, MIN_R_CCR + tmp_R_CCR);  /* 增加 */
//         }
//         else
//         {
//             __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_R, MAX_R_CCR - tmp_R_CCR);  /* 减少 */
//         }

//         if (COLOR1_G_CCR < COLOR2_G_CCR)
//         {
//             __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_G, MIN_G_CCR + tmp_G_CCR);  /* 增加 */
//         }
//         else
//         {
//             __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_G, MAX_G_CCR - tmp_G_CCR);  /* 减少 */
//         }

//         if (COLOR1_B_CCR < COLOR2_B_CCR)
//         {
//             __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_B, MIN_B_CCR + tmp_B_CCR);  /* 增加 */
//         }
//         else
//         {
//             __HAL_TIM_SET_COMPARE(&htim2, LS0603RGB_B, MAX_B_CCR - tmp_B_CCR);  /* 减少 */
//         }

//         t += scale;  /* 逐步增加 t 的值  控制 scale 大小，实验参数是0.02 */
//         if (t > 1.0f) 
//         {
//             t = 1.0f;  /* 确保 t 不超过 1 */
//             if (mode == 2)  /* 双向渐变模式：当 t 达到 1 时反转方向 */
//             {
//                 /* 交换颜色，重复上面的渐变逻辑 进行反向渐变 */
//                 RGB_Color temp = color1;
//                 color1 = color2;
//                 color2 = temp;

//                 /* 重新计算CCR范围 */
//                 COLOR1_R_CCR = (int32_t)((float_t)color1.R / 255.0 * ARR);
//                 COLOR1_G_CCR = (int32_t)((float_t)color1.G / 255.0 * ARR);
//                 COLOR1_B_CCR = (int32_t)((float_t)color1.B / 255.0 * ARR);
//                 COLOR2_R_CCR = (int32_t)((float_t)color2.R / 255.0 * ARR);
//                 COLOR2_G_CCR = (int32_t)((float_t)color2.G / 255.0 * ARR);
//                 COLOR2_B_CCR = (int32_t)((float_t)color2.B / 255.0 * ARR);

//                 MAX_R_CCR = COLOR1_R_CCR >= COLOR2_R_CCR ? COLOR1_R_CCR : COLOR2_R_CCR;
//                 MIN_R_CCR = COLOR1_R_CCR >= COLOR2_R_CCR ? COLOR2_R_CCR : COLOR1_R_CCR;
//                 MAX_G_CCR = COLOR1_G_CCR >= COLOR2_G_CCR ? COLOR1_G_CCR : COLOR2_G_CCR;
//                 MIN_G_CCR = COLOR1_G_CCR >= COLOR2_G_CCR ? COLOR2_G_CCR : COLOR1_G_CCR;
//                 MAX_B_CCR = COLOR1_B_CCR >= COLOR2_B_CCR ? COLOR1_B_CCR : COLOR2_B_CCR;
//                 MIN_B_CCR = COLOR1_B_CCR >= COLOR2_B_CCR ? COLOR2_B_CCR : COLOR1_B_CCR;

//                 /* 重新计算通道范围 */
//                 R_CCR_RANGE = MAX_R_CCR - MIN_R_CCR;
//                 G_CCR_RANGE = MAX_G_CCR - MIN_G_CCR;
//                 B_CCR_RANGE = MAX_B_CCR - MIN_B_CCR;
//                 t = 0.0f;  // 重置 t 以开始反向渐变
//             }
//             else /* 采用mode 1 */
//             {
//                 break;  /* 如果是单向渐变，结束循环 */
//             }
//         }

//         HAL_Delay(delay);  /* 延时控制每次更新的频率 */
//     }
// }
