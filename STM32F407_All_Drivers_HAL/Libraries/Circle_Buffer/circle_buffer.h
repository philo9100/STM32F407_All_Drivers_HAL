#ifndef __CIRCLE_BUF_H__
#define __CIRCLE_BUF_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

typedef struct circle_buf_s
{
	uint32_t r; /* 循环buf 的队头 */
	uint32_t w; /* 循环buf 的队尾 */
	uint32_t len;
	uint8_t *buf;
} circle_buf_t, *p_circle_buf_t;

void circle_buf_init(p_circle_buf_t pCircleBuf, uint8_t *buf, uint32_t len);
int circle_buf_read(p_circle_buf_t pCircleBuf, uint8_t *pVal);
int circle_buf_write(p_circle_buf_t pCircleBuf, uint8_t val);

#ifdef __cplusplus
}
#endif

#endif /* __CIRCLE_BUF_H__ */
