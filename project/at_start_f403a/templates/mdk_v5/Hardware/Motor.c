#include "Motor.h"

void Motor_Enable(void)
{
   gpio_bits_reset(MS35774_EN_MS_GPIO_PORT, MS35774_EN_PIN);
}


void Motor_Disable(void)
{
   gpio_bits_set(MS35774_EN_MS_GPIO_PORT, MS35774_EN_PIN);
}


void Motor_SetDirection(uint8_t dir)
{
   if(dir == DIR_BACKWARD)
   {
       gpio_bits_set(MS35774_GPIO_PORT, MS35774_DIR_PIN);
   }
   else if(dir == DIR_FORWARD)
   {
       gpio_bits_reset(MS35774_GPIO_PORT, MS35774_DIR_PIN);
   }

   delay_us(1);
}


void Motor_SetFreq(uint32_t freq)
{
    if(freq <= 2000)
    {
        freq = 2000;
    }
    uint32_t psc = 0;
    uint32_t arr = (240000000 / freq) - 1;

    if(arr > 65535)//16位上限
    {
        psc = arr / 65536;
        arr = (240000000 / (freq * (psc + 1))) - 1;
    }
    tmr_period_value_set(TMR2, arr);                         //设置重装载值ARR
    tmr_div_value_set(TMR2, psc);                            //设置分频值DIV
    tmr_channel_value_set(TMR2, TMR_SELECT_CHANNEL_1, arr/2);//设置占空比为50%
}
