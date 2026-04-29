#ifndef __MOTOR_H
#define __MOTOR_H

#include "at32f403a_407_conf.h"
#include "at32f403a_407_board.h"
#include "MS35774.h"

#define DIR_FORWARD   0//正转
#define DIR_BACKWARD  1//反转

extern uint8_t motor_dir;//正反转

void Motor_Enable(void);             //使能电机
void Motor_Disable(void);            //失能电机
void Motor_SetDirection(uint8_t dir);//设置正反转
void Motor_SetFreq(uint32_t freq);   //设置频率（速度）

#endif
