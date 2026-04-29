#ifndef __SPI_H
#define __SPI_H

#include "at32f403a_407_conf.h"

#define SPI_CLOCK        		CRM_SPI1_PERIPH_CLOCK
#define SPI_GPIO_CLOCK      	CRM_GPIOA_PERIPH_CLOCK
#define SPIx             		SPI1
#define SPI_GPIO_PORT    		GPIOA
#define SCK_PIN          		GPIO_PINS_5
#define MISO_PIN         		GPIO_PINS_6
#define MOSI_PIN         		GPIO_PINS_7

#define SPI_CSN_GPIO_CLOCK      CRM_GPIOB_PERIPH_CLOCK
#define SPI_CSN_GPIO_PORT    	GPIOB
#define CSN_PIN          		GPIO_PINS_1

void SPIStop(void);//关闭SPI（片选拉高）
void SPIStart(void);//打开SPI（片选拉低）
void SPI_Init(void);//SPI初始化
uint16_t SPI_ReadWriteByte(uint16_t data);//跟MT6816交换数据

#endif
