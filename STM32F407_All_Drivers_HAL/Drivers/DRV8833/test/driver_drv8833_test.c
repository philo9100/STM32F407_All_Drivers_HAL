#include "driver_drv8833_test.h"

#include "delay.h"

void driver_drv8833_test(void)
{
    while (1)
    {
        drv8833_rotation_clockwise(100);
        
        delay_ms(500);

        drv8833_rotation_counterclockwise(100);        

        delay_ms(500);
    }

}