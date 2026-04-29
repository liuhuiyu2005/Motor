#include "SPI.h"

void SPIStop(void)
{
	gpio_bits_set(SPI_CSN_GPIO_PORT, CSN_PIN);
}


void SPIStart(void)
{
	gpio_bits_reset(SPI_CSN_GPIO_PORT, CSN_PIN);
}


void SPI_Init(void)
{
    crm_periph_clock_enable(SPI_GPIO_CLOCK, TRUE);        //使能SPI GPIO端口时钟
   	crm_periph_clock_enable(SPI_CSN_GPIO_CLOCK, TRUE);    //使能SPI CSN GPIO端口时钟
    crm_periph_clock_enable(SPI_CLOCK, TRUE);             //使能SPI时钟
    crm_periph_clock_enable(CRM_IOMUX_PERIPH_CLOCK, TRUE);//打开复用时钟

    //配置CSN为推挽输出
    gpio_init_type GPIO_InitStruct;
    GPIO_InitStruct.gpio_pins           = CSN_PIN;
    GPIO_InitStruct.gpio_mode           = GPIO_MODE_OUTPUT;
	GPIO_InitStruct.gpio_out_type       = GPIO_OUTPUT_PUSH_PULL;
    GPIO_InitStruct.gpio_pull           = GPIO_PULL_NONE;
    GPIO_InitStruct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
    gpio_init(SPI_CSN_GPIO_PORT, &GPIO_InitStruct);

    //配置SCK/MOSI为复用推挽输出
    GPIO_InitStruct.gpio_pins           = SCK_PIN | MOSI_PIN;
    GPIO_InitStruct.gpio_mode           = GPIO_MODE_MUX;
	GPIO_InitStruct.gpio_out_type       = GPIO_OUTPUT_PUSH_PULL;
    GPIO_InitStruct.gpio_pull           = GPIO_PULL_NONE;
    GPIO_InitStruct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
    gpio_init(SPI_GPIO_PORT, &GPIO_InitStruct);

    //配置MISO为上拉输入
	GPIO_InitStruct.gpio_pins = MISO_PIN;
	GPIO_InitStruct.gpio_mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.gpio_pull = GPIO_PULL_UP;
	gpio_init(SPI_GPIO_PORT, &GPIO_InitStruct);

	//配置SPI模式
    spi_init_type SPI_InitStruct;
	spi_default_para_init(&SPI_InitStruct);
    SPI_InitStruct.transmission_mode      = SPI_TRANSMIT_FULL_DUPLEX;  // 全双工
    SPI_InitStruct.master_slave_mode      = SPI_MODE_MASTER;           // 主机
    SPI_InitStruct.mclk_freq_division     = SPI_MCLK_DIV_16;           // 120MHz/16=15MHz（MT6816最高支持15.6MHz）
    SPI_InitStruct.first_bit_transmission = SPI_FIRST_BIT_MSB;         // 高位先行
    SPI_InitStruct.frame_bit_num          = SPI_FRAME_16BIT;           // 16位
    SPI_InitStruct.clock_polarity         = SPI_CLOCK_POLARITY_HIGH;   // CPOL=1
    SPI_InitStruct.clock_phase            = SPI_CLOCK_PHASE_2EDGE;     // CPHA=1
    SPI_InitStruct.cs_mode_selection      = SPI_CS_SOFTWARE_MODE;      // 软件CS
    spi_init(SPIx, &SPI_InitStruct);

    spi_enable(SPIx, TRUE);//使能SPI

    SPIStop();//关闭SPI通讯
}


uint16_t SPI_ReadWriteByte(uint16_t data)
{
    while(spi_i2s_flag_get(SPIx, SPI_I2S_TDBE_FLAG) != SET);//等待发送缓冲区空闲
    spi_i2s_data_transmit(SPIx, data);                      //发送数据
	
    while(spi_i2s_flag_get(SPIx, SPI_I2S_RDBF_FLAG) != SET);//等待接收完成
    return spi_i2s_data_receive(SPIx);                      //接收数据
}
