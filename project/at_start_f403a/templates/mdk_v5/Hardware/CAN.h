#ifndef __CAN_H
#define __CAN_H

#include "at32f403a_407_conf.h"
#include "control.h"

#define BOARD_ID                1                 //板号
#define CAN_MY_ID               (0x300 + BOARD_ID)//CAN通讯地址

#define CAN_CLOCK        		CRM_CAN2_PERIPH_CLOCK
#define CAN_GPIO_CLOCK      	CRM_GPIOB_PERIPH_CLOCK
#define CANx                    CAN2
#define CAN_GPIO_PORT           GPIOB
#define CAN_RX_PIN              GPIO_PINS_12
#define CAN_TX_PIN              GPIO_PINS_13

void CAN_Init(void);                                      //CAN初始化
void CAN_TransmitStepFreq(uint16_t steps, uint16_t freq); //发送步长和频率信息
void CAN_TransmitOK(void);                                //发送OK
void CAN_TransmitNO(void);                                //发送NO
void CAN_Receive(S_value *s);                             //接收报文
void CAN_TransmitBoth(uint16_t encoder_step, uint16_t software_step); //发送MT6816数据

#endif
