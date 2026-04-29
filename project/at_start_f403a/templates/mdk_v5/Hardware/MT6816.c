#include "MT6816.h"

uint16_t MT6816_ReadRawBytes(void)
{
    uint16_t rx = 0;

    SPIStart();
    rx |= SPI_ReadWriteByte(MT6816_REG_ANGLE_H) << 8;
    SPIStop();

    SPIStart();
    rx |= SPI_ReadWriteByte(MT6816_REG_ANGLE_L);
    SPIStop();
    return rx;
}


uint16_t MT6816_ReadStep(void)
{
    uint16_t Bytes = MT6816_ReadRawBytes();
    uint8_t parity = __builtin_popcount(Bytes & 0xFFFC);
    if((parity & 0x01) != (Bytes & 0x0001))
    {
        return 0xFFFF;//检验失败返回0xFFFF
    }

    int32_t temp;

    if(motor_dir == 0)
    {
        // 正转：初始 - 当前
        temp =  (init_position >> 2) - (Bytes >> 2);
    }
    else
    {
        // 反转：当前 - 初始
        temp = (Bytes >> 2) - (init_position >> 2);
    }

    // 负数 = 过零，补上一圈
    if(temp < 0)  
    {
        temp += 16384;
    }

    uint32_t Step = (uint32_t)temp * 3200 / 16384;  // 先强制转换为32位避免乘法溢出
    return (uint16_t)Step;
}
