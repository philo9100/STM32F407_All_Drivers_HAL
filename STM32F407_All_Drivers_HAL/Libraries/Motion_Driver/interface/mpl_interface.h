#ifndef __MPL_INTERFACE_H__
#define __MPL_INTERFACE_H__

/* 需要实现接口函数，依次引入头文件，在不修改库源文件的情况下，重写接口函数 */
#include "delay.h"
#include "timestamp.h"

#ifdef __cplusplus
extern "C" {
#endif

int i2c_write(unsigned char addr, unsigned char reg, unsigned short len,  unsigned char *buf);
int i2c_read(unsigned char addr, unsigned char reg, unsigned short len, unsigned char *buf);
void get_ms(unsigned long *timestamp);

#ifdef __cplusplus
}
#endif

#endif
