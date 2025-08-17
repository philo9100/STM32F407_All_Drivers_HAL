#include "driver_w25q64.h"

/**
 * @brief chip information definition
 */
#define CHIP_NAME                 "Winbond W25QXX"        /**< chip name */
#define MANUFACTURER_NAME         "Winbond"               /**< manufacturer name */
#define SUPPLY_VOLTAGE_MIN        2.7f                    /**< chip min supply voltage */
#define SUPPLY_VOLTAGE_MAX        3.6f                    /**< chip max supply voltage */
#define MAX_CURRENT               25.0f                   /**< chip max current */
#define TEMPERATURE_MIN           -40.0f                  /**< chip min operating temperature */
#define TEMPERATURE_MAX           85.0f                   /**< chip max operating temperature */
#define DRIVER_VERSION            1000                    /**< driver version */

/**
 * @brief chip command definition
 */
#define W25QXX_COMMAND_WRITE_ENABLE                      0x06        /**< write enable */
#define W25QXX_COMMAND_VOLATILE_SR_WRITE_ENABLE          0x50        /**< sr write enable */
#define W25QXX_COMMAND_WRITE_DISABLE                     0x04        /**< write disable */
#define W25QXX_COMMAND_READ_STATUS_REG1                  0x05        /**< read status register-1 */
#define W25QXX_COMMAND_READ_STATUS_REG2                  0x35        /**< read status register-2 */
#define W25QXX_COMMAND_READ_STATUS_REG3                  0x15        /**< read status register-3 */
#define W25QXX_COMMAND_WRITE_STATUS_REG1                 0x01        /**< write status register-1 */
#define W25QXX_COMMAND_WRITE_STATUS_REG2                 0x31        /**< write status register-2 */
#define W25QXX_COMMAND_WRITE_STATUS_REG3                 0x11        /**< write status register-3 */
#define W25QXX_COMMAND_CHIP_ERASE                        0xC7        /**< chip erase */
#define W25QXX_COMMAND_ERASE_PROGRAM_SUSPEND             0x75        /**< erase suspend */
#define W25QXX_COMMAND_ERASE_PROGRAM_RESUME              0x7A        /**< erase resume */
#define W25QXX_COMMAND_POWER_DOWN                        0xB9        /**< power down */
#define W25QXX_COMMAND_RELEASE_POWER_DOWN                0xAB        /**< release power down */
#define W25QXX_COMMAND_READ_MANUFACTURER                 0x90        /**< manufacturer */
#define W25QXX_COMMAND_JEDEC_ID                          0x9F        /**< jedec id */
#define W25QXX_COMMAND_GLOBAL_BLOCK_SECTOR_LOCK          0x7E        /**< global block lock */
#define W25QXX_COMMAND_GLOBAL_BLOCK_SECTOR_UNLOCK        0x98        /**< global block unlock */
#define W25QXX_COMMAND_ENTER_QSPI_MODE                   0x38        /**< enter spi mode */
#define W25QXX_COMMAND_ENABLE_RESET                      0x66        /**< enable reset */
#define W25QXX_COMMAND_RESET_DEVICE                      0x99        /**< reset device */
#define W25QXX_COMMAND_READ_UNIQUE_ID                    0x4B        /**< read unique id */
#define W25QXX_COMMAND_PAGE_PROGRAM                      0x02        /**< page program */
#define W25QXX_COMMAND_QUAD_PAGE_PROGRAM                 0x32        /**< quad page program */
#define W25QXX_COMMAND_SECTOR_ERASE_4K                   0x20        /**< sector erase */
#define W25QXX_COMMAND_BLOCK_ERASE_32K                   0x52        /**< block erase */
#define W25QXX_COMMAND_BLOCK_ERASE_64K                   0xD8        /**< block erase */
#define W25QXX_COMMAND_READ_DATA                         0x03        /**< read data */
#define W25QXX_COMMAND_FAST_READ                         0x0B        /**< fast read */
#define W25QXX_COMMAND_FAST_READ_DUAL_OUTPUT             0x3B        /**< fast read dual output */
#define W25QXX_COMMAND_FAST_READ_QUAD_OUTPUT             0x6B        /**< fast read quad output */
#define W25QXX_COMMAND_READ_SFDP_REGISTER                0x5A        /**< read SFDP register */
#define W25QXX_COMMAND_ERASE_SECURITY_REGISTER           0x44        /**< erase security register */
#define W25QXX_COMMAND_PROGRAM_SECURITY_REGISTER         0x42        /**< program security register */
#define W25QXX_COMMAND_READ_SECURITY_REGISTER            0x48        /**< read security register */
#define W25QXX_COMMAND_INDIVIDUAL_BLOCK_LOCK             0x36        /**< individual block lock */
#define W25QXX_COMMAND_INDIVIDUAL_BLOCK_UNLOCK           0x39        /**< individual block unlock */
#define W25QXX_COMMAND_READ_BLOCK_LOCK                   0x3D        /**< read block lock */
#define W25QXX_COMMAND_FAST_READ_DUAL_IO                 0xBB        /**< fast read dual I/O */
#define W25QXX_COMMAND_DEVICE_ID_DUAL_IO                 0x92        /**< device id dual I/O */
#define W25QXX_COMMAND_SET_BURST_WITH_WRAP               0x77        /**< set burst with wrap */
#define W25QXX_COMMAND_FAST_READ_QUAD_IO                 0xEB        /**< fast read quad I/O */
#define W25QXX_COMMAND_WORD_READ_QUAD_IO                 0xE7        /**< word read quad I/O */
#define W25QXX_COMMAND_OCTAL_WORD_READ_QUAD_IO           0xE3        /**< octal word read quad I/O */
#define W25QXX_COMMAND_DEVICE_ID_QUAD_IO                 0x94        /**< device id quad I/O */

/**
 * @brief      spi interface write read bytes
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[in]  *in_buf points to an input buffer
 * @param[in]  in_len is the input length
 * @param[out] *out_buf points to an output buffer
 * @param[in]  out_len is the output length
 * @return     status code
 *             - 0 success
 *             - 1 write read failed
 * @note       none
 */
static uint8_t a_w25q64_spi_write_read(w25q64_handle_t *handle, uint8_t *in_buf, uint32_t in_len, uint8_t *out_buf, uint32_t out_len)
{
    if (handle->spi_qspi_write_read(0x00, 0x00, 0x00000000, 0x00, 0x00,                /* write read data */
                                    0x00000000, 0x00, 0x00, 
                                    0x00, in_buf, in_len, out_buf, out_len, 1) != 0)
    {
        return 1;                                                                      /* return error */
    }
    else
    {
        return 0;                                                                      /* success return 0 */
    }
}

/**
 * @brief      qspi interface write and read bytes
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[in]  instruction is the sent instruction
 * @param[in]  instruction_line is the instruction phy lines
 * @param[in]  address is the register address
 * @param[in]  address_line is the address phy lines
 * @param[in]  address_len is the address length
 * @param[in]  alternate is the register address
 * @param[in]  alternate_line is the alternate phy lines
 * @param[in]  alternate_len is the alternate length
 * @param[in]  dummy is the dummy cycle
 * @param[in]  *in_buf points to an input buffer
 * @param[in]  in_len is the input length
 * @param[out] *out_buf points to an output buffer
 * @param[in]  out_len is the output length
 * @param[in]  data_line is the data phy lines
 * @return     status code
 *             - 0 success
 *             - 1 write read failed
 * @note       none
 * 
 *             Dual spi mode 是一种增强的 spi 模式，它使用两条数据线（DI/DO）同时进行数据传输。
 *             这种模式相较于标准 spi 模式（仅使用 MOSI 和 MISO）极大地提高了数据吞吐量。
 * 
 *             Dual spi mode 的特点如下：
 *             1. 双线数据传输：使用两条数据线（IO0 和 IO1）实现双向并行通信。既可以进行双向通信（读和写），也可以仅用于加速度读取操作。
 *             2. 指令阶段：指令（如读取或写入操作）仍然通过单线（DI）传输。一些情况下，指令可能会进入 Dual 模式，在两根数据线上传输。
 *             3. 地址和数据阶段：地址和数据部分通过两条数据线同时传输，每条线传输 1 位。数据吞吐量是单线模式的两倍。
 *             4. 速度提升：数据读取速度显著提升，尤其是在连续读取大量数据时。数据速率可以达到单线 SPI 的两倍（在相同的时钟频率下）。
 * 
 *             Dual spi mode 的工作机制：
 *             1. 通信前准备：配置 spi 控制器进入 Dual 模式（例如，通过设置寄存器或者发送指令）
 *             2. 指令阶段：主机（MCU）通过标准 spi 通信发送读取指令。指令一般通过单线（IO0，也称 DI 或 MOSI）发送，例如 0x3B 或其他 Dual SPI 读取命令。
 *             3. 地址阶段：如果需要读取特定地址，地址信息可能通过单线或两条线传输，具体取决于设备协议。在 Dual 模式下，地址的传输可以加速。例如，原本 24 位地址在单线模式下需要 24 个时钟周期，而在 Dual 模式下仅需 12 个时钟周期。
 *             4. 空周期（Dummy Cycles）：某些设备在指令和数据阶段之间需要一段空闲时钟周期。空周期的数量取决于设备的时序要求。 
 *             5. 数据阶段：数据通过 IO0 和 IO1 两条数据线同时传输。假设一字节的数据为 10101010，在 Dual 模式下：IO0（线 1）传输：1，1，1，1。IO1（线 2）传输：0，0，0，0。每个时钟周期传输两位数据。
 * 
 *             Quad spi mode 的工作机制：
 *             1.指令阶段：指令传输，通过 IO0 发送指令字节，通常为 1 个字节。根据设备的配置，指令极端可以采用单线模式（IO0），也可以采用四线模式（IO0-IO3）并行传输。
 *             2.地址阶段：地址传输，目标地址通过 IO0-IO3 四条数据线同时传输，例如地址为 24 为，单线模式需要传输 24 个时钟周期，而四线模式只需要传输 6 个时钟周期。
 *             3.空周期（dummy cycle）：某些设备需要等待一段时间才能输出数据。这段时间有dummy cycle填充，主机仍会发送时钟信号，但从机不会返回有效数据。
 *             4.数据阶段：数据传输，数据通过 IO0-IO3 四条数据线同时传输。每个时钟周期传输四位数据。
 */
static uint8_t a_w25q64_qspi_write_read(w25q64_handle_t *handle, uint8_t instruction, uint8_t instruction_line,
                                        uint32_t address, uint8_t address_line, uint8_t address_len,
                                        uint32_t alternate, uint8_t alternate_line, uint8_t alternate_len,
                                        uint8_t dummy, uint8_t *in_buf, uint32_t in_len,
                                        uint8_t *out_buf, uint32_t out_len, uint8_t data_line)
{
    if (handle->spi_qspi_write_read(instruction, instruction_line, address, address_line, address_len,        /* write read data */
                                    alternate, alternate_line, alternate_len, 
                                    dummy, in_buf, in_len, out_buf, out_len, data_line) != 0)
    {
        return 1;                                                                                             /* return error */
    }
    else
    {
        return 0;                                                                                             /* success return 0 */
    }
}

/**
 * @brief     enable or disable the dual quad spi
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] enable is a bool value
 * @return    status code
 *            - 0 success
 *            - 2 handle is NULL
 * @note      none
 */
uint8_t w25q64_set_dual_quad_spi(w25q64_handle_t *handle, w25q64_bool_t enable)
{
    if (handle == NULL)                                    /* check handle */
    {
        return 2;                                          /* return error */
    }

    handle->dual_quad_spi_enable = (uint8_t)enable;        /* set enable */
    
    return 0;                                              /* success return 0 */
}

/**
 * @brief      get the dual quad spi status
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[out] enable points to a bool value buffer
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 * @note       none
 */
uint8_t w25q64_get_dual_quad_spi(w25q64_handle_t *handle, w25q64_bool_t *enable)
{
    if (handle == NULL)                                             /* check handle */
    {
        return 2;                                                   /* return error */
    }

    *enable = (w25q64_bool_t)(handle->dual_quad_spi_enable);        /* get enable */
    
    return 0;                                                       /* success return 0 */
}

/**
 * @brief     set the chip type
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] type is the chip type
 * @return    status code
 *            - 0 success
 *            - 2 handle is NULL
 * @note      none
 */
uint8_t w25q64_set_type(w25q64_handle_t *handle, w25q64_type_t type)
{
    if (handle == NULL)                  /* check handle */
    {
        return 2;                        /* return error */
    }

    handle->type = (uint16_t)type;       /* set type */
    
    return 0;                            /* success return 0 */
}

/**
 * @brief      get the chip type
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[out] *type points to a chip type buffer
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 * @note       none
 */
uint8_t w25q64_get_type(w25q64_handle_t *handle, w25q64_type_t *type)
{
    if (handle == NULL)                           /* check handle */
    {
        return 2;                                 /* return error */
    }

    *type = (w25q64_type_t)(handle->type);        /* get type */
    
    return 0;                                     /* success return 0 */
}

/**
 * @brief     set the chip interface
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] interface is the chip interface
 * @return    status code
 *            - 0 success
 *            - 2 handle is NULL
 * @note      none
 */
uint8_t w25q64_set_interface(w25q64_handle_t *handle, w25q64_interface_t interface)
{
    if (handle == NULL)                           /* check handle */
    {
        return 2;                                 /* return error */
    }

    handle->spi_qspi = (uint8_t)interface;        /* set interface */
    
    return 0;                                     /* success return 0 */
}

/**
 * @brief      get the chip interface
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[out] *interface points to a chip interface buffer
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 * @note       none
 */
uint8_t w25q64_get_interface(w25q64_handle_t *handle, w25q64_interface_t *interface)
{
    if (handle == NULL)                                         /* check handle */
    {
        return 2;                                               /* return error */
    }

    *interface = (w25q64_interface_t)(handle->spi_qspi);        /* get interface */
    
    return 0;                                                   /* success return 0 */
}

/**
 * @brief     set the chip address mode
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] mode is the address mode
 * @return    status code
 *             - 0 success
 *             - 1 set address mode failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 current type can't use this function
 * @note      none
 */
uint8_t w25q64_set_address_mode(w25q64_handle_t *handle, w25q64_address_mode_t mode)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                               /* check handle */
    {
        return 2;                                                                     /* return error */
    }   
    if (handle->inited != 1)                                                          /* check handle initialization */
    {
        return 3;                                                                     /* return error */
    }
    if (handle->type < W25Q256)                                                       /* check type */
    {
        handle->debug_print("w25q64: current type can't use this function.\n");       /* current type can't use this function */
       
        return 4;                                                                     /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                     /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                        /* enable dual quad spi */
        {
            if (mode == W25QXX_ADDRESS_MODE_3_BYTE)                                   /* address 3 mode byte */
            {
                buf[0] = 0xE9;                                                        /* 3 byte mode */
            }
            else                                                                      /* address 4 mode byte */
            {
                buf[0] = 0xB7;                                                        /* 4 byte mode */
            }
            res = a_w25q64_qspi_write_read(handle, buf[0], 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                         /* qspi write read */
            if (res != 0)                                                             /* check result */
            {
                handle->debug_print("w25q64: set address mode failed.\n");            /* set address mode failed */
               
                return 1;                                                             /* return error */
            }
        }
        else                                                                          /* single spi */
        {
            if (mode == W25QXX_ADDRESS_MODE_3_BYTE)                                   /* address 3 mode byte */
            {
                buf[0] = 0xE9;                                                        /* 3 byte mode */
            }
            else                                                                      /* address 4 mode byte */
            {
                buf[0] = 0xB7;                                                        /* 4 byte mode */
            }
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);        /* spi write read */
            if (res != 0)                                                             /* check result */
            {
                handle->debug_print("w25q64: set address mode failed.\n");            /* set address mode failed */
               
                return 1;                                                             /* return error */
            }
        }
    }
    else                                                                              /* qspi interface */
    {
        if (mode == W25QXX_ADDRESS_MODE_3_BYTE)                                       /* address 3 mode byte */
        {
            buf[0] = 0xE9;                                                            /* 3 byte mode */
        }
        else                                                                          /* address 4 mode byte */
        {
            buf[0] = 0xB7;                                                            /* 4 byte mode */
        }
        res = a_w25q64_qspi_write_read(handle, buf[0], 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                             /* qspi write read */
        if (res != 0)                                                                 /* check result */
        {
            handle->debug_print("w25q64: set address mode failed.\n");                /* set address mode failed */
           
            return 1;                                                                 /* return error */
        }
    }
    
    handle->address_mode = (uint8_t)mode;                                             /* set address mode */
    
    return 0;                                                                         /* success return 0 */
}

/**
 * @brief      get the chip address mode
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[out] *mode points to an address mode buffer
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t w25q64_get_address_mode(w25q64_handle_t *handle, w25q64_address_mode_t *mode)
{
    if (handle == NULL)                                          /* check handle */
    {
        return 2;                                                /* return error */
    }   
    if (handle->inited != 1)                                     /* check handle initialization */
    {
        return 3;                                                /* return error */
    }

    *mode = (w25q64_address_mode_t)(handle->address_mode);       /* get address mode */
    
    return 0;                                                    /* success return 0 */
}

/**
 * @brief     enable writing
 * @param[in] *handle points to a w25q64 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 enable write failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 * 
 *            写使能指令将状态寄存器中的写使能锁存器 (WEL) 位设置为 1。
 *            必须在每次页编程、四页编程、扇区擦除、块擦除、芯片擦除之前设置 WEL 位。
 *            写入状态寄存器和擦除/编程安全寄存器指令。
 *            通过将 /CS 驱动为低电平，在 CLK 上升沿将指令代码“06h”移入数据输入 (DI) 引脚，然后将 /CS 驱动为高电平来输入写使能指令。
 */
uint8_t w25q64_enable_write(w25q64_handle_t *handle)
{
    /* result variable to store the operation result */
    uint8_t res;
    /* buffer to store the write enable command */
    uint8_t buf[1];
    
    if (handle == NULL)                                                               /* check handle */
    {
        return 2;                                                                     /* return error */
    }   
    if (handle->inited != 1)                                                          /* check handle initialization */
    {
        return 3;                                                                     /* return error */
    }
    
    /* check if the interface is spi */
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                     /* spi interface */
    {
        /* check if Dual spi mode is enabled */
        /* Dual spi also uses the DI/DO pins of standard SPI, except that data is written on the rising edge of the clock and read out on the falling edge. */
        if (handle->dual_quad_spi_enable != 0)                                        /* enable dual quad spi */
        {
            /* perform dual spi write-read operation to send the write enable command */
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                         /* qspi write read */
            if (res != 0)                                                             /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                /* write enable failed */
               
                return 1;                                                             /* return error */
            }
        }
        else                                                                          /* single spi */
        {
            /* use standard spi */
            buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                     /* write enable command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);        /* spi write read */
            if (res != 0)                                                             /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                /* write enable failed */
               
                return 1;                                                             /* return error */
            }
        }
    }
    else                                                                              /* qspi interface */
    {
        /* perform Quad spi write-read operation to send the write enable command */
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                             /* qspi write read */
        if (res != 0)                                                                 /* check result */
        {
            handle->debug_print("w25q64: write enable failed.\n");                    /* write enable failed */
           
            return 1;                                                                 /* return error */
        }
    }
    
    return 0;                                                                         /* success return 0 */
}

/**
 * @brief     enable volatile sr writing
 * @param[in] *handle points to a w25q64 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 enable volatile sr write failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 * 
 *            易失性状态寄存器的写入使能（50h） 
 *            要将易失性值写入状态寄存器位，必须在写入状态寄存器 (01h) 指令之前发出易失性状态寄存器写入使能 (50h) 指令。
 *            易失性状态寄存器的写使能指令（图6）不会设置写使能锁存器（WEL）位，仅对改变易失性状态寄存器位值的写状态寄存器指令有效。
 */
uint8_t w25q64_enable_volatile_sr_write(w25q64_handle_t *handle)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                                      /* check handle */
    {
        return 2;                                                                            /* return error */
    }   
    if (handle->inited != 1)                                                                 /* check handle initialization */
    {
        return 3;                                                                            /* return error */
    }

    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                            /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                               /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, 
                                           W25QXX_COMMAND_VOLATILE_SR_WRITE_ENABLE, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                /* qspi write read */
            if (res != 0)                                                                    /* check result */
            {
                handle->debug_print("w25q64: sr write enable failed.\n");                    /* sr write enable failed */
               
                return 1;                                                                    /* return error */
            }
        }
        else                                                                                 /* single spi */
        {
            buf[0] = W25QXX_COMMAND_VOLATILE_SR_WRITE_ENABLE;                                /* sr write enable command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);               /* spi write read */
            if (res != 0)                                                                    /* check result */
            {
                handle->debug_print("w25q64: sr write enable failed.\n");                    /* sr write enable failed */
               
                return 1;                                                                    /* return error */
            }
        }
    }
    else                                                                                     /* qspi interface */
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_VOLATILE_SR_WRITE_ENABLE, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                                    /* qspi write read */
        if (res != 0)                                                                        /* check result */
        {
            handle->debug_print("w25q64: sr write enable failed.\n");                        /* sr write enable failed */
           
            return 1;                                                                        /* return error */
        }
    }
    
    return 0;                                                                                /* success return 0 */
}

/**
 * @brief     disable writing
 * @param[in] *handle points to a w25q64 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 disable write failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 * 
 *            写禁用指令将状态寄存器中的写使能锁存器 (WEL) 位重置为 0。
 *            通过将 /CS 驱动为低电平，将指令代码“04h”移入 DI 引脚，然后输入写禁用指令。
 *            驾驶/CS 高。请注意，WEL 位在上电后以及写状态寄存器、擦除/编程安全寄存器、页编程、四页编程、扇区擦除、块擦除、芯片擦除和复位指令完成时自动复位。
 */
uint8_t w25q64_disable_write(w25q64_handle_t *handle)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                               /* check handle */
    {
        return 2;                                                                     /* return error */
    }   
    if (handle->inited != 1)                                                          /* check handle initialization */
    {
        return 3;                                                                     /* return error */
    }

    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                     /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                        /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_DISABLE, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                         /* qspi write read */
            if (res != 0)                                                             /* check result */
            {
                handle->debug_print("w25q64: write disable failed.\n");               /* write disable failed */
               
                return 1;                                                             /* return error */
            }
        }
        else                                                                          /* single spi */
        {
            buf[0] = W25QXX_COMMAND_WRITE_DISABLE;                                    /* write disable command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);        /* spi qspi write read */
            if (res != 0)                                                             /* check result */
            {
                handle->debug_print("w25q64: write disable failed.\n");               /* write disable failed */
               
                return 1;                                                             /* return error */
            }
        }
    }
    else                                                                              /* qspi interface */
    {
        /* 第一个时钟周期 IO0-IO3 并行发送0000 第二个时钟周期 IO0-IO3 并行发送0010 即发送了0000 0100*/
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_DISABLE, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                             /* qspi write read */
        if (res != 0)                                                                 /* check result */
        {
            handle->debug_print("w25q64: write disable failed.\n");                   /* write disable failed */
           
            return 1;                                                                 /* return error */
        }
    }
    
    return 0;                                                                         /* success return 0 */
}

/**
 * @brief      get the status 1
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[out] *status points to a status buffer
 * @return     status code
 *             - 0 success
 *             - 1 get status 1 failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 *
 *             读取状态寄存器 1 (05h) 和读取状态寄存器 2 (35h) 读取状态寄存器指令允许读取 8 位状态寄存器。
 *             通过将 /CS 驱动为低电平并在 CLK 上升沿将状态寄存器 1 的指令代码“05h”或状态寄存器 2 的“35h”移入 DI 引脚来输入指令。
 *             然后，状态寄存器位在 CLK 下降沿从 DO 引脚移出，最高有效位 (MSB) 首先移出，如图 8 见手册。
 *             状态寄存器位如图 4a 和 4b 所示，包括 BUSY、WEL、 BP2-BP0、TB、SEC、SRP0、SRP1、QE、LB3-0、CMP 和 SUS 位（请参阅本数据表前面的状态寄存器部分）。    即使在编程、擦除或写入状态寄存器周期正在进行时，也可以随时使用读取状态寄存器指令。这允许检查 BUSY 状态位以确定周期何时完成以及设备是否可以接受另一条指令。状态寄存器可以连续读取，如图8所示。该指令通过将/CS驱动为高电平来完成。
 */
uint8_t w25q64_get_status1(w25q64_handle_t *handle, uint8_t *status)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                            /* check handle */
    {
        return 2;                                                                  /* return error */
    }   
    if (handle->inited != 1)                                                       /* check handle initialization */
    {
        return 3;                                                                  /* return error */
    }

    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                  /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                     /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle,
                                           W25QXX_COMMAND_READ_STATUS_REG1, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           status, 1, 1);                          /* qspi write read */
            if (res != 0)                                                          /* check result */
            {
                handle->debug_print("w25q64: get status1 failed.\n");              /* get status1 failed */
               
                return 1;                                                          /* return error */
            }
        }
        else                                                                       /* single spi */
        {
            buf[0] = W25QXX_COMMAND_READ_STATUS_REG1;                              /* read status1 command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 
                                          1, status, 1);                           /* spi write read */
            if (res != 0)                                                          /* check result */
            {
                handle->debug_print("w25q64: get status1 failed.\n");              /* get status1 failed */
               
                return 1;                                                          /* return error */
            }
        }
    }
    else                                                                           /* qspi interface */
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       status, 1, 4);                              /* qspi write read */
        if (res != 0)                                                              /* check result */
        {
            handle->debug_print("w25q64: get status1 failed.\n");                  /* get status1 failed */
           
            return 1;                                                              /* return error */
        }
    }
    
    return 0;                                                                      /* success return 0 */
}

/**
 * @brief      get the status 2
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[out] *status points to a status buffer
 * @return     status code
 *             - 0 success
 *             - 1 get status 2 failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 * 
 *             同上
 */
uint8_t w25q64_get_status2(w25q64_handle_t *handle, uint8_t *status)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                            /* check handle */
    {
        return 2;                                                                  /* return error */
    }   
    if (handle->inited != 1)                                                       /* check handle initialization */
    {
        return 3;                                                                  /* return error */
    }

    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                  /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                     /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, 
                                           W25QXX_COMMAND_READ_STATUS_REG2, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           status, 1, 1);                          /* qspi write read */
            if (res != 0)                                                          /* check result */
            {
                handle->debug_print("w25q64: get status2 failed.\n");              /* get status2 failed */
               
                return 1;                                                          /* return error */
            }
        }
        else                                                                       /* single spi */
        {
            buf[0] = W25QXX_COMMAND_READ_STATUS_REG2;                              /* read status2 command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf,
                                          1, status, 1);                           /* spi write read */
            if (res != 0)                                                          /* check result */
            {
                handle->debug_print("w25q64: get status2 failed.\n");              /* get status2 failed */
               
                return 1;                                                          /* return error */
            }
        }
    }
    else                                                                           /* qspi interface */
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG2, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       status, 1, 4);                              /* qspi write read */
        if (res != 0)                                                              /* check result */
        {
            handle->debug_print("w25q64: get status2 failed.\n");                  /* get status2 failed */
           
            return 1;                                                              /* return error */
        }
    }
    
    return 0;                                                                      /* success return 0 */
}

/**
 * @brief      get the status 3
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[out] *status points to a status buffer
 * @return     status code
 *             - 0 success
 *             - 1 get status 3 failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 * 
 *             同上
 */
uint8_t w25q64_get_status3(w25q64_handle_t *handle, uint8_t *status)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                            /* check handle */
    {
        return 2;                                                                  /* return error */
    }   
    if (handle->inited != 1)                                                       /* check handle initialization */
    {
        return 3;                                                                  /* return error */
    }

    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                  /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                     /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle,
                                           W25QXX_COMMAND_READ_STATUS_REG3, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           status, 1, 1);                          /* qspi write read */
            if (res != 0)                                                          /* check result */
            {
                handle->debug_print("w25q64: get status3 failed.\n");              /* get status3 failed */
               
                return 1;                                                          /* return error */
            }
        }
        else                                                                       /* single spi */
        {
            buf[0] = W25QXX_COMMAND_READ_STATUS_REG3;                              /* read status3 command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, 
                                          status, 1);                              /* spi write read */
            if (res != 0)                                                          /* check result */
            {
                handle->debug_print("w25q64: get status3 failed.\n");              /* get status3 failed */
               
                return 1;                                                          /* return error */
            }
        }
    }
    else                                                                           /* qspi interface */
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG3, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       status, 1, 4);                              /* qspi write read */
        if (res != 0)                                                              /* check result */
        {
            handle->debug_print("w25q64: get status3 failed.\n");                  /* get status3 failed */
           
            return 1;                                                              /* return error */
        }
    }
    
    return 0;                                                                      /* success return 0 */
}

/**
 * @brief     set the status 1
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] status is the set status
 * @return    status code
 *            - 0 success
 *            - 1 set status 1 failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 write status 1 timeout
 * @note      none
 * 
 *            写状态寄存器指令允许写入状态寄存器。
 *            仅非易失性状态寄存器位 SRP0、SEC、TB、BP2、BP1、BP0（状态寄存器 1 的位 7 至 2）和 CMP、LB3、LB2、LB1、QE、SRP1（状态寄存器 1 的位 14 至 8） 2) 可写入。
 *            所有其他状态寄存器位位置都是只读的，不会受到写状态寄存器指令的影响。
 *            LB3-0 是非易失性 OTP 位，一旦设置为 1，就不能清除为 0。状态寄存器位如图 4a 和 4b 所示，并在 7.1 中描述。
 *              
 *            要写入非易失性状态寄存器位，必须事先执行标准写入使能 (06h) 指令，以便器件接受写入状态寄存器指令（状态寄存器位 WEL 必须等于 1）。
 *            一旦启用写入，通过将 /CS 驱动为低电平、发送指令代码“01h”，然后写入状态寄存器数据字节来输入指令，如图 9 所示。
 * 
 *            要写入易失性状态寄存器位，请使用易失性状态寄存器的写入启用(50h) 指令必须在写入状态寄存器指令之前执行（状态寄存器位 WEL 保持为 0）。
 *            然而，SRP1 和 LB3、LB2、LB1 不能从“1”变为“0”，因为这些位受到 OTP 保护。断电或执行“复位（99h）”指令时，易失性状态寄存器位值将丢失，非易失性状态寄存器位值将恢复。   要完成写状态寄存器指令，必须在输入第八或第十六位数据后将 /CS 引脚驱动为高电平。如果不这样做，则不会执行写状态寄存器指令。如果 /CS 在第 8 个时钟后被驱动为高电平（与 25X 系列兼容），则 CMP、QE 和 SRP1 位将被清除为 0。 在非易失性状态寄存器写操作期间（06h 与 01h 组合），驱动 /CS 后高电平时，自定时写入状态寄存器周期将开始持续 tW 的持续时间（请参阅交流特性）。   当写状态寄存器周期正在进行时，仍然可以访问读状态寄存器指令来检查 BUSY 位的状态。在写状态寄存器周期期间，BUSY 位为 1，而当周期完成并准备好再次接受其他指令时，BUSY 位为 0。写状态寄存器周期完成后，状态寄存器中的写使能锁存器 (WEL) 位将被清除为 0。
 */
uint8_t w25q64_set_status1(w25q64_handle_t *handle, uint8_t status)
{
    uint8_t res;
    uint8_t buf[2];
    uint32_t timeout;
    uint8_t status_check;
    
    if (handle == NULL)                                                                                  /* check handle */
    {
        return 2;                                                                                        /* return error */
    }   
    if (handle->inited != 1)                                                                             /* check handle initialization */
    {
        return 3;                                                                                        /* return error */
    }

    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                        /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                           /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_VOLATILE_SR_WRITE_ENABLE, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                            /* qspi write read */
            if (res != 0)                                                                                /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                   /* write enable failed */
               
                return 1;                                                                                /* return error */
            }
            buf[0] = status;                                                                             /* set status */
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_STATUS_REG1, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, (uint8_t *)buf, 1,
                                           NULL, 0x00, 1);                                               /* qspi write read */
            if (res != 0)                                                                                /* check result */
            {
                handle->debug_print("w25q64: set status1 failed.\n");                                    /* set status1 failed */
               
                return 1;                                                                                /* return error */
            }
            
            timeout = 1000;                                                                              /* max 1000 ms */
            while (timeout != 0)                                                                         /* check timeout */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                              (uint8_t *)&status_check, 1, 1);                           /* qspi write read */
                if (res != 0)                                                                            /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                                /* get status1 failed */
                   
                    return 1;                                                                            /* return error */
                }
                if ((status_check & 0x01) == 0x00)                                                       /* check status */
                {
                    break;                                                                               /* break */
                }
                timeout--;                                                                               /* timeout-- */
                handle->delay_ms(1);                                                                     /* delay 1 ms */
            }
            if (timeout == 0)                                                                            /* check timeout */
            {
                handle->debug_print("w25q64: write status 1 timeout.\n");                                /* write status 1 timeout */
               
                return 4;                                                                                /* return error */
            }
            else
            {
                return 0;                                                                                /* success return 0 */
            }
        }
        else                                                                                             /* single spi */
        {
            buf[0] = W25QXX_COMMAND_VOLATILE_SR_WRITE_ENABLE;                                            /* sr write enable command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                           /* spi write read */
            if (res != 0)                                                                                /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                   /* write enable failed */
               
                return 1;                                                                                /* return error */
            }
            buf[0] = W25QXX_COMMAND_WRITE_STATUS_REG1;                                                   /* write status1 command */
            buf[1] = status;                                                                             /* set status */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 2, NULL, 0);                           /* spi write read */
            if (res != 0)                                                                                /* check result */
            {
                handle->debug_print("w25q64: set status1 failed.\n");                                    /* set status1 failed */
               
                return 1;                                                                                /* return error */
            }
            
            timeout = 1000;                                                                              /* max 1000 ms */
            while (timeout != 0)                                                                         /* check timeout */
            {
                buf[0] = W25QXX_COMMAND_READ_STATUS_REG1;                                                /* read status1 command */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1,
                                             (uint8_t *)&status_check, 1);                               /* spi write read */
                if (res != 0)                                                                            /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                                /* get status1 failed */
                   
                    return 1;                                                                            /* return error */
                }
                if ((status_check & 0x01) == 0x00)                                                       /* check status */
                {
                    break;                                                                               /* break */
                }
                timeout--;                                                                               /* timeout-- */
                handle->delay_ms(1);                                                                     /* delay 1 ms */
            }
            if (timeout == 0)                                                                            /* check timeout */
            {
                handle->debug_print("w25q64: write status 1 timeout.\n");                                /* write status 1 timeout */
               
                return 4;                                                                                /* return error */
            }
            else
            {
                return 0;                                                                                /* success return 0 */
            }
        }
    }
    else                                                                                                 /* qspi interface */
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_VOLATILE_SR_WRITE_ENABLE, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                                                /* qspi write read */
        if (res != 0)                                                                                    /* check result */
        {
            handle->debug_print("w25q64: write enable failed.\n");                                       /* write enable failed */
           
            return 1;                                                                                    /* return error */
        }
        buf[0] = status;                                                                                 /* set status */
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_STATUS_REG1, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, (uint8_t *)buf, 1,
                                       NULL, 0x00, 4);                                                   /* qspi write read */
        if (res != 0)                                                                                    /* check result */
        {
            handle->debug_print("w25q64: set status1 failed.\n");                                        /* set status1 failed */
           
            return 1;                                                                                    /* return error */
        }
        
        timeout = 1000;                                                                                  /* max 1000 ms */
        while (timeout != 0)                                                                             /* check timeout */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 4,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                          (uint8_t *)&status_check, 1, 4);                               /* qspi write read */
            if (res != 0)                                                                                /* check result */
            {
                handle->debug_print("w25q64: get status1 failed.\n");                                    /* get status1 failed */
               
                return 1;                                                                                /* return error */
            }
            if ((status_check & 0x01) == 0x00)                                                           /* check status */
            {
                break;                                                                                   /* break */
            }
            timeout--;                                                                                   /* timeout-- */
            handle->delay_ms(1);                                                                         /* delay 1 ms */
        }
        if (timeout == 0)                                                                                /* check timeout */
        {
            handle->debug_print("w25q64: write status 1 timeout.\n");                                    /* write status 1 timeout */
           
            return 4;                                                                                    /* return error */
        }
        else
        {
            return 0;                                                                                    /* success return 0 */
        }
    }
}

/**
 * @brief     set the status 2
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] status is the set status
 * @return    status code
 *            - 0 success
 *            - 1 set status 2 failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 write status 2 timeout
 * @note      none
 * 
 *            同上
 */
uint8_t w25q64_set_status2(w25q64_handle_t *handle, uint8_t status)
{
    uint8_t res;
    uint8_t buf[2];
    uint32_t timeout;
    uint8_t status_check;
    
    if (handle == NULL)                                                                                  /* check handle */
    {
        return 2;                                                                                        /* return error */
    }   
    if (handle->inited != 1)                                                                             /* check handle initialization */
    {
        return 3;                                                                                        /* return error */
    }

    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                        /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                           /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_VOLATILE_SR_WRITE_ENABLE, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                            /* qspi write read */
            if (res != 0)                                                                                /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                   /* write enable failed */
               
                return 1;                                                                                /* return error */
            }
            buf[0] = status;                                                                             /* set status */
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_STATUS_REG2, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, (uint8_t *)buf, 1,
                                           NULL, 0x00, 1);                                               /* qspi write read */
            if (res != 0)                                                                                /* check result */
            {
                handle->debug_print("w25q64: set status2 failed.\n");                                    /* set status2 failed */
               
                return 1;                                                                                /* return error */
            }
            
            timeout = 1000;                                                                              /* max 1000 ms */
            while (timeout != 0)                                                                         /* check timeout */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                              (uint8_t *)&status_check, 1, 1);                           /* qspi write read */
                if (res != 0)                                                                            /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                                /* get status1 failed */
                   
                    return 1;                                                                            /* return error */
                }
                if ((status_check & 0x01) == 0x00)                                                       /* check status */
                {
                    break;                                                                               /* break */
                }
                timeout--;                                                                               /* timeout-- */
                handle->delay_ms(1);                                                                     /* delay 1 ms */
            }
            if (timeout == 0)                                                                            /* check timeout */
            {
                handle->debug_print("w25q64: write status 2 timeout.\n");                                /* write status 2 timeout */
               
                return 4;                                                                                /* return error */
            }
            else
            {
                return 0;                                                                                /* success return 0 */
            }
        }
        else                                                                                             /* single spi */
        {
            buf[0] = W25QXX_COMMAND_VOLATILE_SR_WRITE_ENABLE;                                            /* sr write enable command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                           /* spi write read */
            if (res != 0)                                                                                /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                   /* write enable failed */
               
                return 1;                                                                                /* return error */
            }
            buf[0] = W25QXX_COMMAND_WRITE_STATUS_REG2;                                                   /* write status2 command */
            buf[1] = status;                                                                             /* set status */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 2, NULL, 0);                           /* spi write read */
            if (res != 0)                                                                                /* check result */
            {
                handle->debug_print("w25q64: set status2 failed.\n");                                    /* set status2 failed */
               
                return 1;                                                                                /* return error */
            }
            
            timeout = 1000;                                                                              /* max 1000 ms */
            while (timeout != 0)                                                                         /* check timeout */
            {
                buf[0] = W25QXX_COMMAND_READ_STATUS_REG1;                                                /* read status1 command */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1,
                                             (uint8_t *)&status_check, 1);                               /* spi write read */
                if (res != 0)                                                                            /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                                /* get status1 failed */
                   
                    return 1;                                                                            /* return error */
                }
                if ((status_check & 0x01) == 0x00)                                                       /* check status */
                {
                    break;                                                                               /* break */
                }
                timeout--;                                                                               /* timeout-- */
                handle->delay_ms(1);                                                                     /* delay 1 ms */
            }
            if (timeout == 0)                                                                            /* check timeout */
            {
                handle->debug_print("w25q64: write status 2 timeout.\n");                                /* write status 2 timeout */
               
                return 4;                                                                                /* return error */
            }
            else
            {
                return 0;                                                                                /* success return 0 */
            }
        }
    }
    else                                                                                                 /* qspi interface */
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_VOLATILE_SR_WRITE_ENABLE, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                                                /* qspi write read */
        if (res != 0)                                                                                    /* check result */
        {
            handle->debug_print("w25q64: write enable failed.\n");                                       /* write enable failed */
           
            return 1;                                                                                    /* return error */
        }
        buf[0] = status;                                                                                 /* set status */
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_STATUS_REG2, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, (uint8_t *)buf, 1,
                                       NULL, 0x00, 4);                                                   /* qspi write read */
        if (res != 0)                                                                                    /* check result */
        {
            handle->debug_print("w25q64: set status2 failed.\n");                                        /* set status2 failed */
           
            return 1;                                                                                    /* return error */
        }
        
        timeout = 1000;                                                                                  /* max 1000 ms */
        while (timeout != 0)                                                                             /* check timeout */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 4,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                          (uint8_t *)&status_check, 1, 4);                               /* qspi write read */
            if (res != 0)                                                                                /* check result */
            {
                handle->debug_print("w25q64: get status1 failed.\n");                                    /* get status1 failed */
               
                return 1;                                                                                /* return error */
            }
            if ((status_check & 0x01) == 0x00)                                                           /* check status */
            {
                break;                                                                                   /* break */
            }
            timeout--;                                                                                   /* timeout-- */
            handle->delay_ms(1);                                                                         /* delay 1 ms */
        }
        if (timeout == 0)                                                                                /* check timeout */
        {
            handle->debug_print("w25q64: write status 2 timeout.\n");                                    /* write status 2 timeout */
           
            return 4;                                                                                    /* return error */
        }
        else
        {
            return 0;                                                                                    /* success return 0 */
        }
    }
}

/**
 * @brief     set the status 3
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] status is the set status
 * @return    status code
 *            - 0 success
 *            - 1 set status 3 failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 write status 3 timeout
 * @note      none
 */
uint8_t w25q64_set_status3(w25q64_handle_t *handle, uint8_t status)
{
    uint8_t res;
    uint8_t buf[2];
    uint32_t timeout;
    uint8_t status_check;
    
    if (handle == NULL)                                                                                  /* check handle */
    {
        return 2;                                                                                        /* return error */
    }   
    if (handle->inited != 1)                                                                             /* check handle initialization */
    {
        return 3;                                                                                        /* return error */
    }

    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                        /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                           /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_VOLATILE_SR_WRITE_ENABLE, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                            /* qspi write read */
            if (res != 0)                                                                                /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                   /* write enable failed */
               
                return 1;                                                                                /* return error */
            }
            buf[0] = status;                                                                             /* set status */
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_STATUS_REG3, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, (uint8_t *)buf, 1,
                                           NULL, 0x00, 1);                                               /* qspi write read */
            if (res != 0)                                                                                /* check result */
            {
                handle->debug_print("w25q64: set status3 failed.\n");                                    /* set status3 failed */
               
                return 1;                                                                                /* return error */
            }
            
            timeout = 1000;                                                                              /* max 1000 ms */
            while (timeout != 0)                                                                         /* check timeout */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                              (uint8_t *)&status_check, 1, 1);                           /* qspi write read */
                if (res != 0)                                                                            /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                                /* get status1 failed */
                   
                    return 1;                                                                            /* return error */
                }
                if ((status_check & 0x01) == 0x00)                                                       /* check status */
                {
                    break;                                                                               /* break */
                }
                timeout--;                                                                               /* timeout-- */
                handle->delay_ms(1);                                                                     /* delay 1 ms */
            }
            if (timeout == 0)                                                                            /* check timeout */
            {
                handle->debug_print("w25q64: write status 3 timeout.\n");                                /* write status 3 timeout */
               
                return 4;                                                                                /* return error */
            }
            else
            {
                return 0;                                                                                /* success return 0 */
            }
        }
        else                                                                                             /* single spi */
        {
            buf[0] = W25QXX_COMMAND_VOLATILE_SR_WRITE_ENABLE;                                            /* sr write enable command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                           /* spi write read */
            if (res != 0)                                                                                /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                   /* write enable failed */
               
                return 1;                                                                                /* return error */
            }
            buf[0] = W25QXX_COMMAND_WRITE_STATUS_REG3;                                                   /* write status3 command */
            buf[1] = status;                                                                             /* set status */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 2, NULL, 0);                           /* spi write read */
            if (res != 0)                                                                                /* check result */
            {
                handle->debug_print("w25q64: set status3 failed.\n");                                    /* set status3 failed */
               
                return 1;                                                                                /* return error */
            }
            
            timeout = 1000;                                                                              /* max 1000 ms */
            while (timeout != 0)                                                                         /* check timeout */
            {
                buf[0] = W25QXX_COMMAND_READ_STATUS_REG1;                                                /* read status1 command */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1,
                                             (uint8_t *)&status_check, 1);                               /* spi write read */
                if (res != 0)                                                                            /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                                /* get status1 failed */
                   
                    return 1;                                                                            /* return error */
                }
                if ((status_check & 0x01) == 0x00)                                                       /* check status */
                {
                    break;                                                                               /* break */
                }
                timeout--;                                                                               /* timeout-- */
                handle->delay_ms(1);                                                                     /* delay 1 ms */
            }
            if (timeout == 0)                                                                            /* check timeout */
            {
                handle->debug_print("w25q64: write status 3 timeout.\n");                                /* write status 3 timeout */
               
                return 4;                                                                                /* return error */
            }
            else
            {
                return 0;                                                                                /* success return 0 */
            }
        }
    }
    else                                                                                                 /* qspi interface */
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_VOLATILE_SR_WRITE_ENABLE, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                                                /* qspi write read */
        if (res != 0)                                                                                    /* check result */
        {
            handle->debug_print("w25q64: write enable failed.\n");                                       /* write enable failed */
           
            return 1;                                                                                    /* return error */
        }
        buf[0] = status;                                                                                 /* set status */
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_STATUS_REG3, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, (uint8_t *)buf, 1,
                                       NULL, 0x00, 4);                                                   /* qspi write read */
        if (res != 0)                                                                                    /* check result */
        {
            handle->debug_print("w25q64: set status3 failed.\n");                                        /* set status3 failed */
           
            return 1;                                                                                    /* return error */
        }
        
        timeout = 1000;                                                                                  /* max 1000 ms */
        while (timeout != 0)                                                                             /* check timeout */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 4,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                          (uint8_t *)&status_check, 1, 4);                               /* qspi write read */
            if (res != 0)                                                                                /* check result */
            {
                handle->debug_print("w25q64: get status1 failed.\n");                                    /* get status1 failed */
               
                return 1;                                                                                /* return error */
            }
            if ((status_check & 0x01) == 0x00)                                                           /* check status */
            {
                break;                                                                                   /* break */
            }
            timeout--;                                                                                   /* timeout-- */
            handle->delay_ms(1);                                                                         /* delay 1 ms */
        }
        if (timeout == 0)                                                                                /* check timeout */
        {
            handle->debug_print("w25q64: write status 3 timeout.\n");                                    /* write status 3 timeout */
           
            return 4;                                                                                    /* return error */
        }
        else
        {
            return 0;                                                                                    /* success return 0 */
        }
    }
}

/**
 * @brief     erase the chip
 * @param[in] *handle points to a w25q64 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 chip erase failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 erase timeout
 * @note      none
 */
uint8_t w25q64_chip_erase(w25q64_handle_t *handle)
{
    uint8_t res;
    uint8_t status;
    uint8_t buf[1];
    uint32_t timeout;
    
    if (handle == NULL)                                                                            /* check handle */
    {
        return 2;                                                                                  /* return error */
    }   
    if (handle->inited != 1)                                                                       /* check handle initialization */
    {
        return 3;                                                                                  /* return error */
    }

    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                  /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                     /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                      /* qspi write read */
            if (res != 0)                                                                          /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                             /* write enable failed */
               
                return 1;                                                                          /* return error */
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_CHIP_ERASE, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                      /* qspi write read */
            if (res != 0)                                                                          /* check result */
            {
                handle->debug_print("w25q64: chip erase failed.\n");                               /* chip erase failed */
               
                return 1;                                                                          /* return error */
            }
            timeout = 400 * 1000;                                                                  /* max 400s */
            while (timeout != 0)                                                                   /* check timeout */
            {
                /* 读取 BUSY 位判断指令功能是否完成，是否可以执行下一个指令 */
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                              (uint8_t *)&status, 1, 1);                           /* qspi write read */
                if (res != 0)                                                                      /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                          /* get status1 failed */
                   
                    return 1;                                                                      /* return error */
                }
                if ((status & 0x01) == 0x00)                                                       /* check status */
                {
                    break;                                                                         /* break */
                }
                timeout--;                                                                         /* timeout-- */
                handle->delay_ms(1);                                                               /* delay 1 ms */
            }
            if (timeout == 0)                                                                      /* check timeout */
            {
                handle->debug_print("w25q64: erase timeout.\n");                                   /* erase timeout */
               
                return 4;                                                                          /* return error */
            }
            else
            {
                return 0;                                                                          /* success return 0 */
            }
        }
        else                                                                                       /* single spi */
        {
            buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                  /* write enable command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                     /* spi write read */
            if (res != 0)                                                                          /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                             /* write enable failed */
               
                return 1;                                                                          /* return error */
            }
            buf[0] = W25QXX_COMMAND_CHIP_ERASE;                                                    /* chip erase command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                     /* spi qspi write read */
            if (res != 0)                                                                          /* check result */
            {
                handle->debug_print("w25q64: chip erase failed.\n");                               /* chip erase failed */
               
                return 1;                                                                          /* return error */
            }
            timeout = 400 * 1000;                                                                  /* max 400s */
            while (timeout != 0)                                                                   /* check timeout */
            {
                buf[0] = W25QXX_COMMAND_READ_STATUS_REG1;                                          /* read status1 command */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1,
                                             (uint8_t *)&status, 1);                               /* spi write read */
                if (res != 0)                                                                      /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                          /* get status1 failed */
                   
                    return 1;                                                                      /* return error */
                }
                if ((status & 0x01) == 0x00)                                                       /* check status */
                {
                    break;                                                                         /* break */
                }
                timeout--;                                                                         /* timeout-- */
                handle->delay_ms(1);                                                               /* delay 1 ms */
            }
            if (timeout == 0)                                                                      /* check timeout */
            {
                handle->debug_print("w25q64: erase timeout.\n");                                   /* erase timeout */
               
                return 4;                                                                          /* return error */
            }
            else
            {
                return 0;                                                                          /* success return 0 */
            }
        }
    }
    else                                                                                           /* qspi interface */
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                                          /* qspi write read */
        if (res != 0)                                                                              /* check result */
        {
            handle->debug_print("w25q64: write enable failed.\n");                                 /* write enable failed */
           
            return 1;                                                                              /* return error */
        }
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_CHIP_ERASE, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                                          /* qspi write read */
        if (res != 0)                                                                              /* check result */
        {
            handle->debug_print("w25q64: chip erase failed.\n");                                   /* chip erase failed */
           
            return 1;                                                                              /* return error */
        }
        timeout = 400 * 1000;                                                                      /* max 400s */
        while (timeout != 0)                                                                       /* check timeout */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 4,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                          (uint8_t *)&status, 1, 4);                               /* qspi write read */
            if (res != 0)                                                                          /* check result */
            {
                handle->debug_print("w25q64: get status1 failed.\n");                              /* get status1 failed */
               
                return 1;                                                                          /* return error */
            }
            if ((status & 0x01) == 0x00)                                                           /* check status */
            {
                break;                                                                             /* break */
            }
            timeout--;                                                                             /* timeout-- */
            handle->delay_ms(1);                                                                   /* delay 1 ms */
        }
        if (timeout == 0)                                                                          /* check timeout */
        {
            handle->debug_print("w25q64: erase timeout.\n");                                       /* erase timeout */
           
            return 4;                                                                              /* return error */
        }
        else
        {
            return 0;                                                                              /* success return 0 */
        }
    }
}

/**
 * @brief     suspend erase or program 
 * @param[in] *handle points to a w25q64 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 erase program suspend failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 * 
 *            擦除/编程暂停指令“75h”允许系统中断扇区或块擦除操作或页编程操作，然后从任何其他扇区或块读取数据或对其进行编程/擦除数据。
 *            擦除/编程暂停指令序列如图 25a 和 25b 所示。
 *            擦除挂起期间不允许使用写入状态寄存器指令（01h）和擦除指令（20h、52h、D8h、C7h、60h、44h）。
 *            擦除暂停仅在扇区或块擦除操作期间有效。如果在芯片擦除操作期间写入，则忽略擦除挂起指令。
 *            程序挂起期间不允许写入状态寄存器指令（01h）和程序指令（02h、32h、42h）。
 *            
 *            编程暂停仅在页编程或四页编程操作期间有效。
 *            仅当扇区或块擦除或页编程操作正在进行时，状态寄存器中的 SUS 位等于 0 并且 BUSY 位等于 1，器件才会接受擦除/编程挂起指令“75h”。
 *            如果 SUS 位等于 1 或 BUSY 位等于 0，则设备将忽略挂起指令。暂停擦除或编程操作需要最长“tSUS”时间（请参阅交流特性）。
 *            擦除/编程挂起后，状态寄存器中的 BUSY 位将在“tSUS”内从 1 清除为 0，并且状态寄存器中的 SUS 位将立即从 0 设置为 1。
 *            对于先前恢复的擦除/编程操作，还要求挂起指令“75h”不早于之前的恢复指令“7Ah”之后的最短时间“tSUS”发出。
 *            擦除/编程挂起状态期间意外断电将重置器件并释放挂起状态。状态寄存器中的 SUS 位也将重置为 0。被挂起的页、扇区或块内的数据可能会被损坏。
 *            建议用户实施系统设计技术以防止意外电源中断，并在擦除/编程挂起状态期间保持数据完整性。
 */
uint8_t w25q64_erase_program_suspend(w25q64_handle_t *handle)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                                       /* check handle */
    {
        return 2;                                                                             /* return error */
    }   
    if (handle->inited != 1)                                                                  /* check handle initialization */
    {
        return 3;                                                                             /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                             /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_ERASE_PROGRAM_SUSPEND, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                 /* qspi write read */
            if (res != 0)                                                                     /* check result */
            {
                handle->debug_print("w25q64: erase program suspend failed.\n");               /* erase program suspend failed */
               
                return 1;                                                                     /* return error */
            }
        }
        else                                                                                  /* single spi */
        {
            buf[0] = W25QXX_COMMAND_ERASE_PROGRAM_SUSPEND;                                    /* erase program suspend command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                /* spi write read */
            if (res != 0)                                                                     /* check result */
            {
                handle->debug_print("w25q64: erase program suspend failed.\n");               /* erase program suspend failed */
               
                return 1;                                                                     /* return error */
            }
            
            return 0;                                                                         /* success return 0 */
        }
    }
    else                                                                                      /* qspi interface */
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_ERASE_PROGRAM_SUSPEND, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                                     /* qspi write read */
        if (res != 0)                                                                         /* check result */
        {
            handle->debug_print("w25q64: erase program suspend failed.\n");                   /* erase program suspend failed */
           
            return 1;                                                                         /* return error */
        }
    }
    
    return 0;                                                                                 /* success return 0 */
}

/**
 * @brief     resume erase or program 
 * @param[in] *handle points to a w25q64 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 erase program resume failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 * 
 *            恢复之前的暂停擦除/编程操作。
 */
uint8_t w25q64_erase_program_resume(w25q64_handle_t *handle)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                                       /* check handle */
    {
        return 2;                                                                             /* return error */
    }   
    if (handle->inited != 1)                                                                  /* check handle initialization */
    {
        return 3;                                                                             /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                             /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_ERASE_PROGRAM_RESUME, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                 /* qspi write read */
            if (res != 0)                                                                     /* check result */
            {
                handle->debug_print("w25q64: erase program resume failed.\n");                /* erase program resume failed */
               
                return 1;                                                                     /* return error */
            }
        }
        else                                                                                  /* single spi */
        {
            buf[0] = W25QXX_COMMAND_ERASE_PROGRAM_RESUME;                                     /* erase program resume command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                /* spi write read */
            if (res != 0)                                                                     /* check result */
            {
                handle->debug_print("w25q64: erase program resume failed.\n");                /* erase program resume failed */
               
                return 1;                                                                     /* return error */
            }
        }
    }
    else                                                                                      /* qspi interface */
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_ERASE_PROGRAM_RESUME, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                                     /* qspi write read */
        if (res != 0)                                                                         /* check result */
        {
            handle->debug_print("w25q64: erase program resume failed.\n");                    /* erase program resume failed */
           
            return 1;                                                                         /* return error */
        }
    }
    
    return 0;                                                                                 /* success return 0 */
}

/**
 * @brief     power down
 * @param[in] *handle points to a w25q64 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 power down failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 * 
 *            该指令通过将 /CS 引脚驱动为低电平并移位指令代码“B9h”来启动，如图 27a 和 27b 所示。 
 *            在第八位被锁存后，/CS 引脚必须被驱动为高电平。如果不这样做，则不会执行掉电指令。 
 *            /CS 被驱动为高电平后，将在 tDP 时间内进入掉电状态（请参阅交流特性）。
 *            在掉电状态下，仅识别掉电释放/设备 ID 指令，该指令可将设备恢复到正常操作状态。
 *            所有其他指令都将被忽略。这包括读取状态寄存器指令，该指令在正常操作期间始终可用。
 *            忽略除一条指令之外的所有指令使得断电状态成为确保最大写保护的有用条件。该器件始终在正常操作中以 ICC1 的待机电流上电。
 */
uint8_t w25q64_power_down(w25q64_handle_t *handle)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                            /* check handle */
    {
        return 2;                                                                  /* return error */
    }   
    if (handle->inited != 1)                                                       /* check handle initialization */
    {
        return 3;                                                                  /* return error */
    }

    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                  /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                     /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_POWER_DOWN, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                      /* qspi write read */
            if (res != 0)                                                          /* check result */
            {
                handle->debug_print("w25q64: power down failed.\n");               /* power down failed */
               
                return 1;                                                          /* return error */
            }
        }
        else                                                                       /* single spi */
        {
            buf[0] = W25QXX_COMMAND_POWER_DOWN;                                    /* power down command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf,
                                          1, NULL, 0);                             /* spi write read */
            if (res != 0)                                                          /* check result */
            {
                handle->debug_print("w25q64: power down failed.\n");               /* power down failed */
               
                return 1;                                                          /* return error */
            }
        }
    }
    else                                                                           /* qspi interface */
    {
        res = a_w25q64_qspi_write_read(handle, 0xFF, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0, NULL, 0x00,
                                       NULL, 0x00, 0);                             /* spi write read */
        if (res != 0)                                                              /* check result */
        {
            handle->debug_print("w25q64: exit qspi mode failed.\n");               /* exit qspi mode failed */
           
            return 1;                                                              /* return error */
        }
        handle->delay_ms(10);                                                      /* delay 10 ms */
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_POWER_DOWN, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                          /* qspi write read */
        if (res != 0)                                                              /* check result */
        {
            handle->debug_print("w25q64: power down failed.\n");                   /* power down failed */
           
            return 1;                                                              /* return error */
        }
    }
    
    return 0;                                                                      /* success return 0 */
}

/**
 * @brief     release power down
 * @param[in] *handle points to a w25q64 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 release power down failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 * 
 *            见手册
 */
uint8_t w25q64_release_power_down(w25q64_handle_t *handle)
{
    uint8_t res;
    uint8_t id;
    uint8_t buf[4];
    
    if (handle == NULL)                                                                    /* check handle */
    {
        return 2;                                                                          /* return error */
    }   
    if (handle->inited != 1)                                                               /* check handle initialization */
    {
        return 3;                                                                          /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                          /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                             /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle,
                                           W25QXX_COMMAND_RELEASE_POWER_DOWN, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           3 * 8, NULL, 0x00,
                                          (uint8_t *)&id, 1, 1);                           /* qspi write read */
            if (res != 0)                                                                  /* check result */
            {
                handle->debug_print("w25q64: release power down failed.\n");               /* release power down failed */
               
                return 1;                                                                  /* return error */
            }
        }
        else                                                                               /* single spi */
        {
            buf[0] = W25QXX_COMMAND_RELEASE_POWER_DOWN;                                    /* release power down command */
            buf[1] = 0xFF;                                                                 /* dummy */
            buf[2] = 0xFF;                                                                 /* dummy */
            buf[3] = 0xFF;                                                                 /* dummy */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 4, (uint8_t *)&id, 1);   /* spi write read */
            if (res != 0)                                                                  /* check result */
            {
                handle->debug_print("w25q64: release power down failed.\n");               /* release power down failed */
               
                return 1;                                                                  /* return error */
            }
        }
    }
    else                                                                                   /* qspi interface */
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_RELEASE_POWER_DOWN, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       6, NULL, 0x00,
                                      (uint8_t *)&id, 1, 4);                               /* qspi write read */
        if (res != 0)                                                                      /* check result */
        {
            handle->debug_print("w25q64: release power down failed.\n");                   /* release power down failed */
           
            return 1;                                                                      /* return error */
        }
    }
    
    return 0;                                                                              /* success return 0 */
}

/**
 * @brief      get the manufacturer && device id information
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[out] *manufacturer points to a manufacturer buffer
 * @param[out] *device_id points to a device id buffer
 * @return     status code
 *             - 0 success
 *             - 1 get manufacturer device id failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 * 
 *             读取制造商/设备 ID 指令是断电释放/设备 ID 指令的替代指令，该指令提供 JEDEC 分配的制造商 ID 和特定设备 ID。
 *             读取制造商/设备 ID 指令与断电释放/设备 ID 指令非常相似。
 *             该指令通过将 /CS 引脚驱动为低电平并将指令代码“90h”移位，后跟 000000h 的 24 位地址 (A23-A0) 来启动。
 *             此后，Winbond 的制造商 ID (EFh) 和设备 ID 在 CLK 下降沿移出（CLK 低电平为有效数据），最高有效位 (MSB) 在前，如图 29 所示。
 */
uint8_t w25q64_get_manufacturer_device_id(w25q64_handle_t *handle, uint8_t *manufacturer, uint8_t *device_id)
{
    uint8_t res;
    uint8_t buf[4];
    uint8_t out[2];
    
    if (handle == NULL)                                                                    /* check handle */
    {
        return 2;                                                                          /* return error */
    }   
    if (handle->inited != 1)                                                               /* check handle initialization */
    {
        return 3;                                                                          /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                          /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                             /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_MANUFACTURER, 1,
                                           0x00000000, 1, 3,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                          (uint8_t *)out, 2, 1);                           /* qspi write read */
            if (res != 0)                                                                  /* check result */
            {
                handle->debug_print("w25q64: get manufacturer device id failed.\n");       /* get manufacturer device id failed */
               
                return 1;                                                                  /* return error */
            }
            *manufacturer = out[0];                                                        /* set manufacturer */
            *device_id = out[1];                                                           /* set device id */
        }
        else                                                                               /* single spi */
        {
            buf[0] = W25QXX_COMMAND_READ_MANUFACTURER;                                     /* read manufacturer command */
            buf[1] = 0x00;                                                                 /* dummy */
            buf[2] = 0x00;                                                                 /* dummy */
            buf[3] = 0x00;                                                                 /* dummy */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 4,
                                         (uint8_t *)out, 2);                               /* spi write read */
            if (res != 0)                                                                  /* check result */
            {
                handle->debug_print("w25q64: get manufacturer device id failed.\n");       /* get manufacturer device id failed */
               
                return 1;                                                                  /* return error */
            }
            *manufacturer = out[0];                                                        /* set manufacturer */
            *device_id = out[1];                                                           /* set device id */
        }
    }
    else                                                                                   /* qspi interface */
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_MANUFACTURER, 4,
                                       0x00000000, 4, 3,
                                       0x00000000, 0x00, 0x00,
                                       0, NULL, 0x00,
                                      (uint8_t *)out, 2, 4);                               /* qspi write read */
        if (res != 0)                                                                      /* check result */
        {
            handle->debug_print("w25q64: get manufacturer device id failed.\n");           /* get manufacturer device id failed */
           
            return 1;                                                                      /* return error */
        }
        *manufacturer = out[0];                                                            /* set manufacturer */
        *device_id = out[1];                                                               /* set device id */
    }
    
    return 0;                                                                              /* success return 0 */
}

/**
 * @brief      get the manufacturer && device id information with dual io
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[out] *manufacturer points to a manufacturer buffer
 * @param[out] *device_id points to a device id buffer
 * @return     status code
 *             - 0 success
 *             - 1 get manufacturer device id dual io failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 address mode is invalid
 *             - 5 qspi can't use this function
 *             - 6 standard spi can't use this function failed
 * @note       none
 */
uint8_t w25q64_get_manufacturer_device_id_dual_io(w25q64_handle_t *handle, uint8_t *manufacturer, uint8_t *device_id)
{
    uint8_t res;
    uint8_t out[2];
    
    if (handle == NULL)                                                                             /* check handle */
    {
        return 2;                                                                                   /* return error */
    }   
    if (handle->inited != 1)                                                                        /* check handle initialization */
    {
        return 3;                                                                                   /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                   /* spi interface */
    {
        if (handle->dual_quad_spi_enable == 0)                                                      /* check spi */
        {
            handle->debug_print("w25q64: standard spi can't use this function failed.\n");          /* standard spi can't use this function failed */
           
            return 6;                                                                               /* return error */
        }
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                     /* 3 address mode */
        {
            /* 参考手册 该指令 在 cs 拉低后使用 单线 DI 线输入指令，之后在CLK的上升沿使用 DI/DO 分别输入三个字节的地址和一个字节的空周期 */
            /* 之后在每个时钟的下降沿将生产商ID 和 设备ID 通过 DI和DO 分别输出，主机在CLK的上升沿分别从 DI和DO 读取数据 */
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_DEVICE_ID_DUAL_IO, 1,
                                           0x00000000, 2, 3,
                                           0x000000FF, 2, 1,
                                           0x00, NULL, 0x00,
                                          (uint8_t *)out, 2, 2);                                    /* spi write read */
            if (res != 0)                                                                           /* check result */
            {
                handle->debug_print("w25q64: get manufacturer device id dual io failed.\n");        /* get manufacturer device id dual io failed */
               
                return 1;                                                                           /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_DEVICE_ID_DUAL_IO, 1,
                                           0x00000000, 2, 4,
                                           0x000000FF, 2, 1,
                                           0x00, NULL, 0x00,
                                          (uint8_t *)out, 2, 2);                                    /* spi write read */
            if (res != 0)                                                                           /* check result */
            {
                handle->debug_print("w25q64: get manufacturer device id dual io failed.\n");        /* get manufacturer device id dual io failed */
               
                return 1;                                                                           /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                              /* address mode is invalid */
           
            return 4;                                                                               /* return error */
        }
        *manufacturer = out[0];                                                                     /* set manufacturer */
        *device_id = out[1];                                                                        /* set device id */
    }
    else
    {
        handle->debug_print("w25q64: qspi can't use this function.\n");                             /* qspi can't use this function */
       
        return 5;                                                                                   /* return error */
    }
    
    return 0;                                                                                       /* success return 0 */
}

/**
 * @brief      get the manufacturer && device id information with quad io
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[out] *manufacturer points to a manufacturer buffer
 * @param[out] *device_id points to a device id buffer
 * @return     status code
 *             - 0 success
 *             - 1 get manufacturer device id quad io failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 address mode is invalid
 *             - 5 qspi can't use this function
 *             - 6 standard spi can't use this function failed
 * @note       none
 * 
 *             读取制造商/设备 ID 四路 I/O 指令是读取制造商/设备 ID 的替代指令。
 *             设备 ID 指令，提供 JEDEC 分配的制造商 ID 和特定设备 ID以 4 倍速。
 *             读取制造商/设备 ID 四线 I/O 指令与快速读取四线 I/O 指令类似。
 *             该指令通过将 /CS 引脚驱动为低电平并移位指令代码“94h”后跟一个指令来启动。
 *             四个时钟虚拟周期，然后是 000000h 的 24 位地址 (A23-A0)，但具有输入能力
 * 
 *             地址位每个时钟周期并行传输四位。之后，Winbond 的制造商 ID (EFh) 和设备 ID在每个时钟在 CLK 下降沿移出四位，首先是最高有效位 (MSB)，如图所示图 31 中。
 * 
 */
uint8_t w25q64_get_manufacturer_device_id_quad_io(w25q64_handle_t *handle, uint8_t *manufacturer, uint8_t *device_id)
{
    uint8_t res;
    uint8_t out[2];
    
    if (handle == NULL)                                                                             /* check handle */
    {
        return 2;                                                                                   /* return error */
    }   
    if (handle->inited != 1)                                                                        /* check handle initialization */
    {
        return 3;                                                                                   /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                   /* spi interface */
    {
        if (handle->dual_quad_spi_enable == 0)                                                      /* check spi */
        {
            handle->debug_print("w25q64: standard spi can't use this function failed.\n");          /* standard spi can't use this function failed */
           
            return 6;                                                                               /* return error */
        }
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                     /* 3 address mode */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_DEVICE_ID_QUAD_IO, 1,
                                           0x00000000, 4, 3,
                                           0x000000FF, 4, 1,
                                           4, NULL, 0x00,
                                          (uint8_t *)out, 2, 4);                                    /* spi write read */
            if (res != 0)                                                                           /* check result */
            {
                handle->debug_print("w25q64: get manufacturer device id quad io failed.\n");        /* get manufacturer device id quad io failed */
               
                return 1;                                                                           /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_DEVICE_ID_QUAD_IO, 1,
                                           0x00000000, 4, 4,
                                           0x000000FF, 4, 1,
                                           4, NULL, 0x00,
                                          (uint8_t *)out, 2, 4);                                    /* spi write read */
            if (res != 0)                                                                           /* check result */
            {
                handle->debug_print("w25q64: get manufacturer device id quad io failed.\n");        /* get manufacturer device id quad io failed */
               
                return 1;                                                                           /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                              /* address mode is invalid */
           
            return 4;                                                                               /* return error */
        }
        *manufacturer = out[0];                                                                     /* set manufacturer */
        *device_id = out[1];                                                                        /* set device id */
    }
    else
    {
        handle->debug_print("w25q64: qspi can't use this function.\n");                             /* qspi can't use this function */
       
        return 5;                                                                                   /* return error */
    }
    
    return 0;                                                                                       /* success return 0 */
}

/**
 * @brief      get the jedec id information
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[out] *manufacturer points to a manufacturer buffer
 * @param[out] *device_id points to a device id buffer
 * @return     status code
 *             - 0 success
 *             - 1 get jedec id failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 * @note       none
 */
uint8_t w25q64_get_jedec_id(w25q64_handle_t *handle, uint8_t *manufacturer, uint8_t device_id[2])
{
    uint8_t res;
    uint8_t buf[1];
    uint8_t out[3];
    
    if (handle == NULL)                                                                    /* check handle */
    {
        return 2;                                                                          /* return error */
    }   
    if (handle->inited != 1)                                                               /* check handle initialization */
    {
        return 3;                                                                          /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                          /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                             /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_JEDEC_ID, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                          (uint8_t *)out, 3, 1);                           /* qspi write read */
            if (res != 0)                                                                  /* check result */
            {
                handle->debug_print("w25q64: get jedec id failed.\n");                     /* get jedec id failed */
               
                return 1;                                                                  /* return error */
            }
            *manufacturer = out[0];                                                        /* set manufacturer */
            device_id[0] = out[1];                                                         /* set device id 0 */
            device_id[1] = out[2];                                                         /* set device id 1 */
        }
        else                                                                               /* single spi */
        {
            buf[0] = W25QXX_COMMAND_JEDEC_ID;                                              /* jedec id command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1,
                                         (uint8_t *)out, 3);                               /* spi write read */
            if (res != 0)                                                                  /* check result */
            {
                handle->debug_print("w25q64: get jedec id failed.\n");                     /* get jedec id  failed */
               
                return 1;                                                                  /* return error */
            }
            *manufacturer = out[0];                                                        /* set manufacturer */
            device_id[0] = out[1];                                                         /* set device id 0 */
            device_id[1] = out[2];                                                         /* set device id 1 */
        }
    }
    else                                                                                   /* qspi interface */
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_JEDEC_ID, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0, NULL, 0x00,
                                      (uint8_t *)out, 3, 4);                               /* qspi write read */
        if (res != 0)                                                                      /* check result */
        {
            handle->debug_print("w25q64: get jedec id failed.\n");                         /* get jedec id failed */
           
            return 1;                                                                      /* return error */
        }
        *manufacturer = out[0];                                                            /* set manufacturer */
        device_id[0] = out[1];                                                             /* set device id 0 */
        device_id[1] = out[2];                                                             /* set device id 1 */
    }
    
    return 0;                                                                              /* success return 0 */
}

/**
 * @brief     lock the whole block
 * @param[in] *handle points to a w25q64 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 global block lock failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t w25q64_global_block_lock(w25q64_handle_t *handle)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                                          /* check handle */
    {
        return 2;                                                                                /* return error */
    }   
    if (handle->inited != 1)                                                                     /* check handle initialization */
    {
        return 3;                                                                                /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                   /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_GLOBAL_BLOCK_SECTOR_LOCK, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                    /* qspi write read */
            if (res != 0)                                                                        /* check result */
            {
                handle->debug_print("w25q64: global block lock failed.\n");                      /* global block lock failed */
               
                return 1;                                                                        /* return error */
            }
        }
        else                                                                                     /* single spi */
        {
            buf[0] = W25QXX_COMMAND_GLOBAL_BLOCK_SECTOR_LOCK;                                    /* global block lock command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                   /* spi write read */
            if (res != 0)                                                                        /* check result */
            {
                handle->debug_print("w25q64: global block lock failed.\n");                      /* global block lock failed */
               
                return 1;                                                                        /* return error */
            }
        }
    }
    else                                                                                         /* qspi interface */
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_GLOBAL_BLOCK_SECTOR_LOCK, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0, NULL, 0x00,
                                       NULL, 0x00, 0x00);                                        /* qspi write read */
        if (res != 0)                                                                            /* check result */
        {
            handle->debug_print("w25q64: global block lock failed.\n");                          /* global block lock failed */
           
            return 1;                                                                            /* return error */
        }
    }
    
    return 0;                                                                                    /* success return 0 */
}

/**
 * @brief     unlock the whole block
 * @param[in] *handle points to a w25q64 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 global block unlock failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 */
uint8_t w25q64_global_block_unlock(w25q64_handle_t *handle)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                                          /* check handle */
    {
        return 2;                                                                                /* return error */
    }   
    if (handle->inited != 1)                                                                     /* check handle initialization */
    {
        return 3;                                                                                /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                   /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_GLOBAL_BLOCK_SECTOR_UNLOCK, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                    /* qspi write read */
            if (res != 0)                                                                        /* check result */
            {
                handle->debug_print("w25q64: global block unlock failed.\n");                    /* global block unlock failed */
               
                return 1;                                                                        /* return error */
            }
        }
        else                                                                                     /* single spi */
        {
            buf[0] = W25QXX_COMMAND_GLOBAL_BLOCK_SECTOR_UNLOCK;                                  /* global block unlock command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                   /* spi qspi write read */
            if (res != 0)                                                                        /* check result */
            {
                handle->debug_print("w25q64: global block unlock failed.\n");                    /* global block unlock failed */
               
                return 1;                                                                        /* return error */
            }
        }
    }
    else                                                                                         /* qspi interface */
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_GLOBAL_BLOCK_SECTOR_UNLOCK, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0, NULL, 0x00,
                                       NULL, 0x00, 0x00);                                        /* qspi write read */
        if (res != 0)                                                                            /* check result */
        {
            handle->debug_print("w25q64: global block unlock failed.\n");                        /* global block unlock failed */
           
            return 1;                                                                            /* return error */
        }
    }
    
    return 0;                                                                                    /* success return 0 */
}

/**
 * @brief     set the read parameters
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] dummy is the qspi read dummy
 * @param[in] length is the qspi read wrap length
 * @return    status code
 *            - 0 success
 *            - 1 set read parameters failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 spi interface can't use this function
 * @note      none
 *            
 *            Set Read Parameters (C0h) 是一个 可编程的读参数配置指令，主要用于 QPI 模式（Quad Peripheral Interface mode），用来设置以下两个重要的参数：
 *            
 *            “Dummy Clocks” 的数量：
 *            Dummy Clocks 是在读取操作中，设备在发送地址后需要等待的时钟周期，用于适应不同的读取速度。
 *            指令允许用户为以下指令设置 Dummy Clocks 的数量：
 *            Fast Read (0Bh)：快速读取指令。
 *            Fast Read Quad I/O (EBh)：四路快速读取指令。
 *            Burst Read with Wrap (0Ch)：带环绕的突发读取指令。
 *            默认值是 2 个 Dummy Clocks，但用户可以通过 C0h 指令重新设置，以满足不同的应用需求，例如更高的频率或更低的延迟。
 *            
 *            “Wrap Length” 的字节数量：
 *            Wrap Length 定义了 “Burst Read with Wrap (0Ch)” 指令的包裹长度，表示突发读取指令中数据的循环长度。
 *            默认值是 8 字节，但可以通过该指令进行修改。
 *            
 *            QPI 模式：
 *            该指令仅在 QPI 模式下可用。用户需要使用此指令在进入 QPI 模式后，手动配置 Dummy Clocks 和 Wrap Length。
 *            如果从 SPI 模式切换到 QPI 模式，必须在发送 0Bh, EBh 或 0Ch 指令之前重新设置 Dummy Clocks。
 * 
 *            SPI 模式：
 *            Standard SPI 模式不支持该指令。在 SPI、Dual SPI 和 Quad SPI 模式下，各种快速读取指令（如 0Bh、EBh）的 Dummy Clocks 是固定的，无法更改。
 *            Wrap Length 由 Set Burst with Wrap (77h) 指令中的 W5-4 位配置。
 * 
 *            在设备上电或复位后：
 *            Wrap Length：默认值为 8 字节。
 *            Dummy Clocks：默认值为 2 个周期。
 *            每次设备从 SPI 模式切换到 QPI 模式，必须重新通过 Set Read Parameters (C0h) 配置 Dummy Clocks，否则会导致读操作失败或性能下降。
 * 
 */
uint8_t w25q64_set_read_parameters(w25q64_handle_t *handle, w25q64_qspi_read_dummy_t dummy, w25q64_qspi_read_wrap_length_t length)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                                 /* check handle */
    {
        return 2;                                                                       /* return error */
    }   
    if (handle->inited != 1)                                                            /* check handle initialization */
    {
        return 3;                                                                       /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                       /* spi interface */
    {
        handle->debug_print("w25q64: spi interface can't use this function.\n");        /* spi interface can't use this function */
       
        return 4;                                                                       /* return error */
    }
    else
    {
        handle->param = (uint8_t)((dummy << 4) | (length << 0));                        /* set param */
        buf[0] = handle->param;                                                         /* set param */
        res = a_w25q64_qspi_write_read(handle, 0xC0, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0, (uint8_t *)buf, 1,
                                       NULL, 0x00, 4);                                  /* qspi write read */
        if (res != 0)                                                                   /* check result */
        {
            handle->debug_print("w25q64: set read parameters failed.\n");               /* set read parameters failed */
           
            return 5;                                                                   /* return error */
        }
        if (((buf[0] >> 4) & 0x03) == 0x00)                                             /* if 0x00 */
        {
            handle->dummy = 2;                                                          /* dummy 2 */
        }
        else if (((buf[0] >> 4) & 0x03) == 0x01)                                        /* if 0x01 */
        {
            handle->dummy = 4;                                                          /* dummy 4 */
        }
        else if (((buf[0] >> 4) & 0x03) == 0x02)                                        /* if 0x02 */
        {
            handle->dummy = 6;                                                          /* dummy 6 */
        }
        else                                                                            /* if 0x03 */
        {
            handle->dummy = 8;                                                          /* dummy 8 */
        }
    }
    
    return 0;                                                                           /* success return 0 */
}

/**
 * @brief     enter the qspi mode
 * @param[in] *handle points to a w25q64 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 enter qspi mode failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 qspi interface can't use this function
 * @note      none
 */
uint8_t w25q64_enter_qspi_mode(w25q64_handle_t *handle)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                                 /* check handle */
    {
        return 2;                                                                       /* return error */
    }   
    if (handle->inited != 1)                                                            /* check handle initialization */
    {
        return 3;                                                                       /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_QSPI)                                      /* qspi interface */
    {
        handle->debug_print("w25q64: qspi interface can't use this function.\n");       /* qspi interface can't use this function */
       
        return 4;                                                                       /* return error */
    }
    else
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_ENTER_QSPI_MODE, 1,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0, NULL, 0x00,
                                       NULL, 0x00, 0x00);                               /* qspi write read */
        if (res != 0)                                                                   /* check result */
        {
            handle->debug_print("w25q64: enter qspi mode failed.\n");                   /* enter qspi mode failed */
           
            return 1;                                                                   /* return error */
        }
        handle->delay_ms(10);                                                           /* delay 10 ms */
        buf[0] = handle->param;                                                         /* set param */
        res = a_w25q64_qspi_write_read(handle, 0xC0, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0, (uint8_t *)buf, 1,
                                       NULL, 0x00, 4);                                  /* qspi write read */
        if (res != 0)                                                                   /* check result */
        {
            handle->debug_print("w25q64: set read parameters failed.\n");               /* set read parameters failed */
           
            return 5;                                                                   /* return error */
        }
        if (((buf[0] >> 4) & 0x03) == 0x00)                                             /* if 0x00 */
        {
            handle->dummy = 2;                                                          /* dummy 2 */
        }
        else if (((buf[0] >> 4) & 0x03) == 0x01)                                        /* if 0x01 */
        {
            handle->dummy = 4;                                                          /* dummy 4 */
        }
        else if (((buf[0] >> 4) & 0x03) == 0x02)                                        /* if 0x02 */
        {
            handle->dummy = 6;                                                          /* dummy 6 */
        }
        else                                                                            /* if 0x03 */
        {
            handle->dummy = 8;                                                          /* dummy 8 */
        }
    }
    
    return 0;                                                                           /* success return 0 */
}

/**
 * @brief     exit the qspi mode
 * @param[in] *handle points to a w25q64 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 exit qspi mode failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 spi interface can't use this function
 * @note      none
 */
uint8_t w25q64_exit_qspi_mode(w25q64_handle_t *handle)
{
    uint8_t res;
    
    if (handle == NULL)                                                                 /* check handle */
    {
        return 2;                                                                       /* return error */
    }   
    if (handle->inited != 1)                                                            /* check handle initialization */
    {
        return 3;                                                                       /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                       /* spi interface */
    {
        handle->debug_print("w25q64: spi interface can't use this function.\n");        /* spi interface can't use this function */
       
        return 4;                                                                       /* return error */
    }
    else
    {
        res = a_w25q64_qspi_write_read(handle, 0xFF, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0, NULL, 0x00,
                                       NULL, 0x00, 0x00);                               /* qspi write read */
        if (res != 0)                                                                   /* check result */
        {
            handle->debug_print("w25q64: exit qspi mode failed.\n");                    /* exit qspi mode failed */
           
            return 1;                                                                   /* return error */
        }
    }
    
    return 0;                                                                           /* success return 0 */
}

/**
 * @brief     enable the reset
 * @param[in] *handle points to a w25q64 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 enable reset failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 * 
 *            W25Q64 支持标准/双/四串行外设接口 (SPI) 和四外设接口（QPI）。但SPI模式和QPI模式不能同时使用。 “enable QPI(38h)”
 *            指令是将器件从 SPI 模式切换到 QPI 模式的唯一方法。
 * 
 *            上电后，器件的默认状态为标准/双/四 SPI 模式。这提供了完整的向后兼容前几代华邦串行闪存。参见指令集表 1-3 列出了所有支持的 SPI 命令。
 *            为了将器件切换到 QPI 模式，Quad Enable 状态寄存器 2 中的 (QE) 位必须首先设置为 1，并且必须发出“启用 QPI (38h)”指令。
 *            如果 Quad Enable (QE) 位为 0，“Enable QPI (38h)”指令将被忽略，器件将保持在 SPI 模式下。
 *            有关 QPI 模式支持的所有命令，请参阅指令集表 4。当器件从 SPI 模式切换到 QPI 模式时，现有的写使能和编程/擦除暂停状态，包裹长度设置将保持不变。
 */
uint8_t w25q64_enable_reset(w25q64_handle_t *handle)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                              /* check handle */
    {
        return 2;                                                                    /* return error */
    }   
    if (handle->inited != 1)                                                         /* check handle initialization */
    {
        return 3;                                                                    /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                    /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                       /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_ENABLE_RESET, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                           NULL, 0x00, 0x00);                        /* qspi write read */
            if (res != 0)                                                            /* check result */
            {
                handle->debug_print("w25q64: enable reset failed.\n");               /* enable reset failed */
               
                return 1;                                                            /* return error */
            }
        }
        else                                                                         /* single spi */
        {
            buf[0] = W25QXX_COMMAND_ENABLE_RESET;                                    /* enable reset command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf,
                                          1, NULL, 0);                               /* spi write read */
            if (res != 0)                                                            /* check result */
            {
                handle->debug_print("w25q64: enable reset failed.\n");               /* enable reset failed */
               
                return 1;                                                            /* return error */
            }
        }
    }
    else                                                                             /* qspi interface */
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_ENABLE_RESET, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0, NULL, 0x00,
                                       NULL, 0x00, 0x00);                            /* qspi write read */
        if (res != 0)                                                                /* check result */
        {
            handle->debug_print("w25q64: enable reset failed.\n");                   /* enable reset failed */
           
            return 1;                                                                /* return error */
        }
    }
    
    return 0;                                                                        /* success return 0 */
}

/**
 * @brief     reset the device
 * @param[in] *handle points to a w25q64 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 reset device failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note      none
 * 
 *            由于封装较小且引脚数量限制，W25Q64 提供了软件复位指令，而不是专用的 RESET 引脚。
 *            一旦接受复位指令，任何正在进行的内部操作都将终止，器件将返回到默认的上电状态，并丢失所有当前的易失性设置
 *            例如易失性状态寄存器位、写使能锁存器 (WEL) 状态、编程/擦除暂停状态、读取参数设置（P7-P0）、连续读取模式位设置（M7-M0）和换行位设置（W6-W4）。   “启用复位(66h)”和“复位(99h)”指令可以在SPI 模式或QPI 模式下发出。为避免意外复位，两条指令必须按顺序发出。 “Enable Reset (66h)”命令之后除“Reset (99h)”之外的任何其他命令都将禁用“Reset Enable”状态。需要新的“Enable Reset (66h)”和“Reset (99h)”序列来重置器件。一旦器件接受复位命令，器件将花费大约 tRST=30us 的时间进行复位。在此期间，不会接受任何命令。
 *            当器件接受复位命令序列时，如果正在进行或暂停的内部擦除或编程操作，则可能会发生数据损坏。
 *            建议在发出复位命令序列之前检查状态寄存器中的 BUSY 位和 SUS 位。
 */
uint8_t w25q64_reset_device(w25q64_handle_t *handle)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                              /* check handle */
    {
        return 2;                                                                    /* return error */
    }   
    if (handle->inited != 1)                                                         /* check handle initialization */
    {
        return 3;                                                                    /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                    /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                       /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_RESET_DEVICE, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                           NULL, 0x00, 0x00);                        /* qspi write read */
            if (res != 0)                                                            /* check result */
            {
                handle->debug_print("w25q64: reset device failed.\n");               /* reset device failed */
               
                return 1;                                                            /* return error */
            }
        }
        else                                                                         /* single spi */
        {
            buf[0] = W25QXX_COMMAND_RESET_DEVICE;                                    /* reset device command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf,
                                          1, NULL, 0);                               /* spi write read */
            if (res != 0)                                                            /* check result */
            {
                handle->debug_print("w25q64: reset device failed.\n");               /* reset device failed */
               
                return 1;                                                            /* return error */
            }
        }
    }
    else                                                                             /* qspi interface */
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_RESET_DEVICE, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0, NULL, 0x00,
                                       NULL, 0x00, 0x00);                            /* qspi write read */
        if (res != 0)                                                                /* check result */
        {
            handle->debug_print("w25q64: reset device failed.\n");                   /* reset device failed */
           
            return 1;                                                                /* return error */
        }
    }
    
    return 0;                                                                        /* success return 0 */
}

/**
 * @brief      get the unique id
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[out] *id points to an id buffer
 * @return     status code
 *             - 0 success
 *             - 1 get the unique id failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 address mode is invalid
 *             - 5 qspi can't use this function
 * @note       none
 */
uint8_t w25q64_get_unique_id(w25q64_handle_t *handle, uint8_t id[8])
{
    uint8_t res;
    uint8_t buf[6];
    
    if (handle == NULL)                                                                                           /* check handle */
    {
        return 2;                                                                                                 /* return error */
    }   
    if (handle->inited != 1)                                                                                      /* check handle initialization */
    {
        return 3;                                                                                                 /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                                 /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                                    /* enable dual quad spi */
        {
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                               /* 3 address mode */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_UNIQUE_ID, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               4 * 8, NULL, 0x00,
                                              (uint8_t *)id, 8, 1);                                               /* qspi write read */
                if (res != 0)                                                                                     /* check result */
                {
                    handle->debug_print("w25q64: read unique id failed.\n");                                      /* read unique id failed */
                   
                    return 1;                                                                                     /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_UNIQUE_ID, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               5 * 8, NULL, 0x00,
                                              (uint8_t *)id, 8, 1);                                               /* qspi write read */
                if (res != 0)                                                                                     /* check result */
                {
                    handle->debug_print("w25q64: read unique id failed.\n");                                      /* read unique id failed */
                   
                    return 1;                                                                                     /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                        /* address mode is invalid */
               
                return 4;                                                                                         /* return error */
            }
        }
        else                                                                                                      /* single spi */
        {
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                               /* 3 address mode */
            {
                buf[0] = W25QXX_COMMAND_READ_UNIQUE_ID;                                                           /* read unique id command */
                buf[1] = 0x00;                                                                                    /* dummy */
                buf[2] = 0x00;                                                                                    /* dummy */
                buf[3] = 0x00;                                                                                    /* dummy */
                buf[4] = 0x00;                                                                                    /* dummy */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 5, (uint8_t *)id, 8);                       /* spi write read */
                if (res != 0)                                                                                     /* check result */
                {
                    handle->debug_print("w25q64: read unique id failed.\n");                                      /* read unique id failed */
                   
                    return 1;                                                                                     /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                buf[0] = W25QXX_COMMAND_READ_UNIQUE_ID;                                                           /* read unique id command */
                buf[1] = 0x00;                                                                                    /* dummy */
                buf[2] = 0x00;                                                                                    /* dummy */
                buf[3] = 0x00;                                                                                    /* dummy */
                buf[4] = 0x00;                                                                                    /* dummy */
                buf[5] = 0x00;                                                                                    /* dummy */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 6, (uint8_t *)id, 8);                       /* spi write read */
                if (res != 0)                                                                                     /* check result */
                {
                    handle->debug_print("w25q64: read unique id failed.\n");                                      /* read unique id failed */
                   
                    return 1;                                                                                     /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                        /* address mode is invalid */
               
                return 4;                                                                                         /* return error */
            }
        }
    }
    else                                                                                                          /* qspi interface */
    {
        handle->debug_print("w25q64: qspi can't use this function.\n");                                           /* qspi can't use this function */
       
        return 5;                                                                                                 /* return error */
    }
    
    return 0;                                                                                                     /* success return 0 */
}

/**
 * @brief      get the sfdp
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[out] *sfdp points to an sfdp buffer
 * @return     status code
 *             - 0 success
 *             - 1 get the sfdp failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 qspi can't use this function
 * @note       none
 * 
 *             W25Q64 具有 256 字节串行闪存可发现参数 (SFDP) 寄存器，其中包含有关器件配置、可用指令和其他功能的信息。
 *             SFDP 参数存储在一个或多个参数识别（PID）表中。目前仅指定了一张 PID 表，但将来可能会添加更多。
 *             读取 SFDP 寄存器指令与最初于 2010 年为 PC 和其他应用程序建立的 SFDP 标准以及 2011 年发布的 JEDEC 标准 JESD216 兼容。
 *             大多数华邦 SpiFlash 存储器在 2011 年 6 月之后发货（日期代码 1124 及以后）支持适用数据表中指定的 SFDP 功能。
 *             读取 SFDP 指令通过将 /CS 引脚驱动为低电平并将指令代码“5Ah”移入 DI 引脚（后跟 24 位地址 (A23-A0)(1)）来启动。
 *             在 SFDP 寄存器内容在第 40 个 CLK 下降沿移出之前，还需要 8 个“虚拟”时钟，首先是最高有效位 (MSB)，如图 34 所示。
 *             有关 SFDP 寄存器值和说明，请参阅 Winbond SFDP 定义表的应用说明。
 */
uint8_t w25q64_get_sfdp(w25q64_handle_t *handle, uint8_t sfdp[256])
{
    uint8_t res;
    uint8_t buf[5];
    
    if (handle == NULL)                                                                       /* check handle */
    {
        return 2;                                                                             /* return error */
    }   
    if (handle->inited != 1)                                                                  /* check handle initialization */
    {
        return 3;                                                                             /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                             /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle,
                                           W25QXX_COMMAND_READ_SFDP_REGISTER, 1,
                                           0x00000000, 1, 3,
                                           0x00000000, 0x00, 0x00,
                                           8, NULL, 0x00,
                                          (uint8_t *)sfdp, 256, 1);                           /* qspi write read */
            if (res != 0)                                                                     /* check result */
            {
                handle->debug_print("w25q64: read unique id failed.\n");                      /* read unique id failed */
               
                return 1;                                                                     /* return error */
            }
        }
        else                                                                                  /* single spi */
        {
            buf[0] = W25QXX_COMMAND_READ_SFDP_REGISTER;                                       /* read sfdp command */
            buf[1] = 0x00;                                                                    /* 0x00 */
            buf[2] = 0x00;                                                                    /* 0x00 */
            buf[3] = 0x00;                                                                    /* 0x00 */
            buf[4] = 0x00;                                                                    /* dummy */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 5,
                                         (uint8_t *)sfdp, 256);                               /* spi write read */
            if (res != 0)                                                                     /* check result */
            {
                handle->debug_print("w25q64: get sfdp failed.\n");                            /* get sfdp failed */
               
                return 1;                                                                     /* return error */
            }
        }
    }
    else                                                                                      /* qspi interface */
    {
        handle->debug_print("w25q64: qspi can't use this function.\n");                       /* qspi can't use this function */
       
        return 4;                                                                             /* return error */
    }
    
    return 0;                                                                                 /* success return 0 */
}

/**
 * @brief     erase the security register
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] num is the security register number
 * @return    status code
 *            - 0 success
 *            - 1 erase security register failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 address mode is invalid
 *            - 5 qspi can't use this function
 *            - 6 erase security register timeout
 * @note      none
 */
uint8_t w25q64_erase_security_register(w25q64_handle_t *handle, w25q64_security_register_t num)
{
    uint8_t res;
    uint8_t status;
    uint32_t timeout;
    uint8_t buf[5];
    
    if (handle == NULL)                                                                                       /* check handle */
    {
        return 2;                                                                                             /* return error */
    }   
    if (handle->inited != 1)                                                                                  /* check handle initialization */
    {
        return 3;                                                                                             /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                             /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                                /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle,
                                           W25QXX_COMMAND_WRITE_ENABLE, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                                 /* qspi write read */
            if (res != 0)                                                                                     /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                        /* write enable failed */
               
                return 1;                                                                                     /* return error */
            }
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                           /* 3 address mode */
            {
                res = a_w25q64_qspi_write_read(handle,
                                               W25QXX_COMMAND_ERASE_SECURITY_REGISTER, 1,
                                               num << 8, 1, 3,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                             /* qspi write read */
                if (res != 0)                                                                                 /* check result */
                {
                    handle->debug_print("w25q64: erase security register failed.\n");                         /* erase security register failed */
                   
                    return 1;                                                                                 /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                res = a_w25q64_qspi_write_read(handle,
                                               W25QXX_COMMAND_ERASE_SECURITY_REGISTER, 1,
                                               num << 8, 1, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                             /* qspi write read */
                if (res != 0)                                                                                 /* check result */
                {
                    handle->debug_print("w25q64: erase security register failed.\n");                         /* erase security register failed */
                   
                    return 1;                                                                                 /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                    /* address mode is invalid */
               
                return 4;                                                                                     /* return error */
            }
            
            timeout = 100 * 100;                                                                              /* max 1000 ms */
            while (timeout != 0)                                                                              /* check timeout */
            {
                res = a_w25q64_qspi_write_read(handle,
                                               W25QXX_COMMAND_READ_STATUS_REG1, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                              (uint8_t *)&status, 1, 1);                                      /* qspi write read */
                if (res != 0)                                                                                 /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                                     /* get status1 failed */
                   
                    return 1;                                                                                 /* return error */
                }
                if ((status & 0x01) == 0x00)                                                                  /* check status */
                {
                    break;                                                                                    /* break */
                }
                timeout--;                                                                                    /* timeout-- */
                handle->delay_us(10);                                                                         /* delay 10 us */
            }
            if (timeout == 0)
            {
                handle->debug_print("w25q64: erase security register timeout.\n");                            /* erase security register timeout */
               
                return 6;                                                                                     /* return error */
            }
        }
        else                                                                                                  /* single spi */
        {
            buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                             /* write enable command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                                /* spi write read */
            if (res != 0)                                                                                     /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                        /* write enable failed */
               
                return 1;                                                                                     /* return error */
            }
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                           /* 3 address mode */
            {
                buf[0] = W25QXX_COMMAND_ERASE_SECURITY_REGISTER;                                              /* erase security register command */
                buf[1] = 0x00;                                                                                /* 0x00 */
                buf[2] = num;                                                                                 /* num */
                buf[3] = 0x00;                                                                                /* 0x00 */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 4, NULL, 0);                            /* spi write read */
                if (res != 0)                                                                                 /* check result */
                {
                    handle->debug_print("w25q64: erase security register failed.\n");                         /* erase security register failed */
                   
                    return 1;                                                                                 /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                buf[0] = W25QXX_COMMAND_ERASE_SECURITY_REGISTER;                                              /* erase security register command */
                buf[1] = 0x00;                                                                                /* 0x00 */
                buf[2] = 0x00;                                                                                /* 0x00 */
                buf[3] = num;                                                                                 /* num */
                buf[4] = 0x00;                                                                                /* 0x00 */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 5, NULL, 0);                            /* spi write read */
                if (res != 0)                                                                                 /* check result */
                {
                    handle->debug_print("w25q64: erase security register failed.\n");                         /* erase security register failed */
                   
                    return 1;                                                                                 /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                    /* address mode is invalid */
               
                return 4;                                                                                     /* return error */
            }
            
            timeout = 100 * 100;                                                                              /* max 1000 ms */
            while (timeout != 0)                                                                              /* check timeout */
            {
                buf[0] = W25QXX_COMMAND_READ_STATUS_REG1;                                                     /* read status1 command */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, (uint8_t *)&status, 1);              /* spi write read */
                if (res != 0)                                                                                 /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                                     /* get status1 failed */
                   
                    return 1;                                                                                 /* return error */
                }
                if ((status & 0x01) == 0x00)                                                                  /* check status */
                {
                    break;                                                                                    /* break */
                }
                timeout--;                                                                                    /* timeout-- */
                handle->delay_us(10);                                                                         /* delay 10 us */
            }
            if (timeout == 0)
            {
                handle->debug_print("w25q64: erase security register timeout.\n");                            /* erase security register timeout */
               
                return 6;                                                                                     /* return error */
            }
        }
    }
    else                                                                                                      /* qspi interface */
    {
        handle->debug_print("w25q64: qspi can't use this function.\n");                                       /* qspi can't use this function */
       
        return 5;                                                                                             /* return error */
    }
    
    return 0;                                                                                                 /* success return 0 */
}

/**
 * @brief     program the security register
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] num is the security register number
 * @param[in] *data points to a data buffer
 * @return    status code
 *            - 0 success
 *            - 1 program security register failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 address mode is invalid
 *            - 5 qspi can't use this function
 *            - 6 program security register timeout
 * @note      none
 */
uint8_t w25q64_program_security_register(w25q64_handle_t *handle, w25q64_security_register_t num, uint8_t data[256])
{
    uint8_t res;
    uint8_t status;
    uint32_t timeout;
    uint8_t buf[5];
    
    if (handle == NULL)                                                                                       /* check handle */
    {
        return 2;                                                                                             /* return error */
    }   
    if (handle->inited != 1)                                                                                  /* check handle initialization */
    {
        return 3;                                                                                             /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                             /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                                /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle,
                                           W25QXX_COMMAND_WRITE_ENABLE, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                                 /* qspi write read */
            if (res != 0)                                                                                     /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                        /* write enable failed */
               
                return 1;                                                                                     /* return error */
            }
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                           /* 3 address mode */
            {
                res = a_w25q64_qspi_write_read(handle,
                                               W25QXX_COMMAND_PROGRAM_SECURITY_REGISTER, 1,
                                               num << 8, 1, 3,
                                               0x00000000, 0x00, 0x00,
                                               0x00, data, 256,
                                               NULL, 0x00, 1);                                                /* qspi write read */
                if (res != 0)                                                                                 /* check result */
                {
                    handle->debug_print("w25q64: program security register failed.\n");                       /* program security register failed */
                   
                    return 1;                                                                                 /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                res = a_w25q64_qspi_write_read(handle,
                                               W25QXX_COMMAND_PROGRAM_SECURITY_REGISTER, 1,
                                               num << 8, 1, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00, data, 256,
                                               NULL, 0x00, 1);                                                /* qspi write read */
                if (res != 0)                                                                                 /* check result */
                {
                    handle->debug_print("w25q64: program security register failed.\n");                       /* program security register failed */
                   
                    return 1;                                                                                 /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                    /* address mode is invalid */
               
                return 4;                                                                                     /* return error */
            }
            
            timeout = 3 * 100;                                                                                /* max 3 ms */
            while (timeout != 0)                                                                              /* check timeout */
            {
                res = a_w25q64_qspi_write_read(handle,
                                               W25QXX_COMMAND_READ_STATUS_REG1, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                              (uint8_t *)&status, 1, 1);                                      /* qspi write read */
                if (res != 0)                                                                                 /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                                     /* get status1 failed */
                   
                    return 1;                                                                                 /* return error */
                }
                if ((status & 0x01) == 0x00)                                                                  /* check status */
                {
                    break;                                                                                    /* break */
                }
                timeout--;                                                                                    /* timeout-- */
                handle->delay_us(10);                                                                         /* delay 10 us */
            }
            if (timeout == 0)
            {
                handle->debug_print("w25q64: program security register timeout.\n");                          /* program security register timeout */
               
                return 6;                                                                                     /* return error */
            }
        }
        else                                                                                                  /* single spi */
        {
            buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                             /* write enable command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                                /* spi write read */
            if (res != 0)                                                                                     /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                        /* write enable failed */
               
                return 1;                                                                                     /* return error */
            }
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                           /* 3 address mode */
            {
                handle->buf[0] = W25QXX_COMMAND_PROGRAM_SECURITY_REGISTER;                                    /* program security register command */
                handle->buf[1] = 0x00;                                                                        /* 0x00 */
                handle->buf[2] = num;                                                                         /* num */
                handle->buf[3] = 0x00;                                                                        /* 0x00 */
                memcpy(&handle->buf[4], data, 256);                                                           /* copy data */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)handle->buf, 260, NULL, 0);                  /* spi write read */
                if (res != 0)                                                                                 /* check result */
                {
                    handle->debug_print("w25q64: program security register failed.\n");                       /* program security register failed */
                   
                    return 1;                                                                                 /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                handle->buf[0] = W25QXX_COMMAND_PROGRAM_SECURITY_REGISTER;                                    /* program security register command */
                handle->buf[1] = 0x00;                                                                        /* 0x00 */
                handle->buf[2] = 0x00;                                                                        /* 0x00 */
                handle->buf[3] = num;                                                                         /* num */
                handle->buf[4] = 0x00;                                                                        /* 0x00 */
                memcpy(&handle->buf[5], data, 256);                                                           /* copy data */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)handle->buf, 261, NULL, 0);                  /* spi write read */
                if (res != 0)                                                                                 /* check result */
                {
                    handle->debug_print("w25q64: program security register failed.\n");                       /* program security register failed */
                   
                    return 1;                                                                                 /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                    /* address mode is invalid */
               
                return 4;                                                                                     /* return error */
            }
            
            timeout = 3 * 100;                                                                                /* max 3 ms */
            while (timeout != 0)                                                                              /* check timeout */
            {
                buf[0] = W25QXX_COMMAND_READ_STATUS_REG1;                                                     /* read status1 command */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, (uint8_t *)&status, 1);              /* spi write read */
                if (res != 0)                                                                                 /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                                     /* get status1 failed */
                   
                    return 1;                                                                                 /* return error */
                }
                if ((status & 0x01) == 0x00)                                                                  /* check status */
                {
                    break;                                                                                    /* break */
                }
                timeout--;                                                                                    /* timeout-- */
                handle->delay_us(10);                                                                         /* delay 10 us */
            }
            if (timeout == 0)
            {
                handle->debug_print("w25q64: program security register timeout.\n");                          /* program security register timeout */
               
                return 6;                                                                                     /* return error */
            }
        }
    }
    else                                                                                                      /* qspi interface */
    {
        handle->debug_print("w25q64: qspi can't use this function.\n");                                       /* qspi can't use this function */
       
        return 5;                                                                                             /* return error */
    }
    
    return 0;                                                                                                 /* success return 0 */
}

/**
 * @brief      read the security register
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[in]  num is the security register number
 * @param[out] *data points to a data buffer
 * @return     status code
 *             - 0 success
 *             - 1 read security register failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 address mode is invalid
 *             - 5 qspi can't use this function
 *             - 6 program security register timeout
 * @note       none
 */
uint8_t w25q64_read_security_register(w25q64_handle_t *handle, w25q64_security_register_t num, uint8_t data[256])
{
    uint8_t res;
    uint8_t buf[6];
    
    if (handle == NULL)                                                                                       /* check handle */
    {
        return 2;                                                                                             /* return error */
    }   
    if (handle->inited != 1)                                                                                  /* check handle initialization */
    {
        return 3;                                                                                             /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                             /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                                /* enable dual quad spi */
        {
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                           /* 3 address mode */
            {
                res = a_w25q64_qspi_write_read(handle,
                                               W25QXX_COMMAND_READ_SECURITY_REGISTER, 1,
                                               num << 8, 1, 3,
                                               0x00000000, 0x00, 0x00,
                                               8, NULL, 0x00,
                                               data, 256, 1);                                                 /* qspi write read */
                if (res != 0)                                                                                 /* check result */
                {
                    handle->debug_print("w25q64: read security register failed.\n");                          /* read security register failed */
                   
                    return 1;                                                                                 /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))       /* 4 address mode */
            {
                res = a_w25q64_qspi_write_read(handle,
                                               W25QXX_COMMAND_READ_SECURITY_REGISTER, 1,
                                               num << 8, 1, 4,
                                               0x00000000, 0x00, 0x00,
                                               8, NULL, 0x00,
                                               data, 256, 1);                                                 /* qspi write read */
                if (res != 0)                                                                                 /* check result */
                {
                    handle->debug_print("w25q64: read security register failed.\n");                          /* read security register failed */
                   
                    return 1;                                                                                 /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                    /* address mode is invalid */
               
                return 4;                                                                                     /* return error */
            }
        }
        else                                                                                                  /* single spi */
        {
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                           /* 3 address mode */
            {
                buf[0] = W25QXX_COMMAND_READ_SECURITY_REGISTER;                                               /* read security register command */
                buf[1] = 0x00;                                                                                /* 0x00 */
                buf[2] = num;                                                                                 /* num */
                buf[3] = 0x00;                                                                                /* 0x00 */
                buf[4] = 0x00;                                                                                /* dummy */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 5, data, 256);                          /* spi write read */
                if (res != 0)                                                                                 /* check result */
                {
                    handle->debug_print("w25q64: read security register failed.\n");                          /* read security register failed */
                   
                    return 1;                                                                                 /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                buf[0] = W25QXX_COMMAND_READ_SECURITY_REGISTER;                                               /* read security register command */
                buf[1] = 0x00;                                                                                /* 0x00 */
                buf[2] = 0x00;                                                                                /* 0x00 */
                buf[3] = num;                                                                                 /* num */
                buf[4] = 0x00;                                                                                /* 0x00 */
                buf[5] = 0x00;                                                                                /* dummy */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 6, data, 256);                          /* spi write read */
                if (res != 0)                                                                                 /* check result */
                {
                    handle->debug_print("w25q64: read security register failed.\n");                          /* read security register failed */
                   
                    return 1;                                                                                 /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                    /* address mode is invalid */
               
                return 4;                                                                                     /* return error */
            }
        }
    }
    else                                                                                                      /* qspi interface */
    {
        handle->debug_print("w25q64: qspi can't use this function.\n");                                       /* qspi can't use this function */
       
        return 5;                                                                                             /* return error */
    }
    
    return 0;                                                                                                 /* success return 0 */
}

/**
 * @brief      read only in the spi interface
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[in]  addr is the read address
 * @param[out] *data points to a data buffer
 * @param[in]  len is the data length
 * @return     status code
 *             - 0 success
 *             - 1 only spi read failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 address mode is invalid
 *             - 5 only spi interface can use this function
 * @note       none
 * 
 *             读取数据指令允许从内存顺序读取一个或多个数据字节。
 *             该指令是通过将 /CS引脚驱动到较低的，然后将指令代码“ 03H”转移到 DI 引脚中。
 *             代码和地址位在CLK PIN的上升沿锁定。收到地址后，首先要以最重要的位（MSB）在CLK的下降沿的从 DO 引脚上移出地址内存位置的数据字节。
 *             在允许连续的数据流移动后，将地址自动递增到下一个较高的地址。这意味着只要时钟继续，就可以使用单个指令访问整个内存。
 *             该指令是通过驾驶 /CS高完成的。
 *             读取数据指令序列如图10所示。如果在擦除，程序或写入周期正在进行（BUSY = 1）时发出了读取数据指令，则忽略了指令，并且不会对当前周期产生任何影响。
 *             读取数据指令允许时钟速率从D.C.到最大FR（请参阅AC电气特性）。
 *             
 *             仅在标准SPI模式下支持读取数据（03H）指令。
 */
uint8_t w25q64_only_spi_read(w25q64_handle_t *handle, uint32_t addr, uint8_t *data, uint32_t len)
{
    uint8_t res;
    uint8_t buf[5];
    
    if (handle == NULL)                                                                                   /* check handle */
    {
        return 2;                                                                                         /* return error */
    }   
    if (handle->inited != 1)                                                                              /* check handle initialization */
    {
        return 3;                                                                                         /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                         /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                            /* enable dual quad spi */
        {
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                       /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                              /* >128Mb */
                {
                    res = a_w25q64_qspi_write_read(handle,
                                                   W25QXX_COMMAND_WRITE_ENABLE, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00, NULL, 0x00,
                                                   NULL, 0x00, 0x00);                                     /* qspi write read */
                    if (res != 0)                                                                         /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                            /* write enable failed */
                       
                        return 1;                                                                         /* return error */
                    }
                    buf[0] = (addr >> 24) & 0xFF;                                                         /* 31 - 24 bits */
                    res = a_w25q64_qspi_write_read(handle,
                                                   0xC5, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00, (uint8_t *)buf, 1,
                                                   NULL, 0x00, 1);                                        /* qspi write read */
                    if (res != 0)                                                                         /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");            /* write extended addr register failed */
                       
                        return 1;                                                                         /* return error */
                    }
                    
                }
                res = a_w25q64_qspi_write_read(handle,
                                               W25QXX_COMMAND_READ_DATA, 1,
                                               addr, 1, 3,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               data, len, 1);                                             /* qspi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: only spi read failed.\n");                               /* only spi read failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && 
                     (handle->type >= W25Q256))                                                           /* check address mode */
            {
                res = a_w25q64_qspi_write_read(handle,
                                               W25QXX_COMMAND_READ_DATA, 1,
                                               addr, 1, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               data, len, 1);                                             /* qspi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: only spi read failed.\n");                               /* only spi read failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                /* address mode is invalid */
               
                return 4;                                                                                 /* return error */
            }
        }
        else                                                                                              /* single spi */
        {
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                       /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                              /* >128Mb */
                {
                    buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                 /* write enable command */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                    /* spi write read */
                    if (res != 0)                                                                         /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                            /* write enable failed */
                       
                        return 1;                                                                         /* return error */
                    }
                    buf[0] = 0xC5;                                                                        /* write extended addr register command */
                    buf[1] = (addr >> 24) & 0xFF;                                                         /* 31 - 24 bits */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 2, NULL, 0);                    /* spi write read */
                    if (res != 0)                                                                         /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");            /* write extended addr register failed */
                       
                        return 1;                                                                         /* return error */
                    }
                }
                buf[0] = W25QXX_COMMAND_READ_DATA;                                                        /* only spi read command */
                buf[1] = (addr >> 16) & 0xFF;                                                             /* 23 - 16 bits */
                buf[2] = (addr >> 8) & 0xFF;                                                              /* 15 - 8  bits */
                buf[3] = (addr >> 0) & 0xFF;                                                              /* 7 - 0 bits */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 4, (uint8_t *)data, (uint32_t)len); /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: only spi read failed.\n");                               /* only spi read failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && 
                     (handle->type >= W25Q256))                                                           /* check address mode */
            {
                buf[0] = W25QXX_COMMAND_READ_DATA;                                                        /* only spi read command */
                buf[1] = (addr >> 24) & 0xFF;                                                             /* 31 - 24 bits */
                buf[2] = (addr >> 16) & 0xFF;                                                             /* 23 - 16 bits */
                buf[3] = (addr >> 8) & 0xFF;                                                              /* 15 - 8  bits */
                buf[4] = (addr >> 0) & 0xFF;                                                              /* 7 - 0 bits */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 5, (uint8_t *)data, (uint32_t)len); /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: only spi read failed.\n");                               /* only spi read failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                /* address mode is invalid */
               
                return 4;                                                                                 /* return error */
            }
        }
    }
    else
    {
        handle->debug_print("w25q64: only spi interface can use this function.\n");                       /* only spi interface can use this function */
       
        return 5;                                                                                         /* return error */
    }
    
    return 0;                                                                                             /* success return 0 */
}

/**
 * @brief      read in the fast mode
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[in]  addr is the read address
 * @param[out] *data points to a data buffer
 * @param[in]  len is the data length
 * @return     status code
 *             - 0 success
 *             - 1 fast read failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 address mode is invalid
 * @note       none
 */
uint8_t w25q64_fast_read(w25q64_handle_t *handle, uint32_t addr, uint8_t *data, uint32_t len)
{
    uint8_t res;
    uint8_t buf[6];
    
    if (handle == NULL)                                                                                   /* check handle */
    {
        return 2;                                                                                         /* return error */
    }   
    if (handle->inited != 1)                                                                              /* check handle initialization */
    {
        return 3;                                                                                         /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                         /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                            /* enable dual quad spi */
        {
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                       /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                              /* >128Mb */
                {
                    res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00, NULL, 0x00,
                                                   NULL, 0x00, 0x00);                                     /* qspi write read */
                    if (res != 0)                                                                         /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                            /* write enable failed */
                       
                        return 1;                                                                         /* return error */
                    }
                    buf[0] = (addr >> 24) & 0xFF;                                                         /* 31 - 24 bits */
                    res = a_w25q64_qspi_write_read(handle, 0xC5, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0, (uint8_t *)buf, 0x01,
                                                   NULL, 0x00, 1);                                        /* spi write read */
                    if (res != 0)                                                                         /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");            /* write extended addr register failed */
                       
                        return 1;                                                                         /* return error */
                    }
                }
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ, 1,
                                               addr, 1, 3,
                                               0x00000000, 0x00, 0x00,
                                               8, NULL, 0x00,
                                               data, len, 1);                                             /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: fast read failed.\n");                                   /* fast read failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ, 1,
                                               addr, 1, 4,
                                               0x00000000, 0x00, 0x00,
                                               8, NULL, 0x00,
                                               data, len, 1);                                             /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: fast read failed.\n");                                   /* fast read failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                /* address mode is invalid */
               
                return 4;                                                                                 /* return error */
            }
        }
        else                                                                                              /* single spi */
        {
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                       /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                              /* >128Mb */
                {
                    buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                 /* write enable command */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                    /* spi write read */
                    if (res != 0)                                                                         /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                            /* write enable failed */
                       
                        return 1;                                                                         /* return error */
                    }
                    buf[0] = 0xC5;                                                                        /* write extended addr register command */
                    buf[1] = (addr >> 24) & 0xFF;                                                         /* 31 - 24 bits */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 2, NULL, 0);                    /* spi write read */
                    if (res != 0)                                                                         /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");            /* write extended addr register failed */
                       
                        return 1;                                                                         /* return error */
                    }
                }
                buf[0] = W25QXX_COMMAND_FAST_READ;                                                        /* fast read command */
                buf[1] = (addr >> 16) & 0xFF;                                                             /* 23 - 16 bits */
                buf[2] = (addr >> 8) & 0xFF;                                                              /* 15 - 8  bits */
                buf[3] = (addr >> 0) & 0xFF;                                                              /* 7 - 0 bits */
                buf[4] = 0x00;                                                                            /* dummy */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 5, (uint8_t *)data, (uint32_t)len); /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: fast read failed.\n");                                   /* fast read failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE)
                     && (handle->type >= W25Q256))                                                        /* check address mode */
            {
                buf[0] = W25QXX_COMMAND_FAST_READ;                                                        /* fast read command */
                buf[1] = (addr >> 24) & 0xFF;                                                             /* 31 - 24 bits */
                buf[2] = (addr >> 16) & 0xFF;                                                             /* 23 - 16 bits */
                buf[3] = (addr >> 8) & 0xFF;                                                              /* 15 - 8  bits */
                buf[4] = (addr >> 0) & 0xFF;                                                              /* 7 - 0 bits */
                buf[5] = 0x00;                                                                            /* dummy */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 6, (uint8_t *)data, (uint32_t)len); /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: fast read failed.\n");                                   /* fast read failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                /* address mode is invalid */
               
                return 4;                                                                                 /* return error */
            }
        }
    }
    else                                                                                                  /* qspi interface */
    {
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                           /* 3 address mode */
        {
            if (handle->type >= W25Q256)                                                                  /* >128Mb */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                         /* qspi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: write enable failed.\n");                                /* write enable failed */
                   
                    return 1;                                                                             /* return error */
                }
                buf[0] = (addr >> 24) & 0xFF;                                                             /* 31 - 24 bits */
                res = a_w25q64_qspi_write_read(handle, 0xC5, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, (uint8_t *)buf, 0x01,
                                               NULL, 0x00, 4);                                            /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: write extended addr register failed.\n");                /* write extended addr register failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ, 4,
                                           addr, 4, 3,
                                           0x00000000, 0x00, 0x00,
                                           handle->dummy, NULL, 0x00,
                                           data, len, 4);                                                 /* spi write read */
            if (res != 0)                                                                                 /* check result */
            {
                handle->debug_print("w25q64: fast read failed.\n");                                       /* fast read failed */
               
                return 1;                                                                                 /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ, 4,
                                           addr, 4, 4,
                                           0x00000000, 0x00, 0x00,
                                           handle->dummy, NULL, 0x00,                                     /* spi write */
                                           data, len, 4);                                                 /* spi write read */
            if (res != 0)                                                                                 /* check result */
            {
                handle->debug_print("w25q64: fast read failed.\n");                                       /* fast read failed */
               
                return 1;                                                                                 /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                                    /* address mode is invalid */
           
            return 4;                                                                                     /* return error */
        }
    }
    
    return 0;                                                                                             /* success return 0 */
}

/**
 * @brief      read with dual output in the fast mode
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[in]  addr is the read address
 * @param[out] *data points to a data buffer
 * @param[in]  len is the data length
 * @return     status code
 *             - 0 success
 *             - 1 fast read dual output failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 address mode is invalid
 *             - 5 qspi can't use this function
 *             - 6 standard spi can't use this function failed
 * @note       none
 */
uint8_t w25q64_fast_read_dual_output(w25q64_handle_t *handle, uint32_t addr, uint8_t *data, uint32_t len)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                                                   /* check handle */
    {
        return 2;                                                                                         /* return error */
    }   
    if (handle->inited != 1)                                                                              /* check handle initialization */
    {
        return 3;                                                                                         /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                         /* spi interface */
    {
        if (handle->dual_quad_spi_enable == 0)                                                            /* check spi */
        {
            handle->debug_print("w25q64: standard spi can't use this function failed.\n");                /* standard spi can't use this function failed */
           
            return 6;                                                                                     /* return error */
        }
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                           /* 3 address mode */
        {
            if (handle->type >= W25Q256)                                                                  /* >128Mb */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                         /* qspi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: write enable failed.\n");                                /* write enable failed */
                   
                    return 1;                                                                             /* return error */
                }
                buf[0] = (addr >> 24) & 0xFF;                                                             /* 31 - 24 bits */
                res = a_w25q64_qspi_write_read(handle, 0xC5, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, (uint8_t *)buf, 0x01,
                                               NULL, 0x00, 1);                                            /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: write extended addr register failed.\n");                /* write extended addr register failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ_DUAL_OUTPUT, 1,
                                           addr, 1, 3,
                                           0x00000000, 0x00, 0x00,
                                           8, NULL, 0x00,                                                 /* spi write */
                                           data, len, 2);                                                 /* spi write read */
            if (res != 0)                                                                                 /* check result */
            {
                handle->debug_print("w25q64: fast read dual output failed.\n");                           /* fast read dual output failed */
               
                return 1;                                                                                 /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ_DUAL_OUTPUT, 1,
                                           addr, 1, 4,
                                           0x00000000, 0x00, 0x00,
                                           8, NULL, 0x00,                                                 /* spi write */
                                           data, len, 2);                                                 /* spi write read */
            if (res != 0)                                                                                 /* check result */
            {
                handle->debug_print("w25q64: fast read dual output failed.\n");                           /* fast read dual output failed */
               
                return 1;                                                                                 /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                                    /* address mode is invalid */
           
            return 4;                                                                                     /* return error */
        }
    }
    else
    {
        handle->debug_print("w25q64: qspi can't use this function.\n");                                   /* qspi can't use this function */
       
        return 5;                                                                                         /* return error */
    }
    
    return 0;                                                                                             /* success return 0 */
}

/**
 * @brief      read with quad output in the fast mode
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[in]  addr is the read address
 * @param[out] *data points to a data buffer
 * @param[in]  len is the data length
 * @return     status code
 *             - 0 success
 *             - 1 fast read quad output failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 address mode is invalid
 *             - 5 qspi can't use this function
 *             - 6 standard spi can't use this function failed
 * @note       none
 */
uint8_t w25q64_fast_read_quad_output(w25q64_handle_t *handle, uint32_t addr, uint8_t *data, uint32_t len)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                                                   /* check handle */
    {
        return 2;                                                                                         /* return error */
    }   
    if (handle->inited != 1)                                                                              /* check handle initialization */
    {
        return 3;                                                                                         /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                         /* spi interface */
    {
        if (handle->dual_quad_spi_enable == 0)                                                            /* check spi */
        {
            handle->debug_print("w25q64: standard spi can't use this function failed.\n");                /* standard spi can't use this function failed */
           
            return 6;                                                                                     /* return error */
        }
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                           /* 3 address mode */
        {
            if (handle->type >= W25Q256)                                                                  /* >128Mb */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                         /* qspi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: write enable failed.\n");                                /* write enable failed */
                   
                    return 1;                                                                             /* return error */
                }
                buf[0] = (addr >> 24) & 0xFF;                                                             /* 31 - 24 bits */
                res = a_w25q64_qspi_write_read(handle, 0xC5, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, (uint8_t *)buf, 0x01,
                                               NULL, 0x00, 1);                                            /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: write extended addr register failed.\n");                /* write extended addr register failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ_QUAD_OUTPUT, 1,
                                           addr, 1, 3,
                                           0x00000000, 0x00, 0x00,
                                           8, NULL, 0x00,                                                 /* spi write */
                                           data, len, 4);                                                 /* spi write read */
            if (res != 0)                                                                                 /* check result */
            {
                handle->debug_print("w25q64: fast read quad output failed.\n");                           /* fast read quad output failed */
               
                return 1;                                                                                 /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ_QUAD_OUTPUT, 1,
                                           addr, 1, 4,
                                           0x00000000, 0x00, 0x00,
                                           8, NULL, 0x00,                                                 /* spi write */
                                           data, len, 4);                                                 /* spi write read */
            if (res != 0)                                                                                 /* check result */
            {
                handle->debug_print("w25q64: fast read quad output failed.\n");                           /* fast read quad output failed */
               
                return 1;                                                                                 /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                                    /* address mode is invalid */
           
            return 4;                                                                                     /* return error */
        }
    }
    else
    {
        handle->debug_print("w25q64: qspi can't use this function.\n");                                   /* qspi can't use this function */
       
        return 5;                                                                                         /* return error */
    }
    
    return 0;                                                                                             /* success return 0 */
}

/**
 * @brief      read with dual io in the fast mode
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[in]  addr is the read address
 * @param[out] *data points to a data buffer
 * @param[in]  len is the data length
 * @return     status code
 *             - 0 success
 *             - 1 fast read dual io failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 address mode is invalid
 *             - 5 qspi can't use this function
 *             - 6 standard spi can't use this function failed
 * @note       none
 */
uint8_t w25q64_fast_read_dual_io(w25q64_handle_t *handle, uint32_t addr, uint8_t *data, uint32_t len)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                                                   /* check handle */
    {
        return 2;                                                                                         /* return error */
    }   
    if (handle->inited != 1)                                                                              /* check handle initialization */
    {
        return 3;                                                                                         /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                         /* spi interface */
    {
        if (handle->dual_quad_spi_enable == 0)                                                            /* check spi */
        {
            handle->debug_print("w25q64: standard spi can't use this function failed.\n");                /* standard spi can't use this function failed */
           
            return 6;                                                                                     /* return error */
        }
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                           /* 3 address mode */
        {
            if (handle->type >= W25Q256)                                                                  /* >128Mb */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                         /* qspi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: write enable failed.\n");                                /* write enable failed */
                   
                    return 1;                                                                             /* return error */
                }
                buf[0] = (addr >> 24) & 0xFF;                                                             /* 31 - 24 bits */
                res = a_w25q64_qspi_write_read(handle, 0xC5, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, (uint8_t *)buf, 0x01,
                                               NULL, 0x00, 1);                                            /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: write extended addr register failed.\n");                /* write extended addr register failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ_DUAL_IO, 1,
                                           addr, 2, 3,
                                           0x000000FF, 2, 1,
                                           0, NULL, 0x00,                                                 /* spi write */
                                           data, len, 2);                                                 /* spi write read */
            if (res != 0)                                                                                 /* check result */
            {
                handle->debug_print("w25q64: fast read dual io failed.\n");                               /* fast read dual io failed */
               
                return 1;                                                                                 /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ_DUAL_IO, 1,
                                           addr, 2, 4,
                                           0x000000FF, 2, 1,
                                           0, NULL, 0x00,                                                 /* spi write */
                                           data, len, 2);                                                 /* spi write read */
            if (res != 0)                                                                                 /* check result */
            {
                handle->debug_print("w25q64: fast read dual io failed.\n");                               /* fast read io output failed */
               
                return 1;                                                                                 /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                                    /* address mode is invalid */
           
            return 4;                                                                                     /* return error */
        }
    }
    else
    {
        handle->debug_print("w25q64: qspi can't use this function.\n");                                   /* qspi can't use this function */
       
        return 5;                                                                                         /* return error */
    }
    
    return 0;                                                                                             /* success return 0 */
}

/**
 * @brief      read with quad io in the fast mode
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[in]  addr is the read address
 * @param[out] *data points to a data buffer
 * @param[in]  len is the data length
 * @return     status code
 *             - 0 success
 *             - 1 fast read quad io failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 address mode is invalid
 *             - 6 standard spi can't use this function failed
 * @note       none
 */
uint8_t w25q64_fast_read_quad_io(w25q64_handle_t *handle, uint32_t addr, uint8_t *data, uint32_t len)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                                                   /* check handle */
    {
        return 2;                                                                                         /* return error */
    }   
    if (handle->inited != 1)                                                                              /* check handle initialization */
    {
        return 3;                                                                                         /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                         /* spi interface */
    {
        if (handle->dual_quad_spi_enable == 0)                                                            /* check spi */
        {
            handle->debug_print("w25q64: standard spi can't use this function failed.\n");                /* standard spi can't use this function failed */
           
            return 6;                                                                                     /* return error */
        }
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                           /* 3 address mode */
        {
            if (handle->type >= W25Q256)                                                                  /* >128Mb */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                         /* qspi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: write enable failed.\n");                                /* write enable failed */
                   
                    return 1;                                                                             /* return error */
                }
                buf[0] = (addr >> 24) & 0xFF;                                                             /* 31 - 24 bits */
                res = a_w25q64_qspi_write_read(handle, 0xC5, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, (uint8_t *)buf, 0x01,
                                               NULL, 0x00, 1);                                            /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: write extended addr register failed.\n");                /* write extended addr register failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ_QUAD_IO, 1,
                                           addr, 4, 3,
                                           0x000000FF, 4, 1,
                                           4, NULL, 0x00,                                                 /* spi write */
                                           data, len, 4);                                                 /* spi write read */
            if (res != 0)                                                                                 /* check result */
            {
                handle->debug_print("w25q64: fast read quad io failed.\n");                               /* fast read quad io failed */
               
                return 1;                                                                                 /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ_QUAD_IO, 1,
                                           addr, 4, 4,
                                           0x000000FF, 4, 1,
                                           4, NULL, 0x00,                                                 /* spi write */
                                           data, len, 4);                                                 /* spi write read */
            if (res != 0)                                                                                 /* check result */
            {
                handle->debug_print("w25q64: fast read quad io failed.\n");                               /* fast quad io output failed */
               
                return 1;                                                                                 /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                                    /* address mode is invalid */
           
            return 4;                                                                                     /* return error */
        }
    }
    else
    {
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                           /* 3 address mode */
        {
            if (handle->type >= W25Q256)                                                                  /* >128Mb */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                         /* qspi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: write enable failed.\n");                                /* write enable failed */
                   
                    return 1;                                                                             /* return error */
                }
                buf[0] = (addr >> 24) & 0xFF;                                                             /* 31 - 24 bits */
                res = a_w25q64_qspi_write_read(handle, 0xC5, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, (uint8_t *)buf, 0x01,
                                               NULL, 0x00, 4);                                            /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: write extended addr register failed.\n");                /* write extended addr register failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ_QUAD_IO, 4,
                                           addr, 4, 3,
                                           0x000000FF, 4, 1,
                                           handle->dummy, NULL, 0x00,
                                           data, len, 4);                                                 /* spi write read */
            if (res != 0)                                                                                 /* check result */
            {
                handle->debug_print("w25q64: fast read quad io failed.\n");                               /* fast read quad io failed */
               
                return 1;                                                                                 /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ_QUAD_IO, 4,
                                           addr, 4, 4,
                                           0x000000FF, 4, 1,
                                           handle->dummy, NULL, 0x00,
                                           data, len, 4);                                                 /* spi write read */
            if (res != 0)                                                                                 /* check result */
            {
                handle->debug_print("w25q64: fast read quad io failed.\n");                               /* fast quad io output failed */
               
                return 1;                                                                                 /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                                    /* address mode is invalid */
           
            return 4;                                                                                     /* return error */
        }
    }
    
    return 0;                                                                                             /* success return 0 */
}

/**
 * @brief      word read with quad io
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[in]  addr is the read address
 * @param[out] *data points to a data buffer
 * @param[in]  len is the data length
 * @return     status code
 *             - 0 success
 *             - 1 word read quad io failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 address mode is invalid
 *             - 5 qspi can't use this function
 *             - 6 standard spi can't use this function failed
 * @note       none
 */
uint8_t w25q64_word_read_quad_io(w25q64_handle_t *handle, uint32_t addr, uint8_t *data, uint32_t len)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                                                   /* check handle */
    {
        return 2;                                                                                         /* return error */
    }   
    if (handle->inited != 1)                                                                              /* check handle initialization */
    {
        return 3;                                                                                         /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                         /* spi interface */
    {
        if (handle->dual_quad_spi_enable == 0)                                                            /* check spi */
        {
            handle->debug_print("w25q64: standard spi can't use this function failed.\n");                /* standard spi can't use this function failed */
           
            return 6;                                                                                     /* return error */
        }
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                           /* 3 address mode */
        {
            if (handle->type >= W25Q256)                                                                  /* >128Mb */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                         /* qspi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: write enable failed.\n");                                /* write enable failed */
                   
                    return 1;                                                                             /* return error */
                }
                buf[0] = (addr >> 24) & 0xFF;                                                             /* 31 - 24 bits */
                res = a_w25q64_qspi_write_read(handle, 0xC5, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, (uint8_t *)buf, 0x01,
                                               NULL, 0x00, 1);                                            /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: write extended addr register failed.\n");                /* write extended addr register failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WORD_READ_QUAD_IO, 1,
                                           addr, 4, 3,
                                           0x000000FF, 4, 1,
                                           2, NULL, 0x00,                                                 /* spi write */
                                           data, len, 4);                                                 /* spi write read */
            if (res != 0)                                                                                 /* check result */
            {
                handle->debug_print("w25q64: word read quad io failed.\n");                               /* word read quad io failed */
               
                return 1;                                                                                 /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WORD_READ_QUAD_IO, 1,
                                           addr, 4, 4,
                                           0x000000FF, 4, 1,
                                           2, NULL, 0x00,                                                 /* spi write */
                                           data, len, 4);                                                 /* spi write read */
            if (res != 0)                                                                                 /* check result */
            {
                handle->debug_print("w25q64: word read quad io failed.\n");                               /* word read quad io failed */
               
                return 1;                                                                                 /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                                    /* address mode is invalid */
           
            return 4;                                                                                     /* return error */
        }
    }
    else
    {
        handle->debug_print("w25q64: qspi can't use this function.\n");                                   /* qspi can't use this function */
       
        return 5;                                                                                         /* return error */
    }
    
    return 0;                                                                                             /* success return 0 */
}

/**
 * @brief      octal word read with quad io
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[in]  addr is the read address
 * @param[out] *data points to a data buffer
 * @param[in]  len is the data length
 * @return     status code
 *             - 0 success
 *             - 1 octal word read quad io failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 address mode is invalid
 *             - 5 qspi can't use this function
 *             - 6 standard spi can't use this function failed
 * @note       none
 */
uint8_t w25q64_octal_word_read_quad_io(w25q64_handle_t *handle, uint32_t addr, uint8_t *data, uint32_t len)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                                                   /* check handle */
    {
        return 2;                                                                                         /* return error */
    }   
    if (handle->inited != 1)                                                                              /* check handle initialization */
    {
        return 3;                                                                                         /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                         /* spi interface */
    {
        if (handle->dual_quad_spi_enable == 0)                                                            /* check spi */
        {
            handle->debug_print("w25q64: standard spi can't use this function failed.\n");                /* standard spi can't use this function failed */
           
            return 6;                                                                                     /* return error */
        }
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                           /* 3 address mode */
        {
            if (handle->type >= W25Q256)                                                                  /* >128Mb */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                         /* qspi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: write enable failed.\n");                                /* write enable failed */
                   
                    return 1;                                                                             /* return error */
                }
                buf[0] = (addr >> 24) & 0xFF;                                                             /* 31 - 24 bits */
                res = a_w25q64_qspi_write_read(handle, 0xC5, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, (uint8_t *)buf, 0x01,
                                               NULL, 0x00, 1);                                            /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: write extended addr register failed.\n");                /* write extended addr register failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_OCTAL_WORD_READ_QUAD_IO, 1,
                                           addr, 4, 3,
                                           0x000000FF, 4, 1,
                                           0, NULL, 0x00,                                                 /* spi write */
                                           data, len, 4);                                                 /* spi write read */
            if (res != 0)                                                                                 /* check result */
            {
                handle->debug_print("w25q64: octal word read quad io failed.\n");                         /* octal word read quad io failed */
               
                return 1;                                                                                 /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_OCTAL_WORD_READ_QUAD_IO, 1,
                                           addr, 4, 4,
                                           0x000000FF, 4, 1,
                                           0, NULL, 0x00,                                                 /* spi write */
                                           data, len, 4);                                                 /* spi write read */
            if (res != 0)                                                                                 /* check result */
            {
                handle->debug_print("w25q64: octal word read quad io failed.\n");                         /* octal word read quad io failed */
               
                return 1;                                                                                 /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                                    /* address mode is invalid */
           
            return 4;                                                                                     /* return error */
        }
    }
    else
    {
        handle->debug_print("w25q64: qspi can't use this function.\n");                                   /* qspi can't use this function */
       
        return 5;                                                                                         /* return error */
    }
    
    return 0;                                                                                             /* success return 0 */
}

/**
 * @brief     page program
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] addr is the programming address
 * @param[in] *data points to a data buffer
 * @param[in] len is the data length
 * @return    status code
 *            - 0 success
 *            - 1 page program failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 addr is invalid
 *            - 5 address mode is invalid
 *            - 6 page program timeout
 *            - 7 length is over 256
 * @note      len <= 256
 */
uint8_t w25q64_page_program(w25q64_handle_t *handle, uint32_t addr, uint8_t *data, uint16_t len)
{
    uint8_t res;
    uint8_t status;
    uint32_t timeout;
    uint8_t buf[2];
    
    if (handle == NULL)                                                                                     /* check handle */
    {
        return 2;                                                                                           /* return error */
    }   
    if (handle->inited != 1)                                                                                /* check handle initialization */
    {
        return 3;                                                                                           /* return error */
    }
    if ((addr % 256) != 0)                                                                                  /* check address */
    {
        handle->debug_print("w25q64: addr is invalid.\n");                                                  /* addr is invalid */
       
        return 4;                                                                                           /* return error */
    }
    if (len > 256)                                                                                          /* check address */
    {
        handle->debug_print("w25q64: length is over 256.\n");                                               /* length is over 256 */
       
        return 7;                                                                                           /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                           /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                              /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                               /* qspi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                      /* write enable failed */
               
                return 1;                                                                                   /* return error */
            }
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                         /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                                /* >128Mb */
                {
                    buf[0] = (addr >> 24) & 0xFF;                                                           /* 31 - 24 bits */
                    res = a_w25q64_qspi_write_read(handle, 0xC5, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0, (uint8_t *)buf, 0x01,
                                                   NULL, 0x00, 1);                                          /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");              /* write extended addr register failed */
                       
                        return 1;                                                                           /* return error */
                    }
                    res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00, NULL, 0x00,
                                                   NULL, 0x00, 0x00);                                       /* qspi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                              /* write enable failed */
                       
                        return 1;                                                                           /* return error */
                    }
                }
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_PAGE_PROGRAM, 1,
                                               addr, 1, 3,
                                               0x00000000, 0x00, 0x00,
                                               0, data, len,
                                               NULL, 0x00, 1);                                              /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: page program failed.\n");                                  /* page program failed */
                   
                      return 1;                                                                             /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_PAGE_PROGRAM, 1,
                                               addr, 1, 4,
                                               0x00000000, 0x00, 0x00,
                                               0, data, len,
                                               NULL, 0x00, 1);                                              /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: page program failed.\n");                                  /* page program failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                  /* address mode is invalid */
               
                return 5;                                                                                   /* return error */
            }
            
            timeout = 3 * 100;                                                                              /* max 3 ms */
            while (timeout != 0)                                                                            /* check timeout */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0,
                                              (uint8_t *)&status, 1, 1);                                    /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: page program failed.\n");                                  /* page program failed */
                   
                    return 1;                                                                               /* return error */
                }
                if ((status & 0x01) == 0x00)                                                                /* check status */
                {
                    break;                                                                                  /* break */
                }
                timeout--;                                                                                  /* timeout-- */
                handle->delay_us(10);                                                                       /* delay 10 us */
            }
            if (timeout == 0)
            {
                handle->debug_print("w25q64: page program timeout.\n");                                     /* page program timeout */
               
                return 6;                                                                                   /* return error */
            }
        }
        else                                                                                                /* single spi */
        {
            buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                           /* write enable command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                              /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                      /* write enable failed */
               
                return 1;                                                                                   /* return error */
            }
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                         /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                                /* >128Mb */
                {
                    buf[0] = 0xC5;                                                                          /* write extended addr register command */
                    buf[1] = (addr >> 24) & 0xFF;                                                           /* 31 - 24 bits */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 2, NULL, 0);                      /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");              /* write extended addr register failed */
                       
                        return 1;                                                                           /* return error */
                    }
                    buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                   /* write enable command */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                      /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                              /* write enable failed */
                       
                        return 1;                                                                           /* return error */
                    }
                }
                handle->buf[0] = W25QXX_COMMAND_PAGE_PROGRAM;                                               /* page program command */
                handle->buf[1] = (addr >> 16) & 0xFF;                                                       /* 23 - 16 bits */
                handle->buf[2] = (addr >> 8) & 0xFF;                                                        /* 15 - 8  bits */
                handle->buf[3] = (addr >> 0) & 0xFF;                                                        /* 7 - 0 bits */
                memcpy(&handle->buf[4], data, len);                                                         /* copy data */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)handle->buf, 4 + len, NULL, 0);            /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: page program failed.\n");                                  /* page program failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE)
                     && (handle->type >= W25Q256))                                                          /* 4 address mode */
            {
                handle->buf[0] = W25QXX_COMMAND_PAGE_PROGRAM;                                               /* page program command */
                handle->buf[1] = (addr >> 24) & 0xFF;                                                       /* 31 - 24 bits */
                handle->buf[2] = (addr >> 16) & 0xFF;                                                       /* 23 - 16 bits */
                handle->buf[3] = (addr >> 8) & 0xFF;                                                        /* 15 - 8  bits */
                handle->buf[4] = (addr >> 0) & 0xFF;                                                        /* 7 - 0 bits */
                memcpy(&handle->buf[5], data, len);                                                         /* copy data */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)handle->buf, 5 + len, NULL, 0);            /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: page program failed.\n");                                  /* page program failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                  /* address mode is invalid */
               
                return 5;                                                                                   /* return error */
            }
            
            timeout = 3 * 100;                                                                              /* max 3 ms */
            while (timeout != 0)                                                                            /* check timeout */
            {
                buf[0] = W25QXX_COMMAND_READ_STATUS_REG1;                                                   /* read status1 command */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, (uint8_t *)&status, 1);            /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                                   /* get status1 failed */
                   
                    return 1;                                                                               /* return error */
                }
                if ((status & 0x01) == 0x00)                                                                /* check status */
                {
                    break;                                                                                  /* break */
                }
                timeout--;                                                                                  /* timeout-- */
                handle->delay_us(10);                                                                       /* delay 10 us */
            }
            if (timeout == 0)
            {
                handle->debug_print("w25q64: page program timeout.\n");                                     /* page program timeout */
               
                return 6;                                                                                   /* return error */
            }
        }
    }
    else
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                                                   /* qspi write read */
        if (res != 0)                                                                                       /* check result */
        {
            handle->debug_print("w25q64: write enable failed.\n");                                          /* write enable failed */
           
            return 1;                                                                                       /* return error */
        }
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                             /* 3 address mode */
        {
            if (handle->type >= W25Q256)                                                                    /* >128Mb */
            {
                buf[0] = (addr >> 24) & 0xFF;                                                               /* 31 - 24 bits */
                res = a_w25q64_qspi_write_read(handle, 0xC5, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, (uint8_t *)buf, 0x01,
                                               NULL, 0x00, 4);                                              /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: write extended addr register failed.\n");                  /* write extended addr register failed */
                   
                    return 1;                                                                               /* return error */
                }
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* qspi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: write enable failed.\n");                                  /* write enable failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_PAGE_PROGRAM, 4,
                                           addr, 4, 3,
                                           0x00000000, 0x00, 0x00,
                                           0, data, len,
                                           NULL, 0x00, 4);                                                  /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: page program failed.\n");                                      /* page program failed */
               
                return 1;                                                                                   /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_PAGE_PROGRAM, 4,
                                           addr, 4, 4,
                                           0x00000000, 0x00, 0x00,
                                           0, data, len,
                                           NULL, 0x00, 4);                                                  /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: page program failed.\n");                                      /* page program failed */
               
                return 1;                                                                                   /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                                      /* address mode is invalid */
           
            return 5;                                                                                       /* return error */
        }
        
        timeout = 3 * 100;                                                                                  /* max 3 ms */
        while (timeout != 0)                                                                                /* check timeout */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 4,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0,
                                          (uint8_t *)&status, 1, 4);                                        /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: page program failed.\n");                                      /* page program failed */
               
                return 1;                                                                                   /* return error */
            }
            if ((status & 0x01) == 0x00)                                                                    /* check status */
            {
                break;                                                                                      /* break */
            }
            timeout--;                                                                                      /* timeout-- */
            handle->delay_us(10);                                                                           /* delay 10 us */
        }
        if (timeout == 0)
        {
            handle->debug_print("w25q64: page program timeout.\n");                                         /* page program timeout */
           
            return 6;                                                                                       /* return error */
        }
    }
    
    return 0;                                                                                               /* success return 0 */
}

/**
 * @brief     quad page program with quad input
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] addr is the programming address
 * @param[in] *data points to a data buffer
 * @param[in] len is the data length
 * @return    status code
 *            - 0 success
 *            - 1 quad page program failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 addr is invalid
 *            - 5 qspi can't use this function
 *            - 6 page program timeout
 *            - 7 length is over 256
 *            - 8 standard spi can't use this function failed
 * @note      len <= 256
 */
uint8_t w25q64_page_program_quad_input(w25q64_handle_t *handle, uint32_t addr, uint8_t *data, uint16_t len)
{
    uint8_t res;
    uint8_t status;
    uint32_t timeout;
    uint8_t buf[2];
    
    if (handle == NULL)                                                                                     /* check handle */
    {
        return 2;                                                                                           /* return error */
    }   
    if (handle->inited != 1)                                                                                /* check handle initialization */
    {
        return 3;                                                                                           /* return error */
    }
    if ((addr % 256) != 0)                                                                                  /* check address */
    {
        handle->debug_print("w25q64: addr is invalid.\n");                                                  /* addr is invalid */
       
        return 4;                                                                                           /* return error */
    }
    if (len > 256)                                                                                          /* check address */
    {
        handle->debug_print("w25q64: length is over 256.\n");                                               /* length is over 256 */
       
        return 7;                                                                                           /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_QSPI)                                                          /* qspi interface */
    {
        handle->debug_print("w25q64: qspi can't use this function.\n");                                     /* qspi can't use this function */
       
        return 5;                                                                                           /* return error */
    }
    else
    {
        if (handle->dual_quad_spi_enable == 0)                                                              /* check spi */
        {
            handle->debug_print("w25q64: standard spi can't use this function failed.\n");                  /* standard spi can't use this function failed */
           
            return 8;                                                                                       /* return error */
        }
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                                                   /* qspi write read */
        if (res != 0)                                                                                       /* check result */
        {
            handle->debug_print("w25q64: write enable failed.\n");                                          /* write enable failed */
           
            return 1;                                                                                       /* return error */
        }
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                             /* 3 address mode */
        {
            if (handle->type >= W25Q256)                                                                    /* >128Mb */
            {
                buf[0] = (addr >> 24) & 0xFF;                                                               /* 31 - 24 bits */
                res = a_w25q64_qspi_write_read(handle, 0xC5, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, (uint8_t *)buf, 0x01,
                                               NULL, 0x00, 1);                                              /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: write extended addr register failed.\n");                  /* write extended addr register failed */
                   
                    return 1;                                                                               /* return error */
                }
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* qspi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: write enable failed.\n");                                  /* write enable failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_QUAD_PAGE_PROGRAM, 1,
                                           addr, 1, 3,
                                           0x00000000, 0x00, 0x00,
                                           0, data, len,
                                           NULL, 0x00, 4);                                                  /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: quad page program failed.\n");                                 /* quad page program failed */
               
                  return 1;                                                                                 /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_QUAD_PAGE_PROGRAM, 1,
                                           addr, 1, 4,
                                           0x00000000, 0x00, 0x00,
                                           0, data, len,
                                           NULL, 0x00, 4);                                                  /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: quad page program failed.\n");                                 /* quad page program failed */
               
                return 1;                                                                                   /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                                      /* address mode is invalid */
           
            return 5;                                                                                       /* return error */
        }
        
        timeout = 3 * 100;                                                                                  /* max 3 ms */
        while (timeout != 0)                                                                                /* check timeout */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0,
                                          (uint8_t *)&status, 1, 1);                                        /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: get status1 failed.\n");                                       /* get status1 failed */
               
                return 1;                                                                                   /* return error */
            }
            if ((status & 0x01) == 0x00)                                                                    /* check status */
            {
                break;                                                                                      /* break */
            }
            timeout--;                                                                                      /* timeout-- */
            handle->delay_us(10);                                                                           /* delay 10 us */
        }
        if (timeout == 0)
        {
            handle->debug_print("w25q64: quad page program timeout.\n");                                    /* quad page program timeout */
           
            return 6;                                                                                       /* return error */
        }
    }
    
    return 0;                                                                                               /* success return 0 */
}

/**
 * @brief     erase the 4k sector
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] addr is the erase address
 * @return    status code
 *            - 0 success
 *            - 1 sector erase 4k failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 addr is invalid
 *            - 5 address mode is invalid
 *            - 6 sector erase 4k timeout
 * @note      none
 */
uint8_t w25q64_sector_erase_4k(w25q64_handle_t *handle, uint32_t addr)
{
    uint8_t res;
    uint8_t status;
    uint32_t timeout;
    uint8_t buf[5];
    
    if (handle == NULL)                                                                                     /* check handle */
    {
        return 2;                                                                                           /* return error */
    }   
    if (handle->inited != 1)                                                                                /* check handle initialization */
    {
        return 3;                                                                                           /* return error */
    }
    if ((addr % 4096) != 0)                                                                                 /* check address */
    {
        handle->debug_print("w25q64: addr is invalid.\n");                                                  /* addr is invalid */
       
        return 4;                                                                                           /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                           /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                              /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                               /* qspi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                      /* write enable failed */
               
                return 1;                                                                                   /* return error */
            }
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                         /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                                /* >128Mb */
                {
                    buf[0] = (addr >> 24) & 0xFF;                                                           /* 31 - 24 bits */
                    res = a_w25q64_qspi_write_read(handle, 0xC5, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0, (uint8_t *)buf, 0x01,
                                                   NULL, 0x00, 1);                                          /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");              /* write extended addr register failed */
                       
                        return 1;                                                                           /* return error */
                    }
                    res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00, NULL, 0x00,
                                                   NULL, 0x00, 0x00);                                       /* qspi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                              /* write enable failed */
                       
                        return 1;                                                                           /* return error */
                    }
                }
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_SECTOR_ERASE_4K, 1,
                                               addr, 1, 3,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: sector erase 4k failed.\n");                               /* sector erase 4k failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_SECTOR_ERASE_4K, 1,
                                               addr, 1, 4,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: sector erase 4k failed.\n");                               /* sector erase 4k failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                  /* address mode is invalid */
               
                return 5;                                                                                   /* return error */
            }
            
            timeout = 400;                                                                                  /* max 400 ms */
            while (timeout != 0)                                                                            /* check timeout */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0,
                                              (uint8_t *)&status, 1, 1);                                    /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                                   /* get status1 failed */
                   
                    return 1;                                                                               /* return error */
                }
                if ((status & 0x01) == 0x00)                                                                /* check status */
                {
                    break;                                                                                  /* break */
                }
                timeout--;                                                                                  /* timeout-- */
                handle->delay_ms(1);                                                                        /* delay 1 ms */
            }
            if (timeout == 0)
            {
                handle->debug_print("w25q64: sector erase 4k timeout.\n");                                  /* sector erase 4k timeout */
               
                return 6;                                                                                   /* return error */
            }
        }
        else                                                                                                /* single spi */
        {
            buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                           /* write enable command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                              /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                      /* write enable failed */
               
                return 1;                                                                                   /* return error */
            }
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                         /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                                /* >128Mb */
                {
                    buf[0] = 0xC5;                                                                          /* write extended addr register command */
                    buf[1] = (addr >> 24) & 0xFF;                                                           /* 31 - 24 bits */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 2, NULL, 0);                      /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");              /* write extended addr register failed */
                       
                        return 1;                                                                           /* return error */
                    }
                    buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                   /* write enable command */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                      /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                              /* write enable failed */
                       
                        return 1;                                                                           /* return error */
                    }
                }
                buf[0] = W25QXX_COMMAND_SECTOR_ERASE_4K;                                                    /* sector erase 4k command */
                buf[1] = (addr >> 16) & 0xFF;                                                               /* 23 - 16 bits */
                buf[2] = (addr >> 8) & 0xFF;                                                                /* 15 - 8  bits */
                buf[3] = (addr >> 0) & 0xFF;                                                                /* 7 - 0 bits */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 4, NULL, 0);                          /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: sector erase 4k failed.\n");                               /* sector erase 4k failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE)
                     && (handle->type >= W25Q256))
            {
                buf[0] = W25QXX_COMMAND_SECTOR_ERASE_4K;                                                    /* sector erase 4k command */
                buf[1] = (addr >> 24) & 0xFF;                                                               /* 31 - 24 bits */
                buf[2] = (addr >> 16) & 0xFF;                                                               /* 23 - 16 bits */
                buf[3] = (addr >> 8) & 0xFF;                                                                /* 15 - 8  bits */
                buf[4] = (addr >> 0) & 0xFF;                                                                /* 7 - 0 bits */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 5, NULL, 0);                          /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: sector erase 4k failed.\n");                               /* sector erase 4k failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                  /* address mode is invalid */
               
                return 5;                                                                                   /* return error */
            }
            
            timeout = 400;                                                                                  /* max 400 ms */
            while (timeout != 0)                                                                            /* check timeout */
            {
                buf[0] = W25QXX_COMMAND_READ_STATUS_REG1;                                                   /* read status1 command */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, (uint8_t *)&status, 1);            /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                                   /* get status1 failed */
                   
                    return 1;                                                                               /* return error */
                }
                if ((status & 0x01) == 0x00)                                                                /* check status */
                {
                    break;                                                                                  /* break */
                }
                timeout--;                                                                                  /* timeout-- */
                handle->delay_ms(1);                                                                        /* delay 1 ms */
            }
            if (timeout == 0)
            {
                handle->debug_print("w25q64: sector erase 4k timeout.\n");                                  /* sector erase 4k timeout */
               
                return 6;                                                                                   /* return error */
            }
        }
    }
    else
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                                                   /* qspi write read */
        if (res != 0)                                                                                       /* check result */
        {
            handle->debug_print("w25q64: write enable failed.\n");                                          /* write enable failed */
           
            return 1;                                                                                       /* return error */
        }
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                             /* 3 address mode */
        {
            if (handle->type >= W25Q256)                                                                    /* >128Mb */
            {
                buf[0] = (addr >> 24) & 0xFF;                                                               /* 31 - 24 bits */
                res = a_w25q64_qspi_write_read(handle, 0xC5, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, (uint8_t *)buf, 0x01,
                                               NULL, 0x00, 4);                                              /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: write extended addr register failed.\n");                  /* write extended addr register failed */
                   
                    return 1;                                                                               /* return error */
                }
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* qspi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: write enable failed.\n");                                  /* write enable failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_SECTOR_ERASE_4K, 4,
                                           addr, 4, 3,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                               /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: sector erase 4k failed.\n");                                   /* sector erase 4k failed */
               
                return 1;                                                                                   /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_SECTOR_ERASE_4K, 4,
                                           addr, 4, 4,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                               /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: sector erase 4k failed.\n");                                   /* sector erase 4k failed */
               
                return 1;                                                                                   /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                                      /* address mode is invalid */
           
            return 5;                                                                                       /* return error */
        }
        
        timeout = 400;                                                                                      /* max 400 ms */
        while (timeout != 0)                                                                                /* check timeout */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 4,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0,
                                          (uint8_t *)&status, 1, 4);                                        /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: get status1 failed.\n");                                       /* get status1 failed */
               
                return 1;                                                                                   /* return error */
            }
            if ((status & 0x01) == 0x00)                                                                    /* check status */
            {
                break;                                                                                      /* break */
            }
            timeout--;                                                                                      /* timeout-- */
            handle->delay_ms(1);                                                                            /* delay 1 ms */
        }
        if (timeout == 0)
        {
            handle->debug_print("w25q64: sector erase 4k timeout.\n");                                      /* sector erase 4k timeout */
           
            return 6;                                                                                       /* return error */
        }
    }
    
    return 0;                                                                                               /* success return 0 */
}

/**
 * @brief     erase the 32k block
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] addr is the erase address
 * @return    status code
 *            - 0 success
 *            - 1 block erase 32k failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 addr is invalid
 *            - 5 address mode is invalid
 *            - 6 block erase 32k timeout
 * @note      none
 */
uint8_t w25q64_block_erase_32k(w25q64_handle_t *handle, uint32_t addr)
{
    uint8_t res;
    uint8_t status;
    uint32_t timeout;
    uint8_t buf[5];
    
    if (handle == NULL)                                                                                     /* check handle */
    {
        return 2;                                                                                           /* return error */
    }   
    if (handle->inited != 1)                                                                                /* check handle initialization */
    {
        return 3;                                                                                           /* return error */
    }
    if ((addr % (32 * 1024)) != 0)                                                                          /* check address */
    {
        handle->debug_print("w25q64: addr is invalid.\n");                                                  /* addr is invalid */
       
        return 4;                                                                                           /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                           /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                              /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                               /* qspi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                      /* write enable failed */
               
                return 1;                                                                                   /* return error */
            }
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                         /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                                /* >128Mb */
                {
                    buf[0] = (addr >> 24) & 0xFF;                                                           /* 31 - 24 bits */
                    res = a_w25q64_qspi_write_read(handle, 0xC5, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0, (uint8_t *)buf, 0x01,
                                                   NULL, 0x00, 1);                                          /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");              /* write extended addr register failed */
                       
                        return 1;                                                                           /* return error */
                    }
                    res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00, NULL, 0x00,
                                                   NULL, 0x00, 0x00);                                       /* qspi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                              /* write enable failed */
                       
                        return 1;                                                                           /* return error */
                    }
                }
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_BLOCK_ERASE_32K, 1,
                                               addr, 1, 3,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: block erase 32k failed.\n");                               /* block erase 32k failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_BLOCK_ERASE_32K, 1,
                                               addr, 1, 4,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: block erase 32k failed.\n");                               /* block erase 32k failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                  /* address mode is invalid */
               
                return 5;                                                                                   /* return error */
            }
            
            timeout = 1600;                                                                                 /* max 1600 ms */
            while (timeout != 0)                                                                            /* check timeout */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0,
                                              (uint8_t *)&status, 1, 1);                                    /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                                   /* get status1 failed */
                   
                    return 1;                                                                               /* return error */
                }
                if ((status & 0x01) == 0x00)                                                                /* check status */
                {
                    break;                                                                                  /* break */
                }
                timeout--;                                                                                  /* timeout-- */
                handle->delay_ms(1);                                                                        /* delay 1 ms */
            }
            if (timeout == 0)
            {
                handle->debug_print("w25q64: block erase 32k timeout.\n");                                  /* block erase 32k timeout */
               
                return 6;                                                                                   /* return error */
            }
        }
        else                                                                                                /* single spi */
        {
            buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                           /* write enable command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                              /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                      /* write enable failed */
               
                return 1;                                                                                   /* return error */
            }
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                         /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                                /* >128Mb */
                {
                    buf[0] = 0xC5;                                                                          /* write extended addr register command */
                    buf[1] = (addr >> 24) & 0xFF;                                                           /* 31 - 24 bits */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 2, NULL, 0);                      /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");              /* write extended addr register failed */
                       
                        return 1;                                                                           /* return error */
                    }
                    buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                   /* write enable command */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                      /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                              /* write enable failed */
                       
                        return 1;                                                                           /* return error */
                    }
                }
                buf[0] = W25QXX_COMMAND_BLOCK_ERASE_32K;                                                    /* block erase 32k command */
                buf[1] = (addr >> 16) & 0xFF;                                                               /* 23 - 16 bits */
                buf[2] = (addr >> 8) & 0xFF;                                                                /* 15 - 8  bits */
                buf[3] = (addr >> 0) & 0xFF;                                                                /* 7 - 0 bits */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 4, NULL, 0);                          /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: block erase 32k failed.\n");                               /* block erase 32k failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE)
                     && (handle->type >= W25Q256))
            {
                buf[0] = W25QXX_COMMAND_BLOCK_ERASE_32K;                                                    /* block erase 32k command */
                buf[1] = (addr >> 24) & 0xFF;                                                               /* 31 - 24 bits */
                buf[2] = (addr >> 16) & 0xFF;                                                               /* 23 - 16 bits */
                buf[3] = (addr >> 8) & 0xFF;                                                                /* 15 - 8  bits */
                buf[4] = (addr >> 0) & 0xFF;                                                                /* 7 - 0 bits */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 5, NULL, 0);                          /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: block erase 32k failed.\n");                               /* block erase 32k failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                  /* address mode is invalid */
               
                return 5;                                                                                   /* return error */
            }
            
            timeout = 1600;                                                                                 /* max 1600 ms */
            while (timeout != 0)                                                                            /* check timeout */
            {
                buf[0] = W25QXX_COMMAND_READ_STATUS_REG1;                                                   /* read status1 command */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, (uint8_t *)&status, 1);            /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                                   /* get status1 failed */
                   
                    return 1;                                                                               /* return error */
                }
                if ((status & 0x01) == 0x00)                                                                /* check status */
                {
                    break;                                                                                  /* break */
                }
                timeout--;                                                                                  /* timeout-- */
                handle->delay_ms(1);                                                                        /* delay 1 ms */
            }
            if (timeout == 0)
            {
                handle->debug_print("w25q64: block erase 32k timeout.\n");                                  /* block erase 32k timeout */
               
                return 6;                                                                                   /* return error */
            }
        }
    }
    else
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                                                   /* qspi write read */
        if (res != 0)                                                                                       /* check result */
        {
            handle->debug_print("w25q64: write enable failed.\n");                                          /* write enable failed */
           
            return 1;                                                                                       /* return error */
        }
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                             /* 3 address mode */
        {
            if (handle->type >= W25Q256)                                                                    /* >128Mb */
            {
                buf[0] = (addr >> 24) & 0xFF;                                                               /* 31 - 24 bits */
                res = a_w25q64_qspi_write_read(handle, 0xC5, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, (uint8_t *)buf, 0x01,
                                               NULL, 0x00, 4);                                              /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: write extended addr register failed.\n");                  /* write extended addr register failed */
                   
                    return 1;                                                                               /* return error */
                }
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* qspi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: write enable failed.\n");                                  /* write enable failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_BLOCK_ERASE_32K, 4,
                                           addr, 4, 3,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                               /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: block erase 32k failed.\n");                                   /* block erase 32k failed */
               
                return 1;                                                                                   /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_BLOCK_ERASE_32K, 4,
                                           addr, 4, 4,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                               /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: block erase 32k failed.\n");                                   /* block erase 32k failed */
               
                return 1;                                                                                   /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                                      /* address mode is invalid */
           
            return 5;                                                                                       /* return error */
        }
        
        timeout = 1600;                                                                                     /* max 1600 ms */
        while (timeout != 0)                                                                                /* check timeout */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 4,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0,
                                          (uint8_t *)&status, 1, 4);                                        /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: get status1 failed.\n");                                       /* get status1 failed */
               
                return 1;                                                                                   /* return error */
            }
            if ((status & 0x01) == 0x00)                                                                    /* check status */
            {
                break;                                                                                      /* break */
            }
            timeout--;                                                                                      /* timeout-- */
            handle->delay_ms(1);                                                                            /* delay 1 ms */
        }
        if (timeout == 0)
        {
            handle->debug_print("w25q64: block erase 32k timeout.\n");                                      /* block erase 32k timeout */
           
            return 6;                                                                                       /* return error */
        }
    }
    
    return 0;                                                                                               /* success return 0 */
}

/**
 * @brief     erase the 64k block
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] addr is the erase address
 * @return    status code
 *            - 0 success
 *            - 1 block erase 64k failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 addr is invalid
 *            - 5 address mode is invalid
 *            - 6 block erase 64k timeout
 * @note      none
 */
uint8_t w25q64_block_erase_64k(w25q64_handle_t *handle, uint32_t addr)
{
    uint8_t res;
    uint8_t status;
    uint32_t timeout;
    uint8_t buf[5];
    
    if (handle == NULL)                                                                                     /* check handle */
    {
        return 2;                                                                                           /* return error */
    }   
    if (handle->inited != 1)                                                                                /* check handle initialization */
    {
        return 3;                                                                                           /* return error */
    }
    if ((addr % (64 * 1024)) != 0)                                                                          /* check address */
    {
        handle->debug_print("w25q64: addr is invalid.\n");                                                  /* addr is invalid */
       
        return 4;                                                                                           /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                           /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                              /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                               /* qspi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                      /* write enable failed */
               
                return 1;                                                                                   /* return error */
            }
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                         /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                                /* >128Mb */
                {
                    buf[0] = (addr >> 24) & 0xFF;                                                           /* 31 - 24 bits */
                    res = a_w25q64_qspi_write_read(handle, 0xC5, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0, (uint8_t *)buf, 0x01,
                                                   NULL, 0x00, 1);                                          /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");              /* write extended addr register failed */
                       
                        return 1;                                                                           /* return error */
                    }
                    res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00, NULL, 0x00,
                                                   NULL, 0x00, 0x00);                                       /* qspi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                              /* write enable failed */
                       
                        return 1;                                                                           /* return error */
                    }
                }
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_BLOCK_ERASE_64K, 1,
                                               addr, 1, 3,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: block erase 64k failed.\n");                               /* block erase 64k failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_BLOCK_ERASE_64K, 1,
                                               addr, 1, 4,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: block erase 64k failed.\n");                               /* block erase 64k failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                  /* address mode is invalid */
               
                return 5;                                                                                   /* return error */
            }
            
            timeout = 2000;                                                                                 /* max 2000 ms */
            while (timeout != 0)                                                                            /* check timeout */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0,
                                              (uint8_t *)&status, 1, 1);                                    /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                                   /* get status1 failed */
                   
                    return 1;                                                                               /* return error */
                }
                if ((status & 0x01) == 0x00)                                                                /* check status */
                {
                    break;                                                                                  /* break */
                }
                timeout--;                                                                                  /* timeout-- */
                handle->delay_ms(1);                                                                        /* delay 1 ms */
            }
            if (timeout == 0)
            {
                handle->debug_print("w25q64: block erase 64k timeout.\n");                                  /* block erase 64k timeout */
               
                return 6;                                                                                   /* return error */
            }
        }
        else                                                                                                /* single spi */
        {
            buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                           /* write enable command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                              /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                      /* write enable failed */
               
                return 1;                                                                                   /* return error */
            }
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                         /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                                /* >128Mb */
                {
                    buf[0] = 0xC5;                                                                          /* write extended addr register command */
                    buf[1] = (addr >> 24) & 0xFF;                                                           /* 31 - 24 bits */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 2, NULL, 0);                      /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");              /* write extended addr register failed */
                       
                        return 1;                                                                           /* return error */
                    }
                    buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                   /* write enable command */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                      /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                              /* write enable failed */
                       
                        return 1;                                                                           /* return error */
                    }
                }
                buf[0] = W25QXX_COMMAND_BLOCK_ERASE_64K;                                                    /* block erase 64k command */
                buf[1] = (addr >> 16) & 0xFF;                                                               /* 23 - 16 bits */
                buf[2] = (addr >> 8) & 0xFF;                                                                /* 15 - 8  bits */
                buf[3] = (addr >> 0) & 0xFF;                                                                /* 7 - 0 bits */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 4, NULL, 0);                          /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: block erase 64k failed.\n");                               /* block erase 64k failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                buf[0] = W25QXX_COMMAND_BLOCK_ERASE_64K;                                                    /* block erase 64k command */
                buf[1] = (addr >> 24) & 0xFF;                                                               /* 31 - 24 bits */
                buf[2] = (addr >> 16) & 0xFF;                                                               /* 23 - 16 bits */
                buf[3] = (addr >> 8) & 0xFF;                                                                /* 15 - 8  bits */
                buf[4] = (addr >> 0) & 0xFF;                                                                /* 7 - 0 bits */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 5, NULL, 0);                          /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: block erase 64k failed.\n");                               /* block erase 64k failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                  /* address mode is invalid */
               
                return 5;                                                                                   /* return error */
            }
            
            timeout = 2000;                                                                                 /* max 2000 ms */
            while (timeout != 0)                                                                            /* check timeout */
            {
                buf[0] = W25QXX_COMMAND_READ_STATUS_REG1;                                                   /* read status1 command */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, (uint8_t *)&status, 1);            /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                                   /* get status1 failed */
                   
                    return 1;                                                                               /* return error */
                }
                if ((status & 0x01) == 0x00)                                                                /* check status */
                {
                    break;                                                                                  /* break */
                }
                timeout--;                                                                                  /* timeout-- */
                handle->delay_ms(1);                                                                        /* delay 1 ms */
            }
            if (timeout == 0)
            {
                handle->debug_print("w25q64: block erase 64k timeout.\n");                                  /* block erase 64k timeout */
               
                return 6;                                                                                   /* return error */
            }
        }
    }
    else
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                                                   /* qspi write read */
        if (res != 0)                                                                                       /* check result */
        {
            handle->debug_print("w25q64: write enable failed.\n");                                          /* write enable failed */
           
            return 1;                                                                                       /* return error */
        }
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                             /* 3 address mode */
        {
            if (handle->type >= W25Q256)                                                                    /* >128Mb */
            {
                buf[0] = (addr >> 24) & 0xFF;                                                               /* 31 - 24 bits */
                res = a_w25q64_qspi_write_read(handle, 0xC5, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, (uint8_t *)buf, 0x01,
                                               NULL, 0x00, 4);                                              /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: write extended addr register failed.\n");                  /* write extended addr register failed */
                   
                    return 1;                                                                               /* return error */
                }
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* qspi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: write enable failed.\n");                                  /* write enable failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_BLOCK_ERASE_64K, 4,
                                           addr, 4, 3,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                               /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: block erase 64k failed.\n");                                   /* block erase 64k failed */
               
                return 1;                                                                                   /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_BLOCK_ERASE_64K, 4,
                                           addr, 4, 4,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                               /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: block erase 64k failed.\n");                                   /* block erase 64k failed */
               
                return 1;                                                                                   /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                                      /* address mode is invalid */
           
            return 5;                                                                                       /* return error */
        }
        
        timeout = 2000;                                                                                     /* max 2000 ms */
        while (timeout != 0)                                                                                /* check timeout */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 4,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0,
                                          (uint8_t *)&status, 1, 4);                                        /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: get status1 failed.\n");                                       /* get status1 failed */
               
                return 1;                                                                                   /* return error */
            }
            if ((status & 0x01) == 0x00)                                                                    /* check status */
            {
                break;                                                                                      /* break */
            }
            timeout--;                                                                                      /* timeout-- */
            handle->delay_ms(1);                                                                            /* delay 1 ms */
        }
        if (timeout == 0)
        {
            handle->debug_print("w25q64: block erase 64k timeout.\n");                                      /* block erase 64k timeout */
           
            return 6;                                                                                       /* return error */
        }
    }
    
    return 0;                                                                                               /* success return 0 */
}

/**
 * @brief     lock the individual block
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] addr is the block address
 * @return    status code
 *            - 0 success
 *            - 1 individual block lock failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 address mode is invalid
 * @note      none
 */
uint8_t w25q64_individual_block_lock(w25q64_handle_t *handle, uint32_t addr)
{
    uint8_t res;
    uint8_t buf[5];
    
    if (handle == NULL)                                                                                     /* check handle */
    {
        return 2;                                                                                           /* return error */
    }   
    if (handle->inited != 1)                                                                                /* check handle initialization */
    {
        return 3;                                                                                           /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                           /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                              /* enable dual quad spi */
        {
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                         /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                                /* >128Mb */
                {
                    res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00, NULL, 0x00,
                                                   NULL, 0x00, 0x00);                                       /* qspi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                              /* write enable failed */
                       
                        return 1;                                                                           /* return error */
                    }
                    buf[0] = (addr >> 24) & 0xFF;                                                           /* 31 - 24 bits */
                    res = a_w25q64_qspi_write_read(handle, 0xC5, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0, (uint8_t *)buf, 0x01,
                                                   NULL, 0x00, 1);                                          /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");              /* write extended addr register failed */
                       
                        return 1;                                                                           /* return error */
                    }
                }
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_INDIVIDUAL_BLOCK_LOCK, 1,
                                               addr, 1, 3,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: individual block lock failed.\n");                         /* individual block lock failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_INDIVIDUAL_BLOCK_LOCK, 1,
                                               addr, 1, 4,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: individual block lock failed.\n");                         /* individual block lock failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                  /* address mode is invalid */
               
                return 4;                                                                                   /* return error */
            }
        }
        else                                                                                                /* single spi */
        {
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                         /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                                /* >128Mb */
                {
                    buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                   /* write enable command */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                      /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                              /* write enable failed */
                       
                        return 1;                                                                           /* return error */
                    }
                    buf[0] = 0xC5;                                                                          /* write extended addr register command */
                    buf[1] = (addr >> 24) & 0xFF;                                                           /* 31 - 24 bits */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 2, NULL, 0);                      /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");              /* write extended addr register failed */
                       
                        return 1;                                                                           /* return error */
                    }
                }
                buf[0] = W25QXX_COMMAND_INDIVIDUAL_BLOCK_LOCK;                                              /* individual block lock command */
                buf[1] = (addr >> 16) & 0xFF;                                                               /* 23 - 16 bits */
                buf[2] = (addr >> 8) & 0xFF;                                                                /* 15 - 8  bits */
                buf[3] = (addr >> 0) & 0xFF;                                                                /* 7 - 0 bits */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 4, NULL, 0);                          /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: individual block lock failed.\n");                         /* individual block lock failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                buf[0] = W25QXX_COMMAND_INDIVIDUAL_BLOCK_LOCK;                                              /* individual block lock command */
                buf[1] = (addr >> 24) & 0xFF;                                                               /* 31 - 24 bits */
                buf[2] = (addr >> 16) & 0xFF;                                                               /* 23 - 16 bits */
                buf[3] = (addr >> 8) & 0xFF;                                                                /* 15 - 8  bits */
                buf[4] = (addr >> 0) & 0xFF;                                                                /* 7 - 0 bits */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 5, NULL, 0);                          /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: individual block lock failed.\n");                         /* individual block lock failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                  /* address mode is invalid */
               
                return 4;                                                                                   /* return error */
            }
        }
    }
    else
    {
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                             /* 3 address mode */
        {
            if (handle->type >= W25Q256)                                                                    /* >128Mb */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* qspi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: write enable failed.\n");                                  /* write enable failed */
                   
                    return 1;                                                                               /* return error */
                }
                buf[0] = (addr >> 24) & 0xFF;                                                               /* 31 - 24 bits */
                res = a_w25q64_qspi_write_read(handle, 0xC5, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, (uint8_t *)buf, 0x01,
                                               NULL, 0x00, 4);                                              /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: write extended addr register failed.\n");                  /* write extended addr register failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_INDIVIDUAL_BLOCK_LOCK, 4,
                                           addr, 4, 3,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                               /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: individual block lock failed.\n");                             /* individual block lock failed */
               
                return 1;                                                                                   /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_INDIVIDUAL_BLOCK_LOCK, 4,
                                           addr, 4, 4,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                               /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: individual block lock failed.\n");                             /* individual block lock failed */
               
                return 1;                                                                                   /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                                      /* address mode is invalid */
           
            return 4;                                                                                       /* return error */
        }
    }
    
    return 0;                                                                                               /* success return 0 */
}

/**
 * @brief     unlock the individual block
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] addr is the block address
 * @return    status code
 *            - 0 success
 *            - 1 individual block unlock failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 address mode is invalid
 * @note      none
 */
uint8_t w25q64_individual_block_unlock(w25q64_handle_t *handle, uint32_t addr)
{
    uint8_t res;
    uint8_t buf[5];
    
    if (handle == NULL)                                                                                     /* check handle */
    {
        return 2;                                                                                           /* return error */
    }   
    if (handle->inited != 1)                                                                                /* check handle initialization */
    {
        return 3;                                                                                           /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                           /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                              /* enable dual quad spi */
        {
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                         /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                                /* >128Mb */
                {
                    res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00, NULL, 0x00,
                                                   NULL, 0x00, 0x00);                                       /* qspi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                              /* write enable failed */
                       
                        return 1;                                                                           /* return error */
                    }
                    buf[0] = (addr >> 24) & 0xFF;                                                           /* 31 - 24 bits */
                    res = a_w25q64_qspi_write_read(handle, 0xC5, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0, (uint8_t *)buf, 0x01,
                                                   NULL, 0x00, 1);                                          /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");              /* write extended addr register failed */
                       
                        return 1;                                                                           /* return error */
                    }
                }
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_INDIVIDUAL_BLOCK_UNLOCK, 1,
                                               addr, 1, 3,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: individual block unlock failed.\n");                       /* individual unblock lock failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_INDIVIDUAL_BLOCK_UNLOCK, 1,
                                               addr, 1, 4,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: individual block unlock failed.\n");                       /* individual block unlock failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                  /* address mode is invalid */
               
                return 4;                                                                                   /* return error */
            }
        }
        else                                                                                                /* single spi */
        {
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                         /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                                /* >128Mb */
                {
                    buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                   /* write enable command */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                      /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                              /* write enable failed */
                       
                        return 1;                                                                           /* return error */
                    }
                    buf[0] = 0xC5;                                                                          /* write extended addr register command */
                    buf[1] = (addr >> 24) & 0xFF;                                                           /* 31 - 24 bits */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 2, NULL, 0);                      /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");              /* write extended addr register failed */
                       
                        return 1;                                                                           /* return error */
                    }
                }
                buf[0] = W25QXX_COMMAND_INDIVIDUAL_BLOCK_UNLOCK;                                            /* individual block unlock command */
                buf[1] = (addr >> 16) & 0xFF;                                                               /* 23 - 16 bits */
                buf[2] = (addr >> 8) & 0xFF;                                                                /* 15 - 8  bits */
                buf[3] = (addr >> 0) & 0xFF;                                                                /* 7 - 0 bits */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 4, NULL, 0);                          /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: individual block unlock failed.\n");                       /* individual block unlock failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                buf[0] = W25QXX_COMMAND_INDIVIDUAL_BLOCK_UNLOCK;                                            /* individual block unlock command */
                buf[1] = (addr >> 24) & 0xFF;                                                               /* 31 - 24 bits */
                buf[2] = (addr >> 16) & 0xFF;                                                               /* 23 - 16 bits */
                buf[3] = (addr >> 8) & 0xFF;                                                                /* 15 - 8  bits */
                buf[4] = (addr >> 0) & 0xFF;                                                                /* 7 - 0 bits */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 5, NULL, 0);                          /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: individual block unlock failed.\n");                       /* individual block unlock failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                  /* address mode is invalid */
               
                return 4;                                                                                   /* return error */
            }
        }
    }
    else
    {
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                             /* 3 address mode */
        {
            if (handle->type >= W25Q256)                                                                    /* >128Mb */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* qspi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: write enable failed.\n");                                  /* write enable failed */
                   
                    return 1;                                                                               /* return error */
                }
                buf[0] = (addr >> 24) & 0xFF;                                                               /* 31 - 24 bits */
                res = a_w25q64_qspi_write_read(handle, 0xC5, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, (uint8_t *)buf, 0x01,
                                               NULL, 0x00, 4);                                              /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: write extended addr register failed.\n");                  /* write extended addr register failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_INDIVIDUAL_BLOCK_UNLOCK, 4,
                                           addr, 4, 3,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                               /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: individual block unlock failed.\n");                           /* individual unblock lock failed */
               
                return 1;                                                                                   /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_INDIVIDUAL_BLOCK_UNLOCK, 4,
                                           addr, 4, 4,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                               /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: individual block unlock failed.\n");                           /* individual block unlock failed */
               
                return 1;                                                                                   /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                                      /* address mode is invalid */
           
            return 4;                                                                                       /* return error */
        }
    }
    
    return 0;                                                                                               /* success return 0 */
}

/**
 * @brief      read the block lock
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[in]  addr is the block address
 * @param[out] *value points to a value buffer
 * @return     status code
 *             - 0 success
 *             - 1 read block lock failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 address mode is invalid
 * @note       none
 */
uint8_t w25q64_read_block_lock(w25q64_handle_t *handle, uint32_t addr, uint8_t *value)
{
    uint8_t res;
    uint8_t buf[5];
    
    if (handle == NULL)                                                                                     /* check handle */
    {
        return 2;                                                                                           /* return error */
    }   
    if (handle->inited != 1)                                                                                /* check handle initialization */
    {
        return 3;                                                                                           /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                           /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                              /* enable dual quad spi */
        {
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                         /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                                /* >128Mb */
                {
                    res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00, NULL, 0x00,
                                                   NULL, 0x00, 0x00);                                       /* qspi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                              /* write enable failed */
                       
                        return 1;                                                                           /* return error */
                    }
                    buf[0] = (addr >> 24) & 0xFF;                                                           /* 31 - 24 bits */
                    res = a_w25q64_qspi_write_read(handle, 0xC5, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0, (uint8_t *)buf, 0x01,
                                                   NULL, 0x00, 1);                                          /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");              /* write extended addr register failed */
                       
                        return 1;                                                                           /* return error */
                    }
                }
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_BLOCK_LOCK, 1,
                                               addr, 1, 3,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0x00,
                                               value, 1, 1);                                                /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: read block lock failed.\n");                               /* read block lock failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_BLOCK_LOCK, 1,
                                               addr, 1, 4,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0x00,
                                               value, 1, 1);                                                /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: read block lock failed.\n");                               /* read block lock failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                  /* address mode is invalid */
               
                return 4;                                                                                   /* return error */
            }
        }
        else                                                                                                /* single spi */
        {
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                         /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                                /* >128Mb */
                {
                    buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                   /* write enable command */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                      /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                              /* write enable failed */
                       
                        return 1;                                                                           /* return error */
                    }
                    buf[0] = 0xC5;                                                                          /* write extended addr register command */
                    buf[1] = (addr >> 24) & 0xFF;                                                           /* 31 - 24 bits */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 2, NULL, 0);                      /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");              /* write extended addr register failed */
                       
                        return 1;                                                                           /* return error */
                    }
                }
                buf[0] = W25QXX_COMMAND_READ_BLOCK_LOCK;                                                    /* read block lock command */
                buf[1] = (addr >> 16) & 0xFF;                                                               /* 23 - 16 bits */
                buf[2] = (addr >> 8) & 0xFF;                                                                /* 15 - 8  bits */
                buf[3] = (addr >> 0) & 0xFF;                                                                /* 7 - 0 bits */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 4, value, 1);                         /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: read block lock failed.\n");                               /* read block lock failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                buf[0] = W25QXX_COMMAND_READ_BLOCK_LOCK;                                                    /* read block lock command */
                buf[1] = (addr >> 24) & 0xFF;                                                               /* 31 - 24 bits */
                buf[2] = (addr >> 16) & 0xFF;                                                               /* 23 - 16 bits */
                buf[3] = (addr >> 8) & 0xFF;                                                                /* 15 - 8  bits */
                buf[4] = (addr >> 0) & 0xFF;                                                                /* 7 - 0 bits */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 5, value, 1);                         /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: read block lock failed.\n");                               /* read block lock failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                  /* address mode is invalid */
               
                return 4;                                                                                   /* return error */
            }
        }
    }
    else
    {
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                             /* 3 address mode */
        {
            if (handle->type >= W25Q256)                                                                    /* >128Mb */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* qspi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: write enable failed.\n");                                  /* write enable failed */
                   
                    return 1;                                                                               /* return error */
                }
                buf[0] = (addr >> 24) & 0xFF;                                                               /* 31 - 24 bits */
                res = a_w25q64_qspi_write_read(handle, 0xC5, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, (uint8_t *)buf, 0x01,
                                               NULL, 0x00, 4);                                              /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: write extended addr register failed.\n");                  /* write extended addr register failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_BLOCK_LOCK, 4,
                                           addr, 4, 3,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                           value, 1, 4);                                                    /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: read block lock failed.\n");                                   /* read block lock failed */
               
                return 1;                                                                                   /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_BLOCK_LOCK, 4,
                                           addr, 4, 4,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                           value, 1, 4);                                                    /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: read block lock failed.\n");                                   /* read block lock failed */
               
                return 1;                                                                                   /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                                      /* address mode is invalid */
           
            return 4;                                                                                       /* return error */
        }
    }
    
    return 0;                                                                                               /* success return 0 */
}

/**
 * @brief     set the burst with wrap
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] wrap is the burst wrap
 * @return    status code
 *            - 0 success
 *            - 1 set burst with wrap failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 qspi can't use this function
 * @note      none
 */
uint8_t w25q64_set_burst_with_wrap(w25q64_handle_t *handle, w25q64_burst_wrap_t wrap)
{
    uint8_t res;
    uint8_t buf[5];
    
    if (handle == NULL)                                                              /* check handle */
    {
        return 2;                                                                    /* return error */
    }   
    if (handle->inited != 1)                                                         /* check handle initialization */
    {
        return 3;                                                                    /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                    /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                       /* enable dual quad spi */
        {
            buf[0] = wrap;
            res = a_w25q64_qspi_write_read(handle,
                                           W25QXX_COMMAND_SET_BURST_WITH_WRAP, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           3 * 8, (uint8_t *)buf, 1,
                                           NULL, 0x00, 1);                           /* spi write read */
            if (res != 0)                                                            /* check result */
            {
                handle->debug_print("w25q64: set burst with wrap failed.\n");        /* set burst with wrap failed */
               
                return 1;                                                            /* return error */
            }
        }
        else                                                                         /* single spi */
        {
            buf[0] = W25QXX_COMMAND_SET_BURST_WITH_WRAP;                             /* set burst with wrap command */
            buf[1] = 0x00;                                                           /* dummy */
            buf[2] = 0x00;                                                           /* dummy */
            buf[3] = 0x00;                                                           /* dummy */
            buf[4] = wrap;                                                           /* wrap */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 5, NULL, 0);       /* spi write read */
            if (res != 0)                                                            /* check result */
            {
                handle->debug_print("w25q64: set burst with wrap failed.\n");        /* set burst with wrap failed */
               
                return 1;                                                            /* return error */
            }
        }
    }
    else
    {
        handle->debug_print("w25q64: qspi can't use this function.\n");              /* qspi can't use this function */
       
        return 4;                                                                    /* return error */
    }
    
    return 0;                                                                        /* success return 0 */
}

/**
 * @brief     initialize the chip
 * @param[in] *handle points to a w25q64 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 spi or qspi initialization failed
 *            - 2 handle is NULL
 *            - 3 linked functions is NULL
 *            - 4 get manufacturer device id failed
 *            - 5 enter qspi failed
 *            - 6 id is invalid
 *            - 7 reset failed
 *            - 8 set address mode failed
 * @note      none
 */
uint8_t w25q64_init(w25q64_handle_t *handle)
{
    uint8_t res;
    uint8_t status;
    uint8_t buf[4];
    uint8_t out[2];
    uint16_t id;
    
    if (handle == NULL)                                                                    /* check handle */
    {
        return 2;                                                                          /* return error */
    }
    if (handle->debug_print == NULL)                                                       /* check debug_print */
    {
        return 3;                                                                          /* return error */
    }
    if (handle->spi_qspi_init == NULL)                                                     /* check spi_qspi_init */
    {
        handle->debug_print("w25q64: spi_qspi_init is null.\n");                           /* spi_qspi_init is null */
       
        return 3;                                                                          /* return error */
    }
    if (handle->spi_qspi_deinit == NULL)                                                   /* check spi_qspi_deinit */
    {
        handle->debug_print("w25q64: spi_qspi_deinit is null.\n");                         /* spi_qspi_deinit is null */
       
        return 3;                                                                          /* return error */
    }
    if (handle->spi_qspi_write_read == NULL)                                               /* check spi_qspi_write_read */
    {
        handle->debug_print("w25q64: spi_qspi_write_read is null.\n");                     /* spi_qspi_write_read is null */
       
        return 3;                                                                          /* return error */
    }
    if (handle->delay_us == NULL)                                                          /* check delay_us */
    {
        handle->debug_print("w25q64: delay_us is null.\n");                                /* delay_us is null */
       
        return 3;                                                                          /* return error */
    }
    if (handle->delay_ms == NULL)                                                          /* check delay_ms */
    {
        handle->debug_print("w25q64: delay_ms is null.\n");                                /* delay_ms is null */
       
        return 3;                                                                          /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                          /* spi interface */
    {
        res = handle->spi_qspi_init();                                                     /* spi init */
        if (res != 0)                                                                      /* check result */
        {
            handle->debug_print("w25q64: spi init failed.\n");                             /* spi init failed */
           
            return 1;                                                                      /* return error */
        }
        if (handle->dual_quad_spi_enable != 0)                                             /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle,
                                           W25QXX_COMMAND_RELEASE_POWER_DOWN, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           3 * 8, NULL, 0x00,
                                          (uint8_t *)&id, 1, 1);                           /* spi write read */
            if (res != 0)                                                                  /* check result */
            {
                handle->debug_print("w25q64: release power down failed.\n");               /* release power down failed */
                (void)handle->spi_qspi_deinit();                                           /** deinit */
                
                return 1;                                                                  /* return error */
            }
            res = a_w25q64_qspi_write_read(handle,
                                           W25QXX_COMMAND_ENABLE_RESET, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                              /* spi write read */
            if (res != 0)                                                                  /* check result */
            {
                handle->debug_print("w25q64: enable reset failed.\n");                     /* enable reset failed */
                (void)handle->spi_qspi_deinit();                                           /** deinit */
                
                return 7;                                                                  /* return error */
            }
            res = a_w25q64_qspi_write_read(handle,
                                           W25QXX_COMMAND_RESET_DEVICE, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                              /* spi write read */
            if (res != 0)                                                                  /* check result */
            {
                handle->debug_print("w25q64: reset device failed.\n");                     /* reset device failed */
                (void)handle->spi_qspi_deinit();                                           /** deinit */
                
                return 7;                                                                  /* return error */
            }
            handle->delay_ms(10);                                                          /* delay 10 ms */
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_MANUFACTURER, 1,
                                           0x00000000, 1, 3,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                          (uint8_t *)out, 2, 1);                           /* qspi write read */
            if (res != 0)                                                                  /* check result */
            {
                handle->debug_print("w25q64: get manufacturer device id failed.\n");       /* get manufacturer device id failed */
                (void)handle->spi_qspi_deinit();                                           /** deinit */
                
                return 1;                                                                  /* return error */
            }
            id = (uint16_t)out[0] << 8 | out[1];                                           /* set id */
            if (id != handle->type)                                                        /* check id */
            {
                handle->debug_print("w25q64: id is invalid.\n");                           /* id is invalid */
                (void)handle->spi_qspi_deinit();                                           /** deinit */
                
                return 6;                                                                  /* return error */
            }
            if (handle->type >= W25Q256)
            {
                res = a_w25q64_qspi_write_read(handle, 0xE9, 1,
                                               0x00000000, 0, 0,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0x00,
                                               NULL, 0, 0);                                /* qspi write read */
                if (res != 0)                                                              /* check result */
                {
                    handle->debug_print("w25q64: enter 3 byte mode failed.\n");            /* enter 3 byte mode failed */
                    (void)handle->spi_qspi_deinit();                                       /** deinit */
                    
                    return 1;                                                              /* return error */
                }
            }
        }
        else                                                                               /* single spi */
        {
            buf[0] = W25QXX_COMMAND_RELEASE_POWER_DOWN;                                    /* release power down command */
            buf[1] = 0xFF;                                                                 /* dummy */
            buf[2] = 0xFF;                                                                 /* dummy */
            buf[3] = 0xFF;                                                                 /* dummy */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 4,
                                         (uint8_t *)&id, 1);                               /* spi write read */
            if (res != 0)                                                                  /* check result */
            {
                handle->debug_print("w25q64: release power down failed.\n");               /* release power down failed */
                (void)handle->spi_qspi_deinit();                                           /** deinit */
                
                return 1;                                                                  /* return error */
            }
            buf[0] = W25QXX_COMMAND_ENABLE_RESET;                                          /* enable reset command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);             /* spi write read */
            if (res != 0)                                                                  /* check result */
            {
                handle->debug_print("w25q64: enable reset failed.\n");                     /* enable reset failed */
                (void)handle->spi_qspi_deinit();                                           /** deinit */
                
                return 7;                                                                  /* return error */
            }
            buf[0] = W25QXX_COMMAND_RESET_DEVICE;                                          /* reset device command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);             /* spi write read */
            if (res != 0)                                                                  /* check result */
            {
                handle->debug_print("w25q64: reset device failed.\n");                     /* reset device failed */
                (void)handle->spi_qspi_deinit();                                           /** deinit */
                
                return 7;                                                                  /* return error */
            }
            handle->delay_ms(10);                                                          /* delay 10 ms */
            buf[0] = W25QXX_COMMAND_READ_MANUFACTURER;                                     /* read manufacturer command */
            buf[1] = 0x00;                                                                 /* dummy */
            buf[2] = 0x00;                                                                 /* dummy */
            buf[3] = 0x00;                                                                 /* dummy */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 4,
                                         (uint8_t *)out, 2);                               /* spi write read */
            if (res != 0)                                                                  /* check result */
            {
                handle->debug_print("w25q64: get manufacturer device id failed.\n");       /* get manufacturer device id failed */
                (void)handle->spi_qspi_deinit();                                           /** deinit */
                
                return 4;                                                                  /* return error */
            }
            id = (uint16_t)out[0] << 8 | out[1];                                           /* set id */
            if (id != handle->type)                                                        /* check id */
            {
                handle->debug_print("w25q64: id is invalid.\n");                           /* id is invalid */
                (void)handle->spi_qspi_deinit();                                           /** deinit */
                
                return 6;                                                                  /* return error */
            }
            if (handle->type >= W25Q256)
            {
                buf[0] = 0xE9;                                                             /* 3 byte mode */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);         /* spi write read */
                if (res != 0)                                                              /* check result */
                {
                    handle->debug_print("w25q64: set address mode failed.\n");             /* set address mode failed */
                    (void)handle->spi_qspi_deinit();                                       /** deinit */
                    
                    return 8;                                                              /* return error */
                }
            }
        }
    }
    else
    {
        res = handle->spi_qspi_init();                                                     /* qspi init */
        if (res != 0)                                                                      /* check result */
        {
            handle->debug_print("w25q64: qspi init failed.\n");                            /* qspi init failed */
           
            return 1;                                                                      /* return error */
        }
        res = a_w25q64_qspi_write_read(handle,
                                       W25QXX_COMMAND_RELEASE_POWER_DOWN, 1,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       3 * 8, NULL, 0x00,
                                      (uint8_t *)&id, 1, 1);                               /* spi write read */
        if (res != 0)                                                                      /* check result */
        {
            handle->debug_print("w25q64: release power down failed.\n");                   /* release power down failed */
            (void)handle->spi_qspi_deinit();                                               /** deinit */
            
            return 1;                                                                      /* return error */
        }
        res = a_w25q64_qspi_write_read(handle,
                                       W25QXX_COMMAND_ENABLE_RESET, 1,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                                  /* spi write read */
        if (res != 0)                                                                      /* check result */
        {
            handle->debug_print("w25q64: enable reset failed.\n");                         /* enable reset failed */
            (void)handle->spi_qspi_deinit();                                               /** deinit */
            
            return 7;                                                                      /* return error */
        }
        res = a_w25q64_qspi_write_read(handle,
                                       W25QXX_COMMAND_RESET_DEVICE, 1,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                                  /* spi write read */
        if (res != 0)                                                                      /* check result */
        {
            handle->debug_print("w25q64: reset device failed.\n");                         /* reset device failed */
            (void)handle->spi_qspi_deinit();                                               /** deinit */
            
            return 7;                                                                      /* return error */
        }
        handle->delay_ms(10);                                                              /* delay 10 ms */
        res = a_w25q64_qspi_write_read(handle,
                                       W25QXX_COMMAND_READ_STATUS_REG2, 1,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                      (uint8_t *)&status, 1, 1);                           /* spi write read */
        if (res != 0)                                                                      /* check result */
        {
            handle->debug_print("w25q64: read status 2 failed.\n");                        /* read status 2 failed */
            (void)handle->spi_qspi_deinit();                                               /** deinit */
            
            return 5;                                                                      /* return error */
        }
        if ((status & 0x02) == 0)                                                          /* check status */
        {
            res = a_w25q64_qspi_write_read(handle,
                                           W25QXX_COMMAND_VOLATILE_SR_WRITE_ENABLE, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                              /* spi write read */
            if (res != 0)                                                                  /* check result */
            {
                handle->debug_print("w25q64: set sr write enable failed.\n");              /* set sr write enable failed */
                (void)handle->spi_qspi_deinit();                                           /** deinit */
                
                return 5;                                                                  /* return error */
            }
            res = a_w25q64_qspi_write_read(handle,
                                           W25QXX_COMMAND_WRITE_STATUS_REG2, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                              /* spi write read */
            if (res != 0)                                                                  /* check result */
            {
                handle->debug_print("w25q64: write status 2 failed.\n");                   /* write status 2 failed */
                (void)handle->spi_qspi_deinit();                                           /** deinit */
                
                return 5;                                                                  /* return error */
            }
        }
        res = a_w25q64_qspi_write_read(handle,
                                       W25QXX_COMMAND_ENTER_QSPI_MODE, 1,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                                  /* spi write read */
        if (res != 0)                                                                      /* check result */
        {
            handle->debug_print("w25q64: enter qspi failed.\n");                           /* enter qspi failed */
            (void)handle->spi_qspi_deinit();                                               /** deinit */
            
            return 5;                                                                      /* return error */
        }
        handle->delay_ms(10);                                                              /* delay 10 ms */
        buf[0] = 3 << 4;                                                                   /* set 8 read dummy */
        handle->param = buf[0];                                                            /* set param */
        handle->dummy = 8;                                                                 /* set dummy */
        res = a_w25q64_qspi_write_read(handle, 0xC0, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0, (uint8_t *)buf, 1,
                                       NULL, 0x00, 4);                                     /* qspi write read */
        if (res != 0)                                                                      /* check result */
        {
            handle->debug_print("w25q64: set read parameters failed.\n");                  /* set read parameters failed */
            (void)handle->spi_qspi_deinit();                                               /** deinit */
            
            return 5;                                                                      /* return error */
        }
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_MANUFACTURER, 4,
                                       0x00000000, 4, 3,
                                       0x00000000, 0x00, 0x00,
                                       0, NULL, 0x00,
                                      (uint8_t *)out, 2, 4);                               /* qspi write read */
        if (res != 0)                                                                      /* check result */
        {
            handle->debug_print("w25q64: get manufacturer device id failed.\n");           /* get manufacturer device id failed */
            (void)handle->spi_qspi_deinit();                                               /** deinit */
            
            return 1;                                                                      /* return error */
        }
        id = (uint16_t)out[0] << 8 | out[1];                                               /* set id */
        if (id != handle->type)                                                            /* check id */
        {
            handle->debug_print("w25q64: id is invalid.\n");                               /* id is invalid */
            (void)handle->spi_qspi_deinit();                                               /** deinit */
            
            return 6;                                                                      /* return error */
        }
        if (handle->type >= W25Q256)
        {
            res = a_w25q64_qspi_write_read(handle, 0xE9, 4,
                                           0x00000000, 0, 0,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                           NULL, 0, 0);                                    /* qspi write read */
            if (res != 0)                                                                  /* check result */
            {
                handle->debug_print("w25q64: enter 3 byte mode failed.\n");                /* enter 3 byte mode failed */
                (void)handle->spi_qspi_deinit();                                           /** deinit */
                
                return 1;                                                                  /* return error */
            }
        }
    }
    handle->address_mode = W25QXX_ADDRESS_MODE_3_BYTE;                                     /* set address mode */
    handle->inited = 1;                                                                    /* initialize inited */
    
    return 0;                                                                              /* success return 0 */
}

/**
 * @brief     close the chip
 * @param[in] *handle points to a w25q64 handle structure
 * @return    status code
 *            - 0 success
 *            - 1 spi or qspi deinit failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 power down failed
 * @note      none
 */
uint8_t w25q64_deinit(w25q64_handle_t *handle)
{
    uint8_t res;
    uint8_t buf[1];
    
    if (handle == NULL)                                                            /* check handle */
    {
        return 2;                                                                  /* return error */
    }   
    if (handle->inited != 1)                                                       /* check handle initialization */
    {
        return 3;                                                                  /* return error */
    }

    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                  /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                     /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_POWER_DOWN, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                           NULL, 0x00, 0);                         /* spi write read */
            if (res != 0)                                                          /* check result */
            {
                handle->debug_print("w25q64: power down failed.\n");               /* power down failed */
               
                return 4;                                                          /* return error */
            }
        }
        else                                                                       /* single spi */
        {
            buf[0] = W25QXX_COMMAND_POWER_DOWN;                                    /* power down command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf,
                                          1, NULL, 0);                             /* spi write read */
            if (res != 0)                                                          /* check result */
            {
                handle->debug_print("w25q64: power down failed.\n");               /* power down failed */
               
                return 4;                                                          /* return error */
            }
        }
    }
    else                                                                           /* qspi interface */
    {
        res = a_w25q64_qspi_write_read(handle, 0xFF, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0, NULL, 0x00,
                                       NULL, 0x00, 0);                             /* spi write read */
        if (res != 0)                                                              /* check result */
        {
            handle->debug_print("w25q64: exit qspi mode failed.\n");               /* exit qspi mode failed */
           
            return 1;                                                              /* return error */
        }
        handle->delay_ms(10);                                                      /* delay 10 ms */
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_POWER_DOWN, 1,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0, NULL, 0x00,
                                       NULL, 0x00, 0);                             /* spi write read */
        if (res != 0)                                                              /* check result */
        {
            handle->debug_print("w25q64: power down failed.\n");                   /* power down failed */
           
            return 4;                                                              /* return error */
        }
    }
    res = handle->spi_qspi_deinit();                                               /* qspi deinit */
    if (res != 0)                                                                  /* check result */
    {
        handle->debug_print("w25q64: spi or qspi deinit failed.\n");               /* spi or qspi deinit failed */
       
        return 1;                                                                  /* return error */
    }
    
    return 0;                                                                      /* success return 0 */
}

/**
 * @brief      read data
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[in]  addr is the read address
 * @param[out] *data points to a data buffer
 * @param[in]  len is the data length
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 *             - 2 handle is NULL
 *             - 3 handle is not initialized
 *             - 4 address mode is invalid
 * @note       none
 */
uint8_t w25q64_read(w25q64_handle_t *handle, uint32_t addr, uint8_t *data, uint32_t len)
{
    uint8_t res;
    uint8_t buf[6];
    
    if (handle == NULL)                                                                                   /* check handle */
    {
        return 2;                                                                                         /* return error */
    }   
    if (handle->inited != 1)                                                                              /* check handle initialization */
    {
        return 3;                                                                                         /* return error */
    }
    
    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                         /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                            /* enable dual quad spi */
        {
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                       /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                              /* >128Mb */
                {
                    res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00, NULL, 0x00,
                                                   NULL, 0x00, 0x00);                                     /* qspi write read */
                    if (res != 0)                                                                         /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                            /* write enable failed */
                       
                        return 1;                                                                         /* return error */
                    }
                    buf[0] = (addr >> 24) & 0xFF;                                                         /* 31 - 24 bits */
                    res = a_w25q64_qspi_write_read(handle, 0xC5, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0, (uint8_t *)buf, 0x01,
                                                   NULL, 0x00, 1);                                        /* spi write read */
                    if (res != 0)                                                                         /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");            /* write extended addr register failed */
                       
                        return 1;                                                                         /* return error */
                    }
                }
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ, 1,
                                               addr, 1, 3,
                                               0x00000000, 0x00, 0x00,
                                               8, NULL, 0x00,                                             /* spi write */
                                               data, len, 1);                                             /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: fast read failed.\n");                                   /* fast read failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ, 1,
                                               addr, 1, 4,
                                               0x00000000, 0x00, 0x00,
                                               8, NULL, 0x00,                                             /* spi write */
                                               data, len, 1);                                             /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: fast read failed.\n");                                   /* fast read failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                /* address mode is invalid */
               
                return 4;                                                                                 /* return error */
            }
        }
        else                                                                                              /* single spi */
        {
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                       /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                              /* >128Mb */
                {
                    buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                 /* write enable command */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                    /* spi write read */
                    if (res != 0)                                                                         /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                            /* write enable failed */
                       
                        return 1;                                                                         /* return error */
                    }
                    buf[0] = 0xC5;                                                                        /* write extended addr register command */
                    buf[1] = (addr >> 24) & 0xFF;                                                         /* 31 - 24 bits */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 2, NULL, 0);                    /* spi write read */
                    if (res != 0)                                                                         /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");            /* write extended addr register failed */
                       
                        return 1;                                                                         /* return error */
                    }
                }
                buf[0] = W25QXX_COMMAND_FAST_READ;                                                        /* fast read command */
                buf[1] = (addr >> 16) & 0xFF;                                                             /* 23 - 16 bits */
                buf[2] = (addr >> 8) & 0xFF;                                                              /* 15 - 8  bits */
                buf[3] = (addr >> 0) & 0xFF;                                                              /* 7 - 0 bits */
                buf[4] = 0x00;                                                                            /* dummy */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 5, (uint8_t *)data, (uint32_t)len); /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: fast read failed.\n");                                   /* fast read failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE)
                    && (handle->type >= W25Q256))                                                         /* check address mode */
            {
                buf[0] = W25QXX_COMMAND_FAST_READ;                                                        /* fast read command */
                buf[1] = (addr >> 24) & 0xFF;                                                             /* 31 - 24 bits */
                buf[2] = (addr >> 16) & 0xFF;                                                             /* 23 - 16 bits */
                buf[3] = (addr >> 8) & 0xFF;                                                              /* 15 - 8  bits */
                buf[4] = (addr >> 0) & 0xFF;                                                              /* 7 - 0 bits */
                buf[5] = 0x00;                                                                            /* dummy */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 6, (uint8_t *)data, (uint32_t)len); /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: fast read failed.\n");                                   /* fast read failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                /* address mode is invalid */
               
                return 4;                                                                                 /* return error */
            }
        }
    }
    else                                                                                                  /* qspi interface */
    {
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                           /* 3 address mode */
        {
            if (handle->type >= W25Q256)                                                                  /* >128Mb */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                         /* qspi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: write enable failed.\n");                                /* write enable failed */
                   
                    return 1;                                                                             /* return error */
                }
                buf[0] = (addr >> 24) & 0xFF;                                                             /* 31 - 24 bits */
                res = a_w25q64_qspi_write_read(handle, 0xC5, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, (uint8_t *)buf, 0x01,
                                               NULL, 0x00, 4);                                            /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: write extended addr register failed.\n");                /* write extended addr register failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ, 4,
                                           addr, 4, 3,
                                           0x00000000, 0x00, 0x00,
                                           handle->dummy, NULL, 0x00,                                     /* spi write */
                                           data, len, 4);                                                 /* spi write read */
            if (res != 0)                                                                                 /* check result */
            {
                handle->debug_print("w25q64: fast read failed.\n");                                       /* fast read failed */
               
                return 1;                                                                                 /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ, 4,
                                           addr, 4, 4,
                                           0x00000000, 0x00, 0x00,
                                           handle->dummy, NULL, 0x00,                                     /* spi write */
                                           data, len, 4);                                                 /* spi write read */
            if (res != 0)                                                                                 /* check result */
            {
                handle->debug_print("w25q64: fast read failed.\n");                                       /* fast read failed */
               
                return 1;                                                                                 /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                                    /* address mode is invalid */
           
            return 4;                                                                                     /* return error */
        }
    }
    
    return 0;                                                                                             /* success return 0 */
}

/**
 * @brief      read data
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[in]  addr is the read address
 * @param[out] *data points to a data buffer
 * @param[in]  len is the data length
 * @return     status code
 *             - 0 success
 *             - 1 read failed
 * @note       none
 */
static uint8_t a_w25q64_read(w25q64_handle_t *handle, uint32_t addr, uint8_t *data, uint32_t len)
{
    uint8_t res;
    uint8_t buf[6];

    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                         /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                            /* enable dual quad spi */
        {
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                       /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                              /* >128Mb */
                {
                    res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00, NULL, 0x00,
                                                   NULL, 0x00, 0x00);                                     /* qspi write read */
                    if (res != 0)                                                                         /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                            /* write enable failed */
                       
                        return 1;                                                                         /* return error */
                    }
                    buf[0] = (addr >> 24) & 0xFF;                                                         /* 31 - 24 bits */
                    res = a_w25q64_qspi_write_read(handle, 0xC5, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0, (uint8_t *)buf, 0x01,
                                                   NULL, 0x00, 1);                                        /* spi write read */
                    if (res != 0)                                                                         /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");            /* write extended addr register failed */
                       
                        return 1;                                                                         /* return error */
                    }
                }
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ, 1,
                                               addr, 1, 3,
                                               0x00000000, 0x00, 0x00,
                                               8, NULL, 0x00,
                                               data, len, 1);                                             /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: fast read failed.\n");                                   /* fast read failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ, 1,
                                               addr, 1, 4,
                                               0x00000000, 0x00, 0x00,
                                               8, NULL, 0x00,
                                               data, len, 1);                                             /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: fast read failed.\n");                                   /* fast read failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                /* address mode is invalid */
               
                return 1;                                                                                 /* return error */
            }
        }
        else
        {
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                       /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                              /* >128Mb */
                {
                    buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                 /* write enable command */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                    /* spi write read */
                    if (res != 0)                                                                         /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                            /* write enable failed */
                       
                        return 1;                                                                         /* return error */
                    }
                    buf[0] = 0xC5;                                                                        /* write extended addr register command */
                    buf[1] = (addr >> 24) & 0xFF;                                                         /* 31 - 24 bits */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 2, NULL, 0);                    /* spi write read */
                    if (res != 0)                                                                         /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");            /* write extended addr register failed */
                       
                        return 1;                                                                         /* return error */
                    }
                }
                buf[0] = W25QXX_COMMAND_FAST_READ;                                                        /* fast read command */
                buf[1] = (addr >> 16) & 0xFF;                                                             /* 23 - 16 bits */
                buf[2] = (addr >> 8) & 0xFF;                                                              /* 15 - 8  bits */
                buf[3] = (addr >> 0) & 0xFF;                                                              /* 7 - 0 bits */
                buf[4] = 0x00;                                                                            /* dummy */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 5, (uint8_t *)data, (uint32_t)len); /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: fast read failed.\n");                                   /* fast read failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))   /* check address mode */
            {
                buf[0] = W25QXX_COMMAND_FAST_READ;                                                        /* fast read command */
                buf[1] = (addr >> 24) & 0xFF;                                                             /* 31 - 24 bits */
                buf[2] = (addr >> 16) & 0xFF;                                                             /* 23 - 16 bits */
                buf[3] = (addr >> 8) & 0xFF;                                                              /* 15 - 8  bits */
                buf[4] = (addr >> 0) & 0xFF;                                                              /* 7 - 0 bits */
                buf[5] = 0x00;                                                                            /* dummy */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 6, (uint8_t *)data, (uint32_t)len); /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: fast read failed.\n");                                   /* fast read failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                /* address mode is invalid */
               
                return 1;                                                                                 /* return error */
            }
        }
    }
    else                                                                                                  /* qspi interface */
    {
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                           /* 3 address mode */
        {
            if (handle->type >= W25Q256)                                                                  /* >128Mb */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                         /* qspi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: write enable failed.\n");                                /* write enable failed */
                   
                    return 1;                                                                             /* return error */
                }
                buf[0] = (addr >> 24) & 0xFF;                                                             /* 31 - 24 bits */
                res = a_w25q64_qspi_write_read(handle, 0xC5, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, (uint8_t *)buf, 0x01,
                                               NULL, 0x00, 4);                                            /* spi write read */
                if (res != 0)                                                                             /* check result */
                {
                    handle->debug_print("w25q64: write extended addr register failed.\n");                /* write extended addr register failed */
                   
                    return 1;                                                                             /* return error */
                }
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ, 4,
                                           addr, 4, 3,
                                           0x00000000, 0x00, 0x00,
                                           handle->dummy, NULL, 0x00,                                     /* spi write */
                                           data, len, 4);                                                 /* spi write read */
            if (res != 0)                                                                                 /* check result */
            {
                handle->debug_print("w25q64: fast read failed.\n");                                       /* fast read failed */
               
                return 1;                                                                                 /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_FAST_READ, 4,
                                           addr, 4, 4,
                                           0x00000000, 0x00, 0x00,
                                           handle->dummy, NULL, 0x00,                                     /* spi write */
                                           data, len, 4);                                                 /* spi write read */
            if (res != 0)                                                                                 /* check result */
            {
                handle->debug_print("w25q64: fast read failed.\n");                                       /* fast read failed */
               
                return 1;                                                                                 /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                                    /* address mode is invalid */
           
            return 1;                                                                                     /* return error */
        }
    }
    
    return 0;                                                                                             /* success return 0 */
}

/**
 * @brief     erase the sector
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] addr is the erase address
 * @return    status code
 *            - 0 success
 *            - 1 sector erase failed
 * @note      none
 */
static uint8_t a_w25q64_erase_sector(w25q64_handle_t *handle, uint32_t addr)
{
    uint8_t res;
    uint8_t status;
    uint32_t timeout;
    uint8_t buf[5];

    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                           /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                              /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                               /* qspi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                      /* write enable failed */
               
                return 1;                                                                                   /* return error */
            }
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                         /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                                /* >128Mb */
                {
                    buf[0] = (addr >> 24) & 0xFF;                                                           /* 31 - 24 bits */
                    res = a_w25q64_qspi_write_read(handle, 0xC5, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0, (uint8_t *)buf, 0x01,
                                                   NULL, 0x00, 1);                                          /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");              /* write extended addr register failed */
                       
                        return 1;                                                                           /* return error */
                    }
                    res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00, NULL, 0x00,
                                                   NULL, 0x00, 0x00);                                       /* qspi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                              /* write enable failed */
                       
                        return 1;                                                                           /* return error */
                    }
                }
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_SECTOR_ERASE_4K, 1,
                                               addr, 1, 3,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: sector erase 4k failed.\n");                               /* sector erase 4k failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_SECTOR_ERASE_4K, 1,
                                               addr, 1, 4,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: sector erase 4k failed.\n");                               /* sector erase 4k failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                  /* address mode is invalid */
               
                return 1;                                                                                   /* return error */
            }
            
            timeout = 400;                                                                                  /* max 400 ms */
            while (timeout != 0)                                                                            /* check timeout */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0,
                                              (uint8_t *)&status, 1, 1);                                    /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                                   /* get status1 failed */
                   
                    return 1;                                                                               /* return error */
                }
                if ((status & 0x01) == 0x00)                                                                /* check status */
                {
                    break;                                                                                  /* break */
                }
                timeout--;                                                                                  /* timeout-- */
                handle->delay_ms(1);                                                                        /* delay 1 ms */
            }
            if (timeout == 0)
            {
                handle->debug_print("w25q64: sector erase 4k timeout.\n");                                  /* sector erase 4k timeout */
               
                return 1;                                                                                   /* return error */
            }
        }
        else                                                                                                /* single spi */
        {
            buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                           /* write enable command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                              /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                      /* write enable failed */
               
                return 1;                                                                                   /* return error */
            }
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                         /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                                /* >128Mb */
                {
                    buf[0] = 0xC5;                                                                          /* write extended addr register command */
                    buf[1] = (addr >> 24) & 0xFF;                                                           /* 31 - 24 bits */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 2, NULL, 0);                      /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");              /* write extended addr register failed */
                       
                        return 1;                                                                           /* return error */
                    }
                    buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                   /* write enable command */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                      /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                              /* write enable failed */
                       
                        return 1;                                                                           /* return error */
                    }
                }
                buf[0] = W25QXX_COMMAND_SECTOR_ERASE_4K;                                                    /* sector erase 4k command */
                buf[1] = (addr >> 16) & 0xFF;                                                               /* 23 - 16 bits */
                buf[2] = (addr >> 8) & 0xFF;                                                                /* 15 - 8  bits */
                buf[3] = (addr >> 0) & 0xFF;                                                                /* 7 - 0 bits */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 4, NULL, 0);                          /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: sector erase 4k failed.\n");                               /* sector erase 4k failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                buf[0] = W25QXX_COMMAND_SECTOR_ERASE_4K;                                                    /* sector erase 4k command */
                buf[1] = (addr >> 24) & 0xFF;                                                               /* 31 - 24 bits */
                buf[2] = (addr >> 16) & 0xFF;                                                               /* 23 - 16 bits */
                buf[3] = (addr >> 8) & 0xFF;                                                                /* 15 - 8  bits */
                buf[4] = (addr >> 0) & 0xFF;                                                                /* 7 - 0 bits */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 5, NULL, 0);                          /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: sector erase 4k failed.\n");                               /* sector erase 4k failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                  /* address mode is invalid */
               
                return 1;                                                                                   /* return error */
            }
            
            timeout = 400;                                                                                  /* max 400 ms */
            while (timeout != 0)                                                                            /* check timeout */
            {
                buf[0] = W25QXX_COMMAND_READ_STATUS_REG1;                                                   /* read status1 command */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, (uint8_t *)&status, 1);            /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                                   /* get status1 failed */
                   
                    return 1;                                                                               /* return error */
                }
                if ((status & 0x01) == 0x00)                                                                /* check status */
                {
                    break;                                                                                  /* break */
                }
                timeout--;                                                                                  /* timeout-- */
                handle->delay_ms(1);                                                                        /* delay 1 ms */
            }
            if (timeout == 0)
            {
                handle->debug_print("w25q64: sector erase 4k timeout.\n");                                  /* sector erase 4k timeout */
               
                return 1;                                                                                   /* return error */
            }
        }
    }
    else
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                                                   /* qspi write read */
        if (res != 0)                                                                                       /* check result */
        {
            handle->debug_print("w25q64: write enable failed.\n");                                          /* write enable failed */
           
            return 1;                                                                                       /* return error */
        }
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                             /* 3 address mode */
        {
            if (handle->type >= W25Q256)                                                                    /* >128Mb */
            {
                buf[0] = (addr >> 24) & 0xFF;                                                               /* 31 - 24 bits */
                res = a_w25q64_qspi_write_read(handle, 0xC5, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, (uint8_t *)buf, 0x01,
                                               NULL, 0x00, 4);                                              /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: write extended addr register failed.\n");                  /* write extended addr register failed */
                   
                    return 1;                                                                               /* return error */
                }
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* qspi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: write enable failed.\n");                                  /* write enable failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_SECTOR_ERASE_4K, 4,
                                           addr, 4, 3,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                               /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: sector erase 4k failed.\n");                                   /* sector erase 4k failed */
               
                return 1;                                                                                   /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_SECTOR_ERASE_4K, 4,
                                           addr, 4, 4,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                               /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: sector erase 4k failed.\n");                                   /* sector erase 4k failed */
               
                return 1;                                                                                   /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                                      /* address mode is invalid */
           
            return 1;                                                                                       /* return error */
        }
        
        timeout = 400;                                                                                      /* max 400 ms */
        while (timeout != 0)                                                                                /* check timeout */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 4,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0,
                                          (uint8_t *)&status, 1, 4);                                        /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: get status1 failed.\n");                                       /* get status1 failed */
               
                return 1;                                                                                   /* return error */
            }
            if ((status & 0x01) == 0x00)                                                                    /* check status */
            {
                break;                                                                                      /* break */
            }
            timeout--;                                                                                      /* timeout-- */
            handle->delay_ms(1);                                                                            /* delay 1 ms */
        }
        if (timeout == 0)
        {
            handle->debug_print("w25q64: sector erase 4k timeout.\n");                                      /* sector erase 4k timeout */
           
            return 1;                                                                                       /* return error */
        }
    }
    
    return 0;                                                                                               /* success return 0 */
}

/**
 * @brief     page program
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] addr is the programming address
 * @param[in] *data points to a data buffer
 * @param[in] len is the data length
 * @return    status code
 *            - 0 success
 *            - 1 page program failed
 * @note      none
 */
static uint8_t a_w25q64_page_program(w25q64_handle_t *handle, uint32_t addr, uint8_t *data, uint16_t len)
{
    uint8_t res;
    uint8_t status;
    uint32_t timeout;
    uint8_t buf[2];

    if (handle->spi_qspi == W25QXX_INTERFACE_SPI)                                                           /* spi interface */
    {
        if (handle->dual_quad_spi_enable != 0)                                                              /* enable dual quad spi */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0x00, NULL, 0x00,
                                           NULL, 0x00, 0x00);                                               /* qspi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                      /* write enable failed */
               
                return 1;                                                                                   /* return error */
            }
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                         /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                                /* >128Mb */
                {
                    buf[0] = (addr >> 24) & 0xFF;                                                           /* 31 - 24 bits */
                    res = a_w25q64_qspi_write_read(handle, 0xC5, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0, (uint8_t *)buf, 0x01,
                                                   NULL, 0x00, 1);                                          /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");              /* write extended addr register failed */
                       
                        return 1;                                                                           /* return error */
                    }
                    res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 1,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00000000, 0x00, 0x00,
                                                   0x00, NULL, 0x00,
                                                   NULL, 0x00, 0x00);                                       /* qspi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                              /* write enable failed */
                       
                        return 1;                                                                           /* return error */
                    }
                }
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_PAGE_PROGRAM, 1,
                                               addr, 1, 3,
                                               0x00000000, 0x00, 0x00,
                                               0, data, len,
                                               NULL, 0x00, 1);                                              /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: page program failed.\n");                                  /* page program failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_PAGE_PROGRAM, 1,
                                               addr, 1, 4,
                                               0x00000000, 0x00, 0x00,
                                               0, data, len,
                                               NULL, 0x00, 1);                                              /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: page program failed.\n");                                  /* page program failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                  /* address mode is invalid */
               
                return 1;                                                                                   /* return error */
            }
            
            timeout = 3 * 100;                                                                              /* max 3 ms */
            while (timeout != 0)                                                                            /* check timeout */
            {
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 1,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, NULL, 0,
                                              (uint8_t *)&status, 1, 1);                                    /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: page program failed.\n");                                  /* page program failed */
                   
                    return 1;                                                                               /* return error */
                }
                if ((status & 0x01) == 0x00)                                                                /* check status */
                {
                    break;                                                                                  /* break */
                }
                timeout--;                                                                                  /* timeout-- */
                handle->delay_us(10);                                                                       /* delay 10 us */
            }
            if (timeout == 0)
            {
                handle->debug_print("w25q64: page program timeout.\n");                                     /* page program timeout */
               
                return 1;                                                                                   /* return error */
            }
        }
        else                                                                                                /* single spi */
        {
            buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                           /* write enable command */
            res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                              /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: write enable failed.\n");                                      /* write enable failed */
               
                return 1;                                                                                   /* return error */
            }
            if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                         /* 3 address mode */
            {
                if (handle->type >= W25Q256)                                                                /* >128Mb */
                {
                    buf[0] = 0xC5;                                                                          /* write extended addr register command */
                    buf[1] = (addr >> 24) & 0xFF;                                                           /* 31 - 24 bits */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 2, NULL, 0);                      /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write extended addr register failed.\n");              /* write extended addr register failed */
                       
                        return 1;                                                                           /* return error */
                    }
                    buf[0] = W25QXX_COMMAND_WRITE_ENABLE;                                                   /* write enable command */
                    res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, NULL, 0);                      /* spi write read */
                    if (res != 0)                                                                           /* check result */
                    {
                        handle->debug_print("w25q64: write enable failed.\n");                              /* write enable failed */
                       
                        return 1;                                                                           /* return error */
                    }
                }
                handle->buf[0] = W25QXX_COMMAND_PAGE_PROGRAM;                                               /* page program command */
                handle->buf[1] = (addr >> 16) & 0xFF;                                                       /* 23 - 16 bits */
                handle->buf[2] = (addr >> 8) & 0xFF;                                                        /* 15 - 8  bits */
                handle->buf[3] = (addr >> 0) & 0xFF;                                                        /* 7 - 0 bits */
                memcpy(&handle->buf[4], data, len);                                                         /* copy data */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)handle->buf, 4 + len, NULL, 0);            /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: page program failed.\n");                                  /* page program failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE)
                     && (handle->type >= W25Q256))                                                          /* 4 address mode */
            {
                handle->buf[0] = W25QXX_COMMAND_PAGE_PROGRAM;                                               /* page program command */
                handle->buf[1] = (addr >> 24) & 0xFF;                                                       /* 31 - 24 bits */
                handle->buf[2] = (addr >> 16) & 0xFF;                                                       /* 23 - 16 bits */
                handle->buf[3] = (addr >> 8) & 0xFF;                                                        /* 15 - 8  bits */
                handle->buf[4] = (addr >> 0) & 0xFF;                                                        /* 7 - 0 bits */
                memcpy(&handle->buf[5], data, len);                                                         /* copy data */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)handle->buf, 5 + len, NULL, 0);            /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: page program failed.\n");                                  /* page program failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            else
            {
                handle->debug_print("w25q64: address mode is invalid.\n");                                  /* address mode is invalid */
               
                return 1;                                                                                   /* return error */
            }
            
            timeout = 3 * 100;                                                                              /* max 3 ms */
            while (timeout != 0)                                                                            /* check timeout */
            {
                buf[0] = W25QXX_COMMAND_READ_STATUS_REG1;                                                   /* read status1 command */
                res = a_w25q64_spi_write_read(handle, (uint8_t *)buf, 1, (uint8_t *)&status, 1);            /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: get status1 failed.\n");                                   /* get status1 failed */
                   
                    return 1;                                                                               /* return error */
                }
                if ((status & 0x01) == 0x00)                                                                /* check status */
                {
                    break;                                                                                  /* break */
                }
                timeout--;                                                                                  /* timeout-- */
                handle->delay_us(10);                                                                       /* delay 10 us */
            }
            if (timeout == 0)
            {
                handle->debug_print("w25q64: page program timeout.\n");                                     /* page program timeout */
               
                return 1;                                                                                   /* return error */
            }
        }
    }
    else
    {
        res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                       0x00000000, 0x00, 0x00,
                                       0x00000000, 0x00, 0x00,
                                       0x00, NULL, 0x00,
                                       NULL, 0x00, 0x00);                                                   /* qspi write read */
        if (res != 0)                                                                                       /* check result */
        {
            handle->debug_print("w25q64: write enable failed.\n");                                          /* write enable failed */
           
            return 1;                                                                                       /* return error */
        }
        if (handle->address_mode == W25QXX_ADDRESS_MODE_3_BYTE)                                             /* 3 address mode */
        {
            if (handle->type >= W25Q256)                                                                    /* >128Mb */
            {
                buf[0] = (addr >> 24) & 0xFF;                                                               /* 31 - 24 bits */
                res = a_w25q64_qspi_write_read(handle, 0xC5, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0, (uint8_t *)buf, 0x01,
                                               NULL, 0x00, 4);                                              /* spi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: write extended addr register failed.\n");                  /* write extended addr register failed */
                   
                    return 1;                                                                               /* return error */
                }
                res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_WRITE_ENABLE, 4,
                                               0x00000000, 0x00, 0x00,
                                               0x00000000, 0x00, 0x00,
                                               0x00, NULL, 0x00,
                                               NULL, 0x00, 0x00);                                           /* qspi write read */
                if (res != 0)                                                                               /* check result */
                {
                    handle->debug_print("w25q64: write enable failed.\n");                                  /* write enable failed */
                   
                    return 1;                                                                               /* return error */
                }
            }
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_PAGE_PROGRAM, 4,
                                           addr, 4, 3,
                                           0x00000000, 0x00, 0x00,
                                           0, data, len,
                                           NULL, 0x00, 4);                                                  /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: page program failed.\n");                                      /* page program failed */
               
                  return 1;                                                                                 /* return error */
            }
        }
        else if ((handle->address_mode == W25QXX_ADDRESS_MODE_4_BYTE) && (handle->type >= W25Q256))
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_PAGE_PROGRAM, 4,
                                           addr, 4, 4,
                                           0x00000000, 0x00, 0x00,
                                           0, data, len,
                                           NULL, 0x00, 4);                                                  /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: page program failed.\n");                                      /* page program failed */
               
                return 1;                                                                                   /* return error */
            }
        }
        else
        {
            handle->debug_print("w25q64: address mode is invalid.\n");                                      /* address mode is invalid */
           
            return 1;                                                                                       /* return error */
        }
        
        timeout = 3 * 100;                                                                                  /* max 3 ms */
        while (timeout != 0)                                                                                /* check timeout */
        {
            res = a_w25q64_qspi_write_read(handle, W25QXX_COMMAND_READ_STATUS_REG1, 4,
                                           0x00000000, 0x00, 0x00,
                                           0x00000000, 0x00, 0x00,
                                           0, NULL, 0,
                                          (uint8_t *)&status, 1, 4);                                        /* spi write read */
            if (res != 0)                                                                                   /* check result */
            {
                handle->debug_print("w25q64: page program failed.\n");                                      /* page program failed */
               
                return 1;                                                                                   /* return error */
            }
            if ((status & 0x01) == 0x00)                                                                    /* check status */
            {
                break;                                                                                      /* break */
            }
            timeout--;                                                                                      /* timeout-- */
            handle->delay_us(10);                                                                           /* delay 10 us */
        }
        if (timeout == 0)
        {
            handle->debug_print("w25q64: page program timeout.\n");                                         /* page program timeout */
           
            return 1;                                                                                       /* return error */
        }
    }
    
    return 0;                                                                                               /* success return 0 */
}

/**
 * @brief     write with no check
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] addr is the write address
 * @param[in] *data points to a data buffer
 * @param[in] len is the data length
 * @return    status code
 *            - 0 success
 *            - 1 write failed
 * @note      none
 */
static uint8_t a_w25q64_write_no_check(w25q64_handle_t *handle, uint32_t addr, uint8_t *data, uint32_t len)
{
    uint8_t res;
    uint16_t page_remain;
    
    page_remain = 256 - addr % 256;                                         /* get remain */
    if (len <= page_remain)                                                 /* check length */
    {
        page_remain = (uint16_t)len;                                        /* page remain */
    }
    while( 1)                                                               /* loop */
    { 
        res = a_w25q64_page_program(handle, addr, data, page_remain);       /* page program */
        if (res != 0)
        {
            handle->debug_print("w25q64: page program failed.\n");          /* page program failed */
           
            return 1;                                                       /* return error */
        }
        if (len == page_remain)                                             /* check length */
        {
            break;                                                          /* break loop */
        }
        else
        {
            data += page_remain;                                            /* data + page_remain */
            addr += page_remain;                                            /* address + page_remain */
            len -= page_remain;                                             /* length - page_remain */
            if (len > 256)                                                  /* check length */
            {
                page_remain = 256;                                          /* set page remain */
            }
            else
            {
                page_remain = (uint16_t)len;                                /* set length */
            }
        }
    }
    
    return 0;                                                               /* success return 0 */
}

/**
 * @brief     write data
 * @param[in] *handle points to a w25q64 handle structure
 * @param[in] addr is the write address
 * @param[in] *data points to a data buffer
 * @param[in] len is the data length
 * @return    status code
 *            - 0 success
 *            - 1 write failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 *            - 4 read failed
 *            - 5 erase sector failed
 * @note      none
 */
uint8_t w25q64_write(w25q64_handle_t *handle, uint32_t addr, uint8_t *data, uint32_t len)
{
    uint8_t res;
    uint32_t sec_pos;
    uint32_t sec_off;
    uint32_t sec_remain;
    uint32_t i;
    
    if (handle == NULL)                                                                        /* check handle */
    {
        return 2;                                                                              /* return error */
    }   
    if (handle->inited != 1)                                                                   /* check handle initialization */
    {
        return 3;                                                                              /* return error */
    }

    /* Sector position and offset calculation */
    /* determines the sector index containing the starting address, 4096 bytes in a sector. */
    /* calculates which sector this address is in */
    sec_pos = addr / 4096;                                                                     /* get sector position */
    /* calculates the offset within the sector */
    /* calculates which byte of the sector this address is */
    sec_off = addr % 4096;                                                                     /* get sector offset */
    /* computes the number of bytes remaining in the current sector */
    sec_remain = 4096 - sec_off;                                                               /* get sector remain */
    /* if the date length is less than sec_remain 
    the remaining bytes are adjusted to the data length */
    if (len <= sec_remain)                                                                     /* check length */
    {
        sec_remain = len;                                                                      /* set remain */
    }
    while(1)                                                                                   /* loop */
    {   
        /* sec_pos * 4096 is the starting address of the sector, 
        reading the current sector's content within 4096 bytes into a temporary buffer  */ 
        res = a_w25q64_read(handle, sec_pos * 4096, handle->buf_4k, 4096);                     /* read 4k data */
        if (res != 0)
        {
            handle->debug_print("w25q64: read failed.\n");                                     /* read failed */
           
            return 4;                                                                          /* return error */
        }

        /* starting from the offset address of the sector until the end of reading no 0xFF 
            the length of the read bytes will not exceed the size of one sector.
        */
        for (i = 0; i< sec_remain; i++)                                                        /* sec_remain length */
        {
            if (handle->buf_4k[sec_off + i] != 0xFF)                                           /* check 0xFF */
            {
                break;                                                                         /* break loop */
            }
        }

        /* indicates that there is other data starting from the offset address of the sector. */
        /* not all of the remainder of the sector is free area */
        if (i < sec_remain)                                                                    /* not all is 0xFF */
        {
            res = a_w25q64_erase_sector(handle, sec_pos * 4096);                               /* erase sector */
            if (res != 0)
            {
                handle->debug_print("w25q64: erase sector failed.\n");                         /* erase sector failed */
               
                return 5;                                                                      /* return error */
            }

            /* bytes are written sequentially starting from the offset address of the sector's buffer. */
            for (i = 0; i<sec_remain; i++)                                                     /* sec_remain length */
            {
                handle->buf_4k[i + sec_off] = data[i];                                         /* copy data */
            }
            res = a_w25q64_write_no_check(handle, sec_pos * 4096, handle->buf_4k, 4096);       /* write data no check */
            if (res != 0)                                                                      /* check result */
            {
                handle->debug_print("w25q64: write failed.\n");                                /* write failed */
               
                return 1;                                                                      /* return error */
            }
        }
        else
        {
            /* if the sector is a free sector, 
            write data to the sector directly starting from the starting address of the sector. */
            res = a_w25q64_write_no_check(handle, addr, data, sec_remain);                     /* write data */
            if (res != 0)                                                                      /* check result */
            {
                handle->debug_print("w25q64: write failed.\n");                                /* write failed */
               
                return 1;                                                                      /* return error */
            }
        }
        /* Check whether the current remaining data length is equal to the current sector remaining space.
        If they are equal, it means that this sector can be completely processed.*/
        if (len == sec_remain)                                                                 /* check length length*/
        {
            break;                                                                             /* break loop */
        }
        /* if the remaining data length is greater than the remaining space of the current sector,
         need to switch to the next sector to continue processing. */
        else
        {
            /* move to the next sector */
            sec_pos++;                                                                         /* sector++ */
            /* the offset of the new sector is set to 0 */
            sec_off = 0;                                                                       /* set offset */
            /* data pointer offset, skipping the data already processed in the current sector. */
            data += sec_remain;                                                                /* data + remain */
            /* address pointer offset, skipping the address that has been processed in the current sector.
            becomes the starting address of the next sector */
            addr += sec_remain;                                                                /* addr + remain */
            /* reduce the length of data remaining to be processed */
            len -= sec_remain;                                                                 /* len - remain */
            /* if the remaining data length exceeds one sector (4096 bytes), set sec_remain to 4096 */
            if (len > 4096)                                                                    /* check length */
            {
                sec_remain = 4096;                                                             /* set 4096 */
            }
            /* if the remaining data length is one sector or less, sec_remain is set to the remaining data length */
            else
            {
                sec_remain = len;                                                              /* set length */
            }
        }
    }
    
    return 0;                                                                                  /* success return 0 */
}

/**
 * @brief      write and read register
 * @param[in]  *handle points to a w25q64 handle structure
 * @param[in]  instruction is the sent instruction
 * @param[in]  instruction_line is the instruction phy lines
 * @param[in]  address is the register address
 * @param[in]  address_line is the address phy lines
 * @param[in]  address_len is the address length
 * @param[in]  alternate is the register address
 * @param[in]  alternate_line is the alternate phy lines
 * @param[in]  alternate_len is the alternate length
 * @param[in]  dummy is the dummy cycle
 * @param[in]  *in_buf points to an input buffer
 * @param[in]  in_len is the input length
 * @param[out] *out_buf points to an output buffer
 * @param[in]  out_len is the output length
 * @param[in]  data_line is the data phy lines
 * @return     status code
 *            - 0 success
 *            - 1 write read failed
 *            - 2 handle is NULL
 *            - 3 handle is not initialized
 * @note       none
 */
uint8_t w25q64_write_read_reg(w25q64_handle_t *handle, uint8_t instruction, uint8_t instruction_line,
                              uint32_t address, uint8_t address_line, uint8_t address_len,
                              uint32_t alternate, uint8_t alternate_line, uint8_t alternate_len,
                              uint8_t dummy, uint8_t *in_buf, uint32_t in_len,
                              uint8_t *out_buf, uint32_t out_len, uint8_t data_line)
{
    
    if (handle == NULL)                                                          /* check handle */
    {
        return 2;                                                                /* return error */
    }   
    if (handle->inited != 1)                                                     /* check handle initialization */
    {
        return 3;                                                                /* return error */
    }
    
    return a_w25q64_qspi_write_read(handle, instruction, instruction_line,
                                    address, address_line, address_len,
                                    alternate, alternate_line, alternate_len,
                                    dummy, in_buf, in_len,
                                    out_buf, out_len, data_line);                /* write and read */
}

/**
 * @brief      get chip's information
 * @param[out] *info points to a w25q64 info structure
 * @return     status code
 *             - 0 success
 *             - 2 handle is NULL
 * @note       none
 */
uint8_t w25q64_info(w25q64_info_t *info)
{
    if (info == NULL)                                               /* check handle */
    {
        return 2;                                                   /* return error */
    }
    
    memset(info, 0, sizeof(w25q64_info_t));                         /* initialize w25q64 info structure */
    strncpy(info->chip_name, CHIP_NAME, 32);                        /* copy chip name */
    strncpy(info->manufacturer_name, MANUFACTURER_NAME, 32);        /* copy manufacturer name */
    strncpy(info->interface, "SPI QSPI", 16);                       /* copy interface name */
    info->supply_voltage_min_v = SUPPLY_VOLTAGE_MIN;                /* set minimal supply voltage */
    info->supply_voltage_max_v = SUPPLY_VOLTAGE_MAX;                /* set maximum supply voltage */
    info->max_current_ma = MAX_CURRENT;                             /* set maximum current */
    info->temperature_max = TEMPERATURE_MAX;                        /* set minimal temperature */
    info->temperature_min = TEMPERATURE_MIN;                        /* set maximum temperature */
    info->driver_version = DRIVER_VERSION;                          /* set driver version */
    
    return 0;                                                       /* success return 0 */
}
