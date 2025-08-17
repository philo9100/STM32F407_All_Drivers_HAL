#include "circle_buffer.h"

/**
 * @brief 初始化循环队列 buffer
 * @param pCircleBuf
 * @param len
 * @param buf
 */
void circle_buf_init(p_circle_buf_t pCircleBuf, uint8_t *buf, uint32_t len)
{
	pCircleBuf->r = pCircleBuf->w = 0;
	pCircleBuf->len = len;
	pCircleBuf->buf = buf;
}

/**
 * @brief 判断循环队列 buffer 是否为空
 * @param pCircleBuf
 * @return
 */
int circle_buf_is_empty(p_circle_buf_t pCircleBuf)
{
	return (pCircleBuf->r == pCircleBuf->w);
}

/**
 * @brief 判断循环队列 buffer 是否满
 * @param pCircleBuf
 * @return
 */
int circle_buf_is_full(p_circle_buf_t pCircleBuf)
{
	return (pCircleBuf->w + 1) % pCircleBuf->len == pCircleBuf->r;
}

/**
 * @brief 循环队列 buf 出队操作
 * @param pCircleBuf
 * @param pVal
 * @return
 */
int circle_buf_read(p_circle_buf_t pCircleBuf, uint8_t *pVal)
{
	if (circle_buf_is_empty(pCircleBuf)) /* 如果循环buf 为空 */
	{
		return -1; /* buf为空，读取失败 */
	}

	*pVal = pCircleBuf->buf[pCircleBuf->r];

	pCircleBuf->r = (pCircleBuf->r + 1) % pCircleBuf->len;

	return 0;
}

/**
 * @brief 循环队列 buf 入队操作
 * @param pCircleBuf
 * @param val
 * @return
 */
int circle_buf_write(p_circle_buf_t pCircleBuf, uint8_t val)
{
	if (circle_buf_is_full(pCircleBuf)) /* 如果循环buf 已满 */
	{
		return -1; /* buf已满，写入失败 */
	}
	pCircleBuf->buf[pCircleBuf->w] = val;

	pCircleBuf->w = (pCircleBuf->w + 1) % pCircleBuf->len;

	return 0;
}
