#include "driver_sg90_test.h"
#include "tim.h"

void sg90_test(void)
{
    sg90_init(&htim12);

    while (1)
    {
        // sg90_set_angle(0);
        // HAL_Delay(300);
        // sg90_set_angle(180);
        // HAL_Delay(300);

        // // 进行测试调节
        // for (uint8_t angle = 0; angle <= 180; angle += 30)
        // {
        //     sg90_set_angle(angle);
        //     HAL_Delay(300);
        // }
        // for (uint8_t angle = 180; angle > 0; angle -= 30)
        // {
        //     sg90_set_angle(angle);
        //     HAL_Delay(300);
        // }

        // testwidth();

        /************* 功能测试 **************** */
        for (uint8_t i = 0; i < 3; i++)
        {
            sg90_set_angle(0);
            HAL_Delay(200);
            sg90_set_angle(180);
            HAL_Delay(200);

            // 进行测试调节
            for (uint8_t angle = 0; angle <= 180; angle += 30)
            {
                sg90_set_angle(angle);
                HAL_Delay(300);
            }
        }

        /************ cool ********** */
        // 正弦波动效果
        for (uint16_t i = 0; i < 360; i += 2)
        {
            // 使用正弦函数生成波形，振幅为75度，中心在90度
            float rad = (float)i * 3.14159f / 180.0f;
            uint8_t angle = 90 + (int)(120 * sinf(rad));
            sg90_set_angle(angle);
            HAL_Delay(100);
        }
        HAL_Delay(200);

        // 随机平滑变化
        uint8_t current_angle = 90;
        uint8_t target_angle;
        for (uint8_t i = 0; i < 3; i++)
        {
            target_angle = 0 + (rand() % 180); // 随机角度范围在0-180之间

            // 平滑过渡到目标角度
            if (target_angle > current_angle)
            {
                for (uint8_t angle = current_angle; angle <= target_angle; angle++)
                {
                    sg90_set_angle(angle);
                    HAL_Delay(15);
                }
            }
            else
            {
                for (uint8_t angle = current_angle; angle >= target_angle; angle--)
                {
                    sg90_set_angle(angle);
                    HAL_Delay(15);
                }
            }

            current_angle = target_angle;
            HAL_Delay(300);
        }


    }
}
