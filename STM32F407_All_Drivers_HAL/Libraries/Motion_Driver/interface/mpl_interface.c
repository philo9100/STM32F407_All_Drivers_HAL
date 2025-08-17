#include "mpl_interface.h"

int i2c_write(unsigned char addr, unsigned char reg, unsigned short len,  unsigned char *buf)
{
    // HAL_I2C_Mem_Write(, addr, reg, I2C_MEMADD_SIZE_8BIT, buf, len, 1000);
}

int i2c_read(unsigned char addr, unsigned char reg, unsigned short len, unsigned char *buf)
{
    // HAL_I2C_Mem_Read(, addr, reg, I2C_MEMADD_SIZE_8BIT, buf, len, 1000);
}

/* delay_ms 已经在 delay.c 中实现过了，引入头文件后这里 __weak 函数会直接调用 */

void get_ms(unsigned long *timestamp)
{
    *timestamp = get_timestamp_ms();
}
