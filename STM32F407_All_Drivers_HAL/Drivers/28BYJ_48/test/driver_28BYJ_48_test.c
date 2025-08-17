#include "driver_28BYJ_48_test.h"
#include "tim.h"

void a_28byj_84_test(void)
{
    
    a_28byj_48_init(&htim4);

    motor_step_mode_t step_mode = STEP_MODE_HALF; // Set the desired step mode
    uint16_t time_delay_us = 1000; // Set delay between steps

    // while (1) {
    //     // Rotate clockwise for 5 seconds
    //     for (uint32_t i = 0; i < (5000000 / time_delay_us); i++) {
    //         a_28byj_48_rotation_clockwise(step_mode, time_delay_us);
    //     }

    //     // Rotate counterclockwise for 5 seconds
    //     for (uint32_t i = 0; i < (5000000 / time_delay_us); i++) {
    //         a_28byj_48_rotation_counterclockwise(step_mode, time_delay_us);
    //     }
    // }


    for (uint8_t i = 0; i < 100; i++)
    {
        a_28byj_48_step_angle(step_mode, 90, 1);

        delay_s(2);
    }
    
}

// /* Test Function */
// void test_motor_motion(void)
// {
//     int32_t current_position = 0;
//     float speed_rpm = 5.0;

//     a_28byj_48_init(&htim4);

//     // First Range: 0 to 180 degrees
//     for (int i = 0; i < 2; i++) { // Repeat twice
//         for (float angle = 0; angle <= 180; angle += 30) {
//             // Accelerate from 5 RPM to 30 RPM
//             for (float local_speed = 5; local_speed <= 30; local_speed += 5) {
//                 a_28byj_48_step_angle(STEP_MODE_HALF, angle, 1); // Forward
//                 a_28byj_48_step_angle(STEP_MODE_HALF, angle, 0); // Backward
//             }
//             for (int j = 0; j < 3; j++) { // 3 back-and-forth movements
//                 a_28byj_48_step_angle(STEP_MODE_HALF, 30, 1);
//                 a_28byj_48_step_angle(STEP_MODE_HALF, 30, 0);
//             }
//         }
//     }

//     // Second Range: 180 to 360 degrees
//     for (int i = 0; i < 2; i++) { // Repeat twice
//         for (float angle = 180; angle <= 360; angle += 30) {
//             // Accelerate from 5 RPM to 30 RPM
//             for (float local_speed = 5; local_speed <= 30; local_speed += 5) {
//                 a_28byj_48_step_angle(STEP_MODE_HALF, angle, 1); // Forward
//                 a_28byj_48_step_angle(STEP_MODE_HALF, angle, 0); // Backward
//             }
//             for (int j = 0; j < 3; j++) { // 3 back-and-forth movements
//                 a_28byj_48_step_angle(STEP_MODE_HALF, 30, 1);
//                 a_28byj_48_step_angle(STEP_MODE_HALF, 30, 0);
//             }
//         }
//     }
// }


// Function to perform the operation within a range
void perform_motion_within_range(float start_angle, float end_angle, int repetitions)
{
    for (int repeat = 0; repeat < repetitions; repeat++)
    {
        float speed_rpm = 5.0;       // Initial speed
        float speed_increment = 5.0; // Speed increment for each 30-degree section

        for (float angle = start_angle; angle < end_angle; angle += 30)
        {
            // Calculate speed for this range
            uint16_t time_delay_us = a_28byj_48_set_speed(STEP_MODE_HALF, speed_rpm);

            // Perform back-and-forth motion 5 times in the current 30-degree range
            for (int swing = 0; swing < 5; swing++)
            {
                a_28byj_48_step_angle(STEP_MODE_HALF, 30, 1); // Forward
                a_28byj_48_step_angle(STEP_MODE_HALF, 30, 0); // Backward
            }

            speed_rpm += speed_increment; // Increase speed for the next range
        }

        // Perform mirror motion from end_angle back to start_angle
        for (float angle = end_angle - 30; angle >= start_angle; angle -= 30)
        {
            speed_rpm -= speed_increment; // Decrease speed for the reverse range
            uint16_t time_delay_us = a_28byj_48_set_speed(STEP_MODE_HALF, speed_rpm);

            // Perform back-and-forth motion 5 times in the current 30-degree range
            for (int swing = 0; swing < 5; swing++)
            {
                a_28byj_48_step_angle(STEP_MODE_HALF, 30, 1); // Forward
                a_28byj_48_step_angle(STEP_MODE_HALF, 30, 0); // Backward
            }
        }
    }
}

/* Test Function */
void test_motor_motion(void) {

    a_28byj_48_init(&htim4);

    int32_t current_position = 0;

    while (1)
    {
        // Perform the operation from 0° to 180°
        perform_motion_within_range(0, 180, 3);

        // Perform the operation from 180° to 360°
        perform_motion_within_range(180, 360, 1);
    }
}
