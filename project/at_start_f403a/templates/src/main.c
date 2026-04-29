#include "at32f403a_407.h"
#include "at32f403a_407_board.h"
#include "main.h"

int16_t init_position = 0;
int32_t can_target_position = 0;
int32_t motor_total_turns = 0;
uint8_t  motor_dir = 0;
volatile uint32_t step_counter = 0;

#define PULSE_PER_CIRCLE  3200
#define MOTOR_SPEED_FREQ  10000

int main(void)
{
    system_clock_config();
    delay_init();
    MS35774_Init();
    CAN_Init();
	SPI_Init();
	Motor_Enable();

	init_position = MT6816_ReadRawBytes();
    step_counter = 0;
    Motor_SetDirection(motor_dir);
    Motor_SetFreq(MOTOR_SPEED_FREQ);
    tmr_counter_enable(TMR2, TRUE);

    while(1)
    {
        CAN_TransmitBoth(MT6816_ReadStep(), step_counter);
    }
}

void TMR2_GLOBAL_IRQHandler(void)
{
    if(tmr_interrupt_flag_get(TMR2, TMR_OVF_INT))
    {
		tmr_flag_clear(TMR2, TMR_OVF_INT); // 清中断
        step_counter++;
        if(step_counter >= PULSE_PER_CIRCLE)
        {
            tmr_counter_enable(TMR2, FALSE);
			step_counter = 0;
			delay_ms(100);
			motor_dir = !motor_dir;
			Motor_SetDirection(motor_dir);
			tmr_counter_enable(TMR2, TRUE);
        }
    }
}
