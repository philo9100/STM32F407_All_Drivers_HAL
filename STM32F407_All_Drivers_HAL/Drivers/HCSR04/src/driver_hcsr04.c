#include "driver_hcsr04.h"

/**
 * @brief chip information definition
 */
#define CHIP_NAME                 "JieShenna HCSR04"        /**< chip name */
#define MANUFACTURER_NAME         "JieShenna"               /**< manufacturer name */
#define SUPPLY_VOLTAGE_MIN        4.8f                      /**< chip min supply voltage */
#define SUPPLY_VOLTAGE_MAX        5.0f                      /**< chip max supply voltage */
#define MAX_CURRENT               15.0f                     /**< chip max current */
#define TEMPERATURE_MIN           -40.0f                    /**< chip min operating temperature */
#define TEMPERATURE_MAX           85.0f                     /**< chip max operating temperature */
#define DRIVER_VERSION            2000                      /**< driver version */

/**
 * @brief     initialize the chip
 * @param[in] *handle points to an hcsr04 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 trig or echo init failed
 *            - 2 handle is NULL
 *            - 3 linked functions is NULL
 * @note      none
 */
uint8_t hcsr04_init(hcsr04_handle_t *handle)
{
    if (handle == NULL)                                                  /* check handle */
    {
        return 2;                                                        /* return error */
    }
    if (handle->debug_print == NULL)                                     /* check debug_print */
    {
        return 3;                                                        /* return error */
    }
    if (handle->trig_init == NULL)                                       /* check trig_init */
    {
        handle->debug_print("hcsr04: trig_init is null.\n");             /* trig_init is null */
       
        return 3;                                                        /* return error */
    }
    if (handle->trig_deinit == NULL)                                     /* check trig_deinit */
    {
        handle->debug_print("hcsr04: trig_deinit is null.\n");           /* trig_deinit is null */
       
        return 3;                                                        /* return error */
    }
    if (handle->trig_write == NULL)                                      /* check trig_write */
    {
        handle->debug_print("hcsr04: trig_write is null.\n");            /* trig_write is null */
       
        return 3;                                                        /* return error */
    }
    if (handle->echo_init == NULL)                                       /* check echo_init */
    {
        handle->debug_print("hcsr04: echo_init is null.\n");             /* echo_init is null */
       
        return 3;                                                        /* return error */
    }
    if (handle->echo_deinit == NULL)                                     /* check echo_deinit */
    {
        handle->debug_print("hcsr04: echo_deinit is null.\n");           /* echo_deinit is null */
       
        return 3;                                                        /* return error */
    }
    if (handle->echo_read == NULL)                                       /* check echo_read */
    {
        handle->debug_print("hcsr04: echo_read is null.\n");             /* echo_read is null */
       
        return 3;                                                        /* return error */
    }
    if (handle->delay_us == NULL)                                        /* check delay_us */
    {
        handle->debug_print("hcsr04: delay_us is null.\n");              /* delay_us is null */
       
        return 3;                                                        /* return error */
    }
    if (handle->delay_ms == NULL)                                        /* check delay_ms */
    {
        handle->debug_print("hcsr04: delay_ms is null.\n");              /* delay_ms is null */
       
        return 3;                                                        /* return error */
    }
    if (handle->timestamp_read == NULL)                                  /* check timestamp_read */
    {
        handle->debug_print("hcsr04: timestamp_read is null.\n");        /* timestamp_read is null */
       
        return 3;                                                        /* return error */
    }
    
    if (handle->trig_init() != 0)                                        /* initialize trig */
    {
        handle->debug_print("hcsr04: trig init failed.\n");              /* trig init failed */
       
        return 1;                                                        /* return error */
    }
    if (handle->echo_init() != 0)                                        /* initialize echo */
    {
        handle->debug_print("hcsr04: echo failed.\n");                   /* return error */
        (void)handle->trig_deinit();                                     /* deinit trig */
        
        return 1;                                                        /* return error */
    }
    handle->inited = 1;                                                  /* flag finish initialization */

    return 0;                                                            /* success return 0 */
}

/**
 * @brief     close the chip
 * @param[in] *handle points to an hcsr04 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 trig or echo deinit failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t hcsr04_deinit(hcsr04_handle_t *handle)
{
    if (handle == NULL)                                              /* check handle */
    {
        return 2;                                                    /* return error */
    }
    if (handle->inited != 1)                                         /* check handle initialization */
    {
        return 3;                                                    /* return error */
    }
    
    if (handle->echo_deinit() != 0)                                  /* echo deinit */
    {
        handle->debug_print("hcsr04: echo deinit failed.\n");        /* echo deinit failed */
        
        return 1;                                                    /* return error */
    }   
    if (handle->trig_deinit() != 0)                                  /* trig deinit */
    {
        handle->debug_print("hcsr04: trig deinit failed.\n");        /* trig deinit failed */
        
        return 1;                                                    /* return error */
    } 
    handle->inited = 0;                                              /* flag close */
    
    return 0;                                                        /* success return 0 */
}

/**
 * @brief      read the distance
 * @param[in]  *handle points to an hcsr04 handle structure
 * @param[out] *time_us points to a us buffer
 * @param[out] *m points to a distance buffer
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t hcsr04_read(hcsr04_handle_t *handle, uint32_t *time_us, float *m)
{
    uint8_t res, value;
    hcsr04_time_t time_start;
    hcsr04_time_t time_stop;
    uint32_t timeout;
    uint8_t retry = HCSR04_READ_RETRY_TIMES;
    
    if (handle == NULL)                                                               /* check handle */
    {
        return 2;                                                                     /* return error */
    }
    if (handle->inited != 1)                                                          /* check handle initialization */
    {
        return 3;                                                                     /* return error */
    }
    
    while (1)                                                                         /* loop */
    {
        /* 向 TRIG 引脚写入高电平，通知超声波模块启动发射超声波信号 */
        res = handle->trig_write(1);                                                  /* write trig 1 */
        if (res != 0)                                                                 /* check result */
        {
            handle->debug_print("hcsr04: trig write failed.\n");                      /* trig write failed */
           
            return 1;                                                                 /* return error */
        }
        /* 给引脚写入最少 10us 的高电平 */
        handle->delay_us(20);                                                         /* delay 20 us */
        
        /* 结束 TRIG 信号 */
        res = handle->trig_write(0);                                                  /* write trig 0 */
        if (res != 0)                                                                 /* check result */
        {
            handle->debug_print("hcsr04: trig write failed.\n");                      /* trig write failed */
           
            return 1;                                                                 /* return error */
        }

        /* 模块自动发出 8 个 40Khz 的超声波，超声波遇到障碍物后反射回来，模块接收返回来的超声波。 */
        /* 模块接收到反射回来的超声波后，Echo 引脚输出一个与检测距离成比例的高电平。我们根据测出的高电平的时长即可得到距离数据 */

        /* 初始化 ECHO 的信号值 */
        value = 0;                                                                    /* reset value */
        /* 初始化读取 ECHO信号的超时时间为 5s */
        timeout = 1000 * 5000;                                                        /* set timeout */
        while (value == 0)                                                            /* wait 5 s */
        {
            /* 模块接收到反射回来的超声波后，Echo引脚输出一个与检测距离成比例的高电平。 */
            /* 这里循环读取 Echo 引脚的状态，在未超时的情况下直到遇到高电平结束 */
            res = handle->echo_read((uint8_t *)&value);                               /* read echo data */
            if (res != 0)                                                             /* check result */
            {
                handle->debug_print("hcsr04: echo read failed.\n");                   /* echo read failed */
               
                return 1;                                                             /* return error */
            }

            handle->delay_us(1);                                                      /* delay 1 us */
            timeout--;                                                                /* timeout-- */
            
            if (timeout == 0)                                                         /* if timeout */
            {
                handle->debug_print("hcsr04: no response.\n");                        /* no response */
                
                return 1;                                                             /* return error */
            }
        }

        /* 读到 Echo 引脚的高电平状态后，记录当前时间戳 */
        res = handle->timestamp_read((hcsr04_time_t *)&time_start);                   /* read timestamp */
        if (res != 0)                                                                 /* check result */
        {
            handle->debug_print("hcsr04: read timestamp failed.\n");                  /* read timestamp failed */
           
            return 1;                                                                 /* return error */
        }

        /* 初始化 ECHO 的信号值 */
        value = 1;                                                                    /* reset value */
        timeout = 1000 * 5000;                                                        /* wait 5 s */

        /* 等待 ECHO 信号变为低电平 */
        while (value != 0)                                                            /* check value */
        {   
            /* 等待 ECHO 信号恢复为低电平，代表超声波信号已接收完成。 */
            res = handle->echo_read((uint8_t *)&value);                               /* read echo data */
            if (res != 0)                                                             /* check result */
            {
                handle->debug_print("hcsr04: echo read failed.\n");                   /* echo read failed */
               
                return 1;                                                             /* return error */
            }
            handle->delay_us(1);                                                      /* delay 1 us */
            timeout--;                                                                /* timeout-- */
            if (timeout == 0)                                                         /* if timeout */
            {
                handle->debug_print("hcsr04: no response.\n");                        /* no response */
               
                return 1;                                                             /* return error */
            }
        }

        /* 读到 Echo 引脚的低电平状态后，记录当前时间戳 */
        res = handle->timestamp_read((hcsr04_time_t *)&time_stop);                    /* read timestamp */
        if (res != 0)                                                                 /* check result */
        {
            handle->debug_print("hcsr04: read timestamp failed.\n");                  /* read timestamp failed */
           
            return 1;                                                                 /* return error */
        }
        if (time_stop.millisecond < time_start.millisecond)                           /* check timestamp */
        {
            handle->debug_print("hcsr04: millisecond timestamp invalid.\n");          /* millisecond timestamp is invalid */
           
            return 1;                                                                 /* return error */
        }

        /* 计算高电平的时长 */
        *time_us = (uint32_t)((time_stop.millisecond - time_start.millisecond) * 1000
                   +(int32_t)(time_stop.microsecond - time_start.microsecond));       /* get time */
        if ((*time_us) > 150 * 1000)                                                  /* check time */
        {
            if (retry != 0)                                                           /* check remain retry times */
            {
                retry--;                                                              /* retry times-- */
                handle->delay_ms(150 + rand()%100);                                   /* delay rand time */
            }
            else
            {
                handle->debug_print("hcsr04: no remain retry times.\n");              /* no remain retry times */
                
                return 1;                                                             /* return error */
            }
        }
        else
        {
            break;                                                                    /* successful */
        }
    }

    /* 根据时间差计算距离 */
    *m = 340.0f / 2.0f * (float)(*time_us) / 1000000.0f;                              /* calculate distance */

    return 0;                                                                         /* success return 0 */
}

/**
 * @brief      get chip's information
 * @param[out] *info points to an hcsr04 info structure
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 * @note       none
 */
uint8_t hcsr04_info(hcsr04_info_t *info)
{
    if (info == NULL)                                               /* check handle */
    {
        return 2;                                                   /* return error */
    }
    
    memset(info, 0, sizeof(hcsr04_info_t));                         /* initialize hcsr04 info structure */
    strncpy(info->chip_name, CHIP_NAME, 32);                        /* copy chip name */
    strncpy(info->manufacturer_name, MANUFACTURER_NAME, 32);        /* copy manufacturer name */
    strncpy(info->interface, "GPIO", 8);                            /* copy interface name */
    info->supply_voltage_min_v = SUPPLY_VOLTAGE_MIN;                /* set minimal supply voltage */
    info->supply_voltage_max_v = SUPPLY_VOLTAGE_MAX;                /* set maximum supply voltage */
    info->max_current_ma = MAX_CURRENT;                             /* set maximum current */
    info->temperature_max = TEMPERATURE_MAX;                        /* set minimal temperature */
    info->temperature_min = TEMPERATURE_MIN;                        /* set maximum temperature */
    info->driver_version = DRIVER_VERSION;                          /* set driver version */
    
    return 0;                                                       /* success return 0 */
}
