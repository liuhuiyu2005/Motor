#ifndef __CONTROL_H
#define __CONTROL_H

#include "at32f403a_407_conf.h"
#include <math.h>
#include <string.h>

typedef struct 
{
  uint32_t S_Total;   //总步数
  uint32_t S_Now;     //当前步数
  float k;            //比例系数k
  float Jeck;         //加加速度
  float Amax;         //加速度最大值
  float Vmax;         //变化幅度
  uint16_t s[5];      //各个阶段的步数
  float v[5];         //各个阶段的速度
  float dt[5];        //各个阶段每个步数对应的间隔时间
  float tt[5];        //当前时间
}S_value;

extern int32_t can_target_position;   //目标位置

void Set_S_shaped(S_value *s);//设置s曲线参数
uint32_t Run_S_shaped(S_value *s);//算出频率给PWM设置频率

#endif
