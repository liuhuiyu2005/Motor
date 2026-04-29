#ifndef __MT6816_H
#define __MT6816_H

#include "at32f403a_407_conf.h"
#include "SPI.h"
#include "Motor.h"

#define MT6816_REG_ANGLE_H    0x83FF//（14位数据的高8位）
#define MT6816_REG_ANGLE_L    0x84FF//（14位数据的低6位 + 诊断位 + 检验位）

extern int16_t init_position;//电机初始位置

uint16_t MT6816_ReadRawBytes(void);//读取原始数据节
uint16_t MT6816_ReadStep(void);//读取步数

#endif
