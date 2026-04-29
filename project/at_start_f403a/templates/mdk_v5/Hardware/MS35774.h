#ifndef __MS35774_H
#define __MS35774_H

#include "at32f403a_407_conf.h"
#include "Motor.h"
#include "CAN.h"

#define MS35774_GPIO_CLOCK          CRM_GPIOA_PERIPH_CLOCK
#define MS35774_GPIO_PORT           GPIOA
#define MS35774_DIR_PIN             GPIO_PINS_12
#define MS35774_STEP_PIN            GPIO_PINS_0
#define MS35774_FG0_PIN             GPIO_PINS_3
#define MS35774_FG0_EXTI_LINE       EXINT_LINE_3
#define MS35774_FG0_IRQn            EXINT3_IRQn
#define MS35774_FAULT_PIN           GPIO_PINS_10
#define MS35774_FAULT_EXTI_LINE     EXINT_LINE_10
#define MS35774_FAULT_IRQn          EXINT15_10_IRQn
#define MS35774_VREF_PIN            GPIO_PINS_4

#define MS35774_EN_MS_GPIO_CLOCK    CRM_GPIOB_PERIPH_CLOCK
#define MS35774_EN_MS_GPIO_PORT     GPIOB
#define MS35774_EN_PIN              GPIO_PINS_10
#define MS35774_MS1_PIN            	GPIO_PINS_14
#define MS35774_MS2_PIN            	GPIO_PINS_15

extern int32_t motor_total_turns;//记录圈数

void MS35774_Init(void);//驱动芯片初始化
void MS35774_SetVref(float voltage);//设置DAC1输出的电压动态调整峰值电流

#endif
