#include "at32f403a_407.h"
#include "at32f403a_407_board.h"
#include "main.h"

S_value S;

int16_t init_position = 0;
int32_t can_target_position = 0;
int32_t motor_total_turns = 0;
uint8_t  motor_dir = 0;

int main(void)
{
    system_clock_config();
    delay_init();
    MS35774_Init();
    CAN_Init();
	SPI_Init();
	Motor_Enable();

    S.S_Total = 20000;
    S.k = 0.8;
    S.Vmax = 22000;
    Set_S_shaped(&S);

//	init_position = MT6816_ReadRawBytes();
    S.S_Now = 1;
    Motor_SetDirection(motor_dir);
	Motor_SetFreq(2000);
    tmr_counter_enable(TMR2, TRUE);

    while(1)
    {
//		CAN_TransmitBoth(MT6816_ReadStep(), S.S_Now);
    }
}

void TMR2_GLOBAL_IRQHandler(void)
{
    if(tmr_interrupt_flag_get(TMR2, TMR_OVF_INT))
    {
		tmr_flag_clear(TMR2, TMR_OVF_INT);
        Motor_SetFreq(Run_S_shaped(&S));
        if(S.S_Now >= S.S_Total)
        {
			tmr_counter_enable(TMR2, FALSE);
			S.tt[0] = 0;
			S.tt[1] = 0;
			S.tt[2] = 0;
			S.tt[3] = 0;
			S.tt[4] = 0;
            S.S_Now = 0;
			motor_dir = !motor_dir;
			Motor_SetDirection(motor_dir);
			Motor_SetFreq(2000);
			tmr_counter_enable(TMR2, TRUE);
        }
    }
}
