#include "driver_ir_remote.h"

/**
 * @brief chip information definition
 */
#define CHIP_NAME                           "NEC IR REMOTE" /**< chip name */
#define MANUFACTURER_NAME                   "NEC"   /**< manufacturer name */
#define SUPPLY_VOLTAGE_MIN                  2.7f   /**< chip min supply voltage */
#define SUPPLY_VOLTAGE_MAX                  5.5f   /**< chip max supply voltage */
#define MAX_CURRENT                         1.5f          /**< chip max current */
#define TEMPERATURE_MIN                     -40.0f    /**< chip min operating temperature */
#define TEMPERATURE_MAX                     125.0f    /**< chip max operating temperature */
#define DRIVER_VERSION                      1000       /**< driver version */

/**
 * @brief frame check definition
 */
#define IR_REMOTE_CHECK_START_HIGH          9000    /**< start frame high time */
#define IR_REMOTE_CHECK_START_LOW           4500     /**< start frame low time */
#define IR_REMOTE_CHECK_DATA0_HIGH          562     /**< bit 0 frame high time */
#define IR_REMOTE_CHECK_DATA0_LOW           562      /**< bit 0 frame low time */
#define IR_REMOTE_CHECK_DATA1_HIGH          562     /**< bit 1 frame high time */
#define IR_REMOTE_CHECK_DATA1_LOW           1687     /**< bit 1 frame low time */
#define IR_REMOTE_CHECK_DATA_0_1_EDGE       1100 /**< data 0 and 1 edge */
#define IR_REMOTE_CHECK_STOP                562           /**< stop time */
#define IR_REMOTE_CHECK_REPEAT              2250        /**< repeat time */

/**
 * @brief     check the frame time
 * @param[in] check is the checked time
 * @param[in] t is the standard time
 * @return    status code
 *            - 0 success
 *            - 1 checked failed
 * @note      none
 */
static inline uint8_t a_check_frame(uint16_t check, uint16_t t)
{
    /* 检查一帧数据中每个脉冲部分时间长度误差是否超过 NEC 协议规定的每个部分标准时间长度的 IR_REMOTE_MAX_RANGE （最大误差范围） */
    if (abs(check - t) > (int)((float)(t) * IR_REMOTE_MAX_RANGE))        /* check the time */
    {
        return 1;                                                        /* check failed */
    }
    else
    {
        return 0;                                                        /* success return 0 */
    }
}

/**
 * @brief     ir_remote nec repeat decode
 * @param[in] *handle points to an ir_remote handle structure
 * @note      none
 *
 * 参考 ir_remote_nec_decode 的详细注释
 *
 */
static void a_ir_remote_nec_repeat_decode(ir_remote_handle_t *handle)
{
    uint16_t i;
    uint16_t len;
    ir_remote_t data;
    
    len = handle->decode_len - 1;                                                         /* len - 1 */
    for (i = 0; i < len; i++)                                                             /* diff all time */
    {
        int64_t diff;
        
        diff = (int64_t)((int64_t)handle->decode[i + 1].t.s -
               (int64_t)handle->decode[i].t.s) * 1000000 + 
               (int64_t)((int64_t)handle->decode[i + 1].t.us -
               (int64_t)handle->decode[i].t.us);                                          /* diff time */
        handle->decode[i].diff_us = (uint32_t)diff;                                       /* save the time diff */
    }
    
    if (a_check_frame(handle->decode[0].diff_us, IR_REMOTE_CHECK_START_HIGH) != 0)        /* check start diff */
    {
        if (handle->receive_callback != NULL)                                             /* check the receive callback */
        {
            data.address = 0x00;                                                          /* set address 0x00 */
            data.command = 0x00;                                                          /* set command 0x00 */
            data.status = IR_REMOTE_STATUS_FRAME_INVALID;                                 /* frame invalid */
            handle->receive_callback(&data);                                              /* run the callback */
        }
        
        return;                                                                           /* return */
    }
    if (a_check_frame(handle->decode[1].diff_us, IR_REMOTE_CHECK_REPEAT) != 0)            /* check repeat */
    {
        if (handle->receive_callback != NULL)                                             /* check the receive callback */
        {
            data.address = 0x00;                                                          /* set address 0x00 */
            data.command = 0x00;                                                          /* set command 0x00 */
            data.status = IR_REMOTE_STATUS_FRAME_INVALID;                                 /* frame invalid */
            handle->receive_callback(&data);                                              /* run the callback */
        }
        
        return;                                                                           /* return */
    }
    if (a_check_frame(handle->decode[2].diff_us, IR_REMOTE_CHECK_STOP) != 0)              /* check stop */
    {
        if (handle->receive_callback != NULL)                                             /* check the receive callback */
        {
            data.address = 0x00;                                                          /* set address 0x00 */
            data.command = 0x00;                                                          /* set command 0x00 */
            data.status = IR_REMOTE_STATUS_FRAME_INVALID;                                 /* frame invalid */
            handle->receive_callback(&data);                                              /* run the callback */
        }
        
        return;                                                                           /* return */
    }
    
    if (handle->receive_callback != NULL)                                                 /* check the receive callback */
    {
        data.address = handle->last_code.address;                                         /* set address 0x00 */
        data.command = handle->last_code.command;                                         /* set command 0x00 */
        data.status = IR_REMOTE_STATUS_REPEAT;                                            /* frame invalid */
        handle->receive_callback(&data);                                                  /* run the callback */
    }
}

/**
 * @brief     ir_remote nec decode
 * @param[in] *handle points to an ir_remote handle structure
 * @note      none
 */
static void a_ir_remote_nec_decode(ir_remote_handle_t *handle)
{
    uint8_t tmp;        /* 临时存储解析出的数据 */
    uint8_t tmp_r;      /* 临时存储解析出的数据反码 */
    uint8_t tmp_cmp;    /* 临时存储反码的反码用于和原码比较是否一致，检验使用 */
    uint16_t i;
    uint16_t len;
    ir_remote_t data;

    /* 计算脉冲序列中相邻脉冲之间时间差的个数。 */
    /* 如果脉冲序列中有 n 个脉冲，那么相邻脉冲之间的时间差就有 n-1 个，len 确保后面的循环计算时间差时不会越界 */
    len = handle->decode_len - 1; /* len - 1 */

    /* 一帧信息中相邻两个脉冲之间的时间差计算，即用来计算一个脉冲的时长 */
    /* 时间差数据将用于后续解析地址码和命令码 */
    for (i = 0; i < len; i++) /* diff all time */
    {
        int64_t diff;
        
        diff = (int64_t)((int64_t)handle->decode[i + 1].t.s -
               (int64_t)handle->decode[i].t.s) * 1000000 + 
               (int64_t)((int64_t)handle->decode[i + 1].t.us -
               (int64_t)handle->decode[i].t.us);                                                              /* diff time */
        handle->decode[i].diff_us = (uint32_t)diff;        /* save the time diff */
    }

    /* 检查起始位的高频信号部分的时间是否满足 9ms（9000μs）的要求 */
    if (a_check_frame(handle->decode[0].diff_us, IR_REMOTE_CHECK_START_HIGH) != 0) /* check start diff */
    {   
        /* 错误则会执行回调，给出错误信息 */
        if (handle->receive_callback != NULL) /* check the receive callback */
        {
            data.address = 0x00;                          /* set address 0x00 */
            data.command = 0x00;                          /* set command 0x00 */
            data.status = IR_REMOTE_STATUS_FRAME_INVALID; /* frame invalid */
            handle->receive_callback(&data);              /* run the callback */
        }

        return; /* return */
    }

    /* 检查起始位的低电平部分的时间是否满足 4.5ms（4500μs）的要求 */
    if (a_check_frame(handle->decode[1].diff_us, IR_REMOTE_CHECK_START_LOW) != 0) /* check start low */
    {
        if (handle->receive_callback != NULL) /* check the receive callback */
        {
            data.address = 0x00;                          /* set address 0x00 */
            data.command = 0x00;                          /* set command 0x00 */
            data.status = IR_REMOTE_STATUS_FRAME_INVALID; /* frame invalid */
            handle->receive_callback(&data);              /* run the callback */
        }

        return; /* return */
    }

    /* 临时存储解析出的地址码 */
    tmp = 0; /* init 0 */
    /* 检查 8 位地址码的每一个逻辑位的高频信号部分的时间和低电平部分信号的时间是否满足要求 */
    for (i = 0; i < 8; i++) /* parse 8 bit */
    {
        /* 略过起始位的高频脉冲部分和低电平信号部分从地址码的高频信号部分开始，检查每个逻辑位的高频信号部分的时间是否满足要求 */
        if (a_check_frame(handle->decode[2 + i * 2 + 0].diff_us, IR_REMOTE_CHECK_DATA1_HIGH) != 0) /* check data high */
        {
            if (handle->receive_callback != NULL) /* check the receive callback */
            {
                data.address = 0x00;                     /* set address 0x00 */
                data.command = 0x00;                     /* set command 0x00 */
                data.status = IR_REMOTE_STATUS_ADDR_ERR; /* address error */
                handle->receive_callback(&data);         /* run the callback */
            }

            return; /* return */
        }

        /* 略过起始位的高频脉冲部分和低电平信号部分从地址码的高频信号部分开始，检查每个逻辑位的低电平部分时长来区分是逻辑 "0" 还是 逻辑 "1" */
        /* 如果每个逻辑位的低电平信号时长大于 IR_REMOTE_CHECK_DATA_0_1_EDGE 规定的长度，可以判断为逻辑 "1"，反之为逻辑 "0" */
        /* 其中 IR_REMOTE_CHECK_DATA_0_1_EDGE 我取了逻辑 "0" 和 逻辑 "1" 规定的标准时长的中位数 (562 + 1687) / 2 */
        if (handle->decode[2 + i * 2 + 1].diff_us > IR_REMOTE_CHECK_DATA_0_1_EDGE) /* check data0 and data1 */
        {
            /* 如果是逻辑 "1"，检查逻辑 "1" 的低电平部分的时间是否满足要求*/
            if (a_check_frame(handle->decode[2 + i * 2 + 1].diff_us, IR_REMOTE_CHECK_DATA1_LOW) != 0) /* check data 1 */
            {
                data.address = 0x00;                     /* set address 0x00 */
                data.command = 0x00;                     /* set command 0x00 */
                data.status = IR_REMOTE_STATUS_ADDR_ERR; /* address error */
                if (handle->receive_callback != NULL)    /* check the receive callback */
                {
                    handle->receive_callback(&data); /* run the callback */
                }

                return; /* return */
            }
            /* NEC协议 按照低位在前，高位在后的顺序发送（LSB），先接收到的是低位数据，后接受到的数据依次左移到高位 */
            tmp |= 1 << i; /* set bit */
        }
        else /* check data 0 */
        {
            /* 如果是逻辑 "0"，检查逻辑 "0" 的低电平部分的时间是否满足要求*/
            if (a_check_frame(handle->decode[2 + i * 2 + 1].diff_us, IR_REMOTE_CHECK_DATA0_LOW) != 0) /* check data 0 */
            {
                data.address = 0x00;                     /* set address 0x00 */
                data.command = 0x00;                     /* set command 0x00 */
                data.status = IR_REMOTE_STATUS_ADDR_ERR; /* address error */
                if (handle->receive_callback != NULL)    /* check the receive callback */
                {
                    handle->receive_callback(&data); /* run the callback */
                }

                return; /* return */
            }
            /* 按照低位在前，高位在后的顺序发送（LSB），先接收到的是低位数据，后接受到的数据依次左移到高位 */
            tmp |= 0 << i; /* set bit */
        }
    }

    /* 临时存储解析出的地址反码 */
    tmp_r = 0; /* init 0 */
    /* 检查 8 位地址反码的每一个逻辑位的高频信号部分的时间和低电平部分信号的时间是否满足要求 */
    for (i = 0; i < 8; i++) /* parse 8 bit */
    {
        /* 略过起始位和地址码的部分从地址反码的高频信号部分开始，检查每个逻辑位的高频信号部分的时间是否满足要求 */
        if (a_check_frame(handle->decode[18 + i * 2 + 0].diff_us, IR_REMOTE_CHECK_DATA1_HIGH) != 0) /* check data high */
        {
            if (handle->receive_callback != NULL) /* check the receive callback */
            {
                data.address = 0x00;                     /* set address 0x00 */
                data.command = 0x00;                     /* set command 0x00 */
                data.status = IR_REMOTE_STATUS_ADDR_ERR; /* address error */
                handle->receive_callback(&data);         /* run the callback */
            }

            return; /* return */
        }

        /* 略过起始位和地址码的部分从地址码的反码的高频信号部分开始，检查每个逻辑位的低电平部分时长来区分是逻辑 "0" 还是 逻辑 "1" */
        /* 如果每个逻辑位的低电平信号时长大于 IR_REMOTE_CHECK_DATA_0_1_EDGE 规定的长度，可以判断为逻辑 "1"，反之为逻辑 "0" */
        /* 其中 IR_REMOTE_CHECK_DATA_0_1_EDGE 我取了逻辑 "0" 和 逻辑 "1" 规定的标准时长的中位数 (562 + 1687) / 2 */
        if (handle->decode[18 + i * 2 + 1].diff_us > IR_REMOTE_CHECK_DATA_0_1_EDGE) /* check data0 and data1 */
        {
            /* 如果是逻辑 "1"，检查逻辑 "1" 的低电平部分的时间是否满足要求*/
            if (a_check_frame(handle->decode[18 + i * 2 + 1].diff_us, IR_REMOTE_CHECK_DATA1_LOW) != 0) /* check data 1 */
            {
                data.address = 0x00;                     /* set address 0x00 */
                data.command = 0x00;                     /* set command 0x00 */
                data.status = IR_REMOTE_STATUS_ADDR_ERR; /* address error */
                if (handle->receive_callback != NULL)    /* check the receive callback */
                {
                    handle->receive_callback(&data); /* run the callback */
                }

                return; /* return */
            }
            /* 按照低位在前，高位在后的顺序发送（LSB），先接收到的是低位数据，后接受到的数据依次左移到高位 */
            tmp_r |= 1 << i; /* set bit */
        }
        else /* check data 0 */
        {
            /* 如果是逻辑 "0"，检查逻辑 "0" 的低电平部分的时间是否满足要求*/
            if (a_check_frame(handle->decode[18 + i * 2 + 1].diff_us, IR_REMOTE_CHECK_DATA0_LOW) != 0) /* check data 0 */
            {
                data.address = 0x00;                     /* set address 0x00 */
                data.command = 0x00;                     /* set command 0x00 */
                data.status = IR_REMOTE_STATUS_ADDR_ERR; /* address error */
                if (handle->receive_callback != NULL)    /* check the receive callback */
                {
                    handle->receive_callback(&data); /* run the callback */
                }

                return; /* return */
            }
            /* 按照低位在前，高位在后的顺序发送（LSB），先接收到的是低位数据，后接受到的数据依次左移到高位 */
            tmp_r |= 0 << i; /* set bit */
        }
    }

    /* tmp_cmp 存储解析出的地址反码的反码 */
    tmp_cmp = ~tmp_r; /* get the check value */

    /* tmp_cmp 与 tmp 比较，校验地址码是否正确 */
    if (tmp != tmp_cmp) /* check the value */
    {
        data.address = 0x00;                     /* set address 0x00 */
        data.command = 0x00;                     /* set command 0x00 */
        data.status = IR_REMOTE_STATUS_ADDR_ERR; /* address error */
        if (handle->receive_callback != NULL)    /* check the receive callback */
        {
            handle->receive_callback(&data); /* run the callback */
        }

        return; /* return */
    }
    data.address = tmp; /* set the address */

    /* 临时存储解析出的命令码 */
    tmp = 0;                /* init 0 */
    for (i = 0; i < 8; i++) /* parse 8 bit */
    {
        if (a_check_frame(handle->decode[34 + i * 2 + 0].diff_us, IR_REMOTE_CHECK_DATA1_HIGH) != 0) /* check data high */
        {
            if (handle->receive_callback != NULL) /* check the receive callback */
            {
                data.command = 0x00;                    /* set command 0x00 */
                data.status = IR_REMOTE_STATUS_CMD_ERR; /* command error */
                handle->receive_callback(&data);        /* run the callback */
            }

            return; /* return */
        }
        if (handle->decode[34 + i * 2 + 1].diff_us > IR_REMOTE_CHECK_DATA_0_1_EDGE) /* check data0 and data1 */
        {
            if (a_check_frame(handle->decode[34 + i * 2 + 1].diff_us, IR_REMOTE_CHECK_DATA1_LOW) != 0) /* check data 1 */
            {
                data.command = 0x00;                    /* set command 0x00 */
                data.status = IR_REMOTE_STATUS_CMD_ERR; /* command error */
                if (handle->receive_callback != NULL)   /* check the receive callback */
                {
                    handle->receive_callback(&data); /* run the callback */
                }

                return; /* return */
            }
            tmp |= 1 << i; /* set bit */
        }
        else /* check data 0 */
        {
            if (a_check_frame(handle->decode[34 + i * 2 + 1].diff_us, IR_REMOTE_CHECK_DATA0_LOW) != 0) /* check data 0 */
            {
                data.command = 0x00;                    /* set command 0x00 */
                data.status = IR_REMOTE_STATUS_CMD_ERR; /* command error */
                if (handle->receive_callback != NULL)   /* check the receive callback */
                {
                    handle->receive_callback(&data); /* run the callback */
                }

                return; /* return */
            }
            tmp |= 0 << i; /* set bit */
        }
    }

    /* 临时存储解析出的命令码的反码 */
    tmp_r = 0;              /* init 0 */
    for (i = 0; i < 8; i++) /* parse 8 bit */
    {
        if (a_check_frame(handle->decode[50 + i * 2 + 0].diff_us, IR_REMOTE_CHECK_DATA1_HIGH) != 0) /* check data high */
        {
            if (handle->receive_callback != NULL) /* check the receive callback */
            {
                data.command = 0x00;                    /* set command 0x00 */
                data.status = IR_REMOTE_STATUS_CMD_ERR; /* command error */
                handle->receive_callback(&data);        /* run the callback */
            }

            return; /* return */
        }
        if (handle->decode[50 + i * 2 + 1].diff_us > IR_REMOTE_CHECK_DATA_0_1_EDGE) /* check data0 and data1 */
        {
            if (a_check_frame(handle->decode[50 + i * 2 + 1].diff_us, IR_REMOTE_CHECK_DATA1_LOW) != 0) /* check data 1 */
            {
                data.command = 0x00;                    /* set command 0x00 */
                data.status = IR_REMOTE_STATUS_CMD_ERR; /* command error */
                if (handle->receive_callback != NULL)   /* check the receive callback */
                {
                    handle->receive_callback(&data); /* run the callback */
                }

                return; /* return */
            }
            tmp_r |= 1 << i; /* set bit */
        }
        else /* check data 0 */
        {
            if (a_check_frame(handle->decode[50 + i * 2 + 1].diff_us, IR_REMOTE_CHECK_DATA0_LOW) != 0) /* check data 0 */
            {
                data.command = 0x00;                    /* set command 0x00 */
                data.status = IR_REMOTE_STATUS_CMD_ERR; /* command error */
                if (handle->receive_callback != NULL)   /* check the receive callback */
                {
                    handle->receive_callback(&data); /* run the callback */
                }

                return; /* return */
            }
            tmp_r |= 0 << i; /* set bit */
        }
    }

    /* tmp_cmp 存储解析出的命令反码的反码 */
    tmp_cmp = ~tmp_r;   /* get the check value */
    if (tmp != tmp_cmp) /* check the value */
    {
        data.command = 0x00;                    /* set command 0x00 */
        data.status = IR_REMOTE_STATUS_CMD_ERR; /* command error */
        if (handle->receive_callback != NULL)   /* check the receive callback */
        {
            handle->receive_callback(&data); /* run the callback */
        }

        return; /* return */
    }
    data.command = tmp; /* set the command */

    /* 检查停止位的高频信号部分的时间是否满足要求 */
    if (a_check_frame(handle->decode[66].diff_us, IR_REMOTE_CHECK_STOP) != 0) /* check stop frame */
    {
        if (handle->receive_callback != NULL) /* check the receive callback */
        {
            data.status = IR_REMOTE_STATUS_FRAME_INVALID; /* frame invalid */
            handle->receive_callback(&data);              /* run the callback */
        }

        return; /* return */
    }

    if (handle->receive_callback != NULL) /* check the receive callback */
    {
        data.status = IR_REMOTE_STATUS_OK; /* frame ok */
        handle->receive_callback(&data);   /* run the callback */
    }
    handle->last_code.address = data.address; /* save address */
    handle->last_code.command = data.command; /* save command */
    handle->last_code.status = data.status;   /* save status */
    handle->decode_len = 0;                   /* clear the buffer */
}

/**
 * @brief     irq handler
 * @param[in] *handle points to an ir_remote handle structure
 * @return    status code
 *            - 0 success
 *            - 1 run failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 *
 * 红外接收中断处理（服务）函数，负责处理红外信号的接收和解码
 *
 * 产生外部中断的引脚内部是上拉，在无操作的情况下红外接收器的内部电路在引脚处是高阻抗状态，并会将 38kHz 的高频信号转换成低电平
 * 这样红外接收器在收到第一个数据帧的起始位的 9ms 高频信号时内部电路导通将引脚拉低，MCU 读到引脚产生下降沿则会触发外部中断，执行如下的中断回调函数
 * 并在 9ms 高频信号后内部电路断开再次将引脚拉高变为高阻态，MCU 读到引脚产生上升沿则会再次触发外部中断，执行如下的中断回调函数
 * 如此循环直到接收到一帧数据
 *
 */
// uint8_t i = 0;
uint8_t ir_remote_irq_handler(ir_remote_handle_t *handle)
{
    uint8_t res;
    int32_t diff;
    ir_remote_time_t t;

    if (handle == NULL) /* check handle */
    {
        return 2; /* return error */
    }
    if (handle->inited != 1) /* check handle initialization */
    {
        return 3; /* return error */
    }

    /* 获取发生中断时的当前时间的时间戳 */
    res = handle->timestamp_read(&t); /* timestamp read */

    if (res != 0)                     /* check result */
    {
        handle->debug_print("ir_remote: timestamp read failed.\n"); /* timestamp read failed */

        return 1; /* return error */
    }

    /* 计算时间差，并重置解码器 */
    /* 计算当前时间戳 t 与上一次时间戳 last_time 的时间差 diff（单位：微秒） */
    /* 对于第一次中断，这个时间差 diff 是当前中断发生时读取到的时间戳与初始化时读取到的时间戳的差值，同理，之后都是两次中断之间时间戳的差值 */
    diff = (int64_t)(t.s - handle->last_time.s) * 1000000 + 
           (int64_t)(t.us - handle->last_time.us); /* now - last time */

    /* 每按下一次按键，红外遥控器的红外发射二极管会发射一帧数据 */
    /* diff 记录了两次中断，即这次脉冲开始的的时间戳和上次脉冲开始的时间戳之间的时间差，表示上次脉冲开始后到这个脉冲的总时长 */
    /* 一帧数据的发射时长为 67.5ms(67500μs) 假设我以迅雷不及掩耳之势连着按了两下，那么两帧数据之间的时间差值至少也有 67500μs */
    /* 对于重复帧，在发送完一帧数据后的 40ms(40000μs) 左右会连续发送 108ms(108000μs) 时间间隔的重复帧，以最长时间的重复帧为例 */
    /* 如果 diff 的值大于一个重复帧的时长，那说明红外发射管在发送完上次的一帧数据后就不再发送，再次发送就可以丢弃掉之前已经发送过的数据帧 */
    if (diff - (int64_t)200000L >= 0) /* if over 1s, force reset */
    {
        handle->decode_len = 0; /* reset the decode */
    }
    /* 超过缓冲区的最大长度 */
    if (handle->decode_len >= IR_REMOTE_DECODE_BUF_MAX_LEN - 1) /* check the max length */
    {
        handle->decode_len = 0; /* reset the decode */
    }

    /* 保存当前读取到的时间戳和更新解码索引长度 */
    handle->decode[handle->decode_len].t.s = t.s;   /* save s */
    handle->decode[handle->decode_len].t.us = t.us; /* save us */
    handle->decode_len++;                           /* length++ */
    handle->last_time.s = t.s;                      /* save last time */
    handle->last_time.us = t.us;                    /* save last time */

    /* 检查解码长度并解码 */
    /* 先尝试解码数据帧 */
    /* 一个完整的数据帧其脉冲序列的长度应该是 67，在收到数据帧的最后一个脉冲时，decode_len 为 68 */
    if (handle->decode_len >= 68) /* check the end length */
    {
        /* 检查该帧是否为数据帧，数据帧与重复帧的最大区别是，第二个脉冲的时长不同，数据帧是 4.5 ms 的低电平间隔 */
        diff = (int64_t)((int64_t)handle->decode[2].t.s -
                         (int64_t)handle->decode[1].t.s) * 1000000 + 
               (int64_t)((int64_t)handle->decode[2].t.us -
                         (int64_t)handle->decode[1].t.us);                 /* diff time */
        if (a_check_frame((uint16_t)diff, IR_REMOTE_CHECK_START_LOW) == 0) /* check the frame */
        {
            /* 满足数据帧，进行数据帧解码 */
            a_ir_remote_nec_decode(handle); /* try to decode */
        }
    }

    /* 一个完整的重复帧其脉冲序列的长度应该是 3，如果收到的该帧不是数据帧，则按收到重复帧的最后一个脉冲时，decode_len 为 4 */
    if (handle->decode_len == 4) /* check the end length */
    {
        /* 检查该帧是否为重复帧，数据帧与重复帧的最大区别是，第二个脉冲的时长不同，重复帧是 2.25 ms 的低电平间隔 */
        diff = (int64_t)((int64_t)handle->decode[2].t.s - 
                         (int64_t)handle->decode[1].t.s) * 1000000 +
               (int64_t)((int64_t)handle->decode[2].t.us -
                         (int64_t)handle->decode[1].t.us);              /* diff time */
        if (a_check_frame((uint16_t)diff, IR_REMOTE_CHECK_REPEAT) == 0) /* check the frame */
        {
            /* 满足重复帧，进行重复帧解码 */
            a_ir_remote_nec_repeat_decode(handle); /* try to decode */
        }
    }

    return 0; /* success return 0 */
}

/**
 * @brief     initialize the chip
 * @param[in] *handle points to an ir_remote handle structure
 * @return    status code
 *            - 0 success
 *            - 1 gpio initialization failed
 *            - 2 handle is NULL
 *            - 3 linked functions is NULL
 * @note      none
 */
uint8_t ir_remote_init(ir_remote_handle_t *handle)
{
    uint8_t res;
    ir_remote_time_t t;

    if (handle == NULL) /* check handle */
    {
        return 2; /* return error */
    }
    if (handle->debug_print == NULL) /* check debug_print */
    {
        return 3; /* return error */
    }
    if (handle->timestamp_read == NULL) /* check timestamp_read */
    {
        handle->debug_print("ir_remote: timestamp_read is null.\n"); /* timestamp_read is null */

        return 3; /* return error */
    }
    if (handle->delay_ms == NULL) /* check delay_ms */
    {
        handle->debug_print("ir_remote: delay_ms is null.\n"); /* delay_ms is null */

        return 3; /* return error */
    }
    if (handle->receive_callback == NULL) /* check receive_callback */
    {
        handle->debug_print("ir_remote: receive_callback is null.\n"); /* receive_callback is null */

        return 3; /* return error */
    }

    /* 读取初始化时的当前时间的时间戳 */
    res = handle->timestamp_read(&t); /* timestamp read */
    if (res != 0)                     /* check result */
    {
        handle->debug_print("ir_remote: timestamp read failed.\n"); /* timestamp read failed */

        return 1; /* return error */
    }

    handle->last_time.s = t.s;        /* save last time */
    handle->last_time.us = t.us;      /* save last time */
    handle->last_code.address = 0x00; /* init address 0 */
    handle->last_code.command = 0x00; /* init command 0 */
    handle->last_code.status = 0x00;  /* init status 0 */
    handle->decode_len = 0;           /* init 0 */
    handle->inited = 1;               /* flag inited */

    return 0; /* success return 0 */
}

/**
 * @brief     close the chip
 * @param[in] *handle points to an ir_remote handle structure
 * @return    status code
 *            - 0 success
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t ir_remote_deinit(ir_remote_handle_t *handle)
{
    if (handle == NULL) /* check handle */
    {
        return 2; /* return error */
    }
    if (handle->inited != 1) /* check handle initialization */
    {
        return 3; /* return error */
    }

    handle->inited = 0; /* flag close */

    return 0; /* success return 0 */
}

/**
 * @brief      get chip's information
 * @param[out] *info points to an ir_remote info structure
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 * @note       none
 */
uint8_t ir_remote_info(ir_remote_info_t *info)
{
    if (info == NULL) /* check handle */
    {
        return 2; /* return error */
    }

    memset(info, 0, sizeof(ir_remote_info_t));               /* initialize ir_remote info structure */
    strncpy(info->chip_name, CHIP_NAME, 32);                 /* copy chip name */
    strncpy(info->manufacturer_name, MANUFACTURER_NAME, 32); /* copy manufacturer name */
    strncpy(info->interface, "GPIO", 8);                     /* copy interface name */
    info->supply_voltage_min_v = SUPPLY_VOLTAGE_MIN;         /* set minimal supply voltage */
    info->supply_voltage_max_v = SUPPLY_VOLTAGE_MAX;         /* set maximum supply voltage */
    info->max_current_ma = MAX_CURRENT;                      /* set maximum current */
    info->temperature_max = TEMPERATURE_MAX;                 /* set minimal temperature */
    info->temperature_min = TEMPERATURE_MIN;                 /* set maximum temperature */
    info->driver_version = DRIVER_VERSION;                   /* set driver version */

    return 0; /* success return 0 */
}
