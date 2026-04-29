#include "MS35774.h"

void MS35774_SetVref(float voltage)
{
    uint16_t dac_value = (uint16_t)(voltage * 4095.0f / 3.3f);
    dac_1_data_set(DAC1_12BIT_RIGHT, dac_value);
}

void MS35774_Init(void)
{
    crm_periph_clock_enable(MS35774_GPIO_CLOCK, TRUE);      //打开MS35774 GPIO端口时钟
    crm_periph_clock_enable(MS35774_EN_MS_GPIO_CLOCK, TRUE);//打开MS35774 EN_MS GPIO端口时钟
    crm_periph_clock_enable(CRM_IOMUX_PERIPH_CLOCK, TRUE);  //打开复用时钟
    crm_periph_clock_enable(CRM_DAC_PERIPH_CLOCK, TRUE);    //打开DAC时钟
	crm_periph_clock_enable(CRM_TMR2_PERIPH_CLOCK, TRUE);

    //配置DIR为推挽输出
    gpio_init_type GPIO_InitStruct;
    GPIO_InitStruct.gpio_pins           = MS35774_DIR_PIN;
    GPIO_InitStruct.gpio_mode           = GPIO_MODE_OUTPUT;
    GPIO_InitStruct.gpio_out_type       = GPIO_OUTPUT_PUSH_PULL;
    GPIO_InitStruct.gpio_pull           = GPIO_PULL_NONE;
    GPIO_InitStruct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
    gpio_init(MS35774_GPIO_PORT, &GPIO_InitStruct);

    //配置EN为推挽输出
    GPIO_InitStruct.gpio_pins           = MS35774_EN_PIN;
    GPIO_InitStruct.gpio_mode           = GPIO_MODE_OUTPUT;
    GPIO_InitStruct.gpio_out_type       = GPIO_OUTPUT_PUSH_PULL;
    GPIO_InitStruct.gpio_pull           = GPIO_PULL_NONE;
    GPIO_InitStruct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
    gpio_init(MS35774_EN_MS_GPIO_PORT, &GPIO_InitStruct);

//    Motor_Disable();//默认失能电机

    //配置MS1/MS2为推挽输出
    GPIO_InitStruct.gpio_pins           = MS35774_MS1_PIN | MS35774_MS2_PIN;
    GPIO_InitStruct.gpio_mode           = GPIO_MODE_OUTPUT;
    GPIO_InitStruct.gpio_out_type       = GPIO_OUTPUT_PUSH_PULL;
    GPIO_InitStruct.gpio_pull           = GPIO_PULL_NONE;
    GPIO_InitStruct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
    gpio_init(MS35774_EN_MS_GPIO_PORT, &GPIO_InitStruct);

    gpio_bits_set(MS35774_EN_MS_GPIO_PORT, MS35774_MS1_PIN | MS35774_MS2_PIN);//16细分

    //配置STEP为复用推挽输出
    GPIO_InitStruct.gpio_pins           = MS35774_STEP_PIN;
    GPIO_InitStruct.gpio_mode           = GPIO_MODE_MUX;
    GPIO_InitStruct.gpio_out_type       = GPIO_OUTPUT_PUSH_PULL;
    GPIO_InitStruct.gpio_pull           = GPIO_PULL_NONE;
    GPIO_InitStruct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
    gpio_init(MS35774_GPIO_PORT, &GPIO_InitStruct);

    //配置时基单元
    tmr_base_init(TMR2, 0, 0);            //ARR值为0，PSC值为0
	tmr_clock_source_div_set(TMR2, TMR_CLOCK_DIV1);
    tmr_cnt_dir_set(TMR2, TMR_COUNT_UP);  //向上计数
    tmr_period_buffer_enable(TMR2, FALSE);//禁用ARR预装载，ARR立即生效

    //配置NVIC
    tmr_interrupt_enable(TMR2, TMR_OVF_INT, TRUE);
	nvic_irq_enable(TMR2_GLOBAL_IRQn, 2, 0);       

    //配置PWM
    tmr_output_config_type tmr_oc_struct;
    tmr_output_default_para_init(&tmr_oc_struct);                         //赋初值
    tmr_oc_struct.oc_mode         = TMR_OUTPUT_CONTROL_PWM_MODE_A;        //PWM模式A
    tmr_oc_struct.oc_output_state = TRUE;                                 //使能输出
    tmr_oc_struct.oc_polarity     = TMR_OUTPUT_ACTIVE_HIGH;               //高电平有效
    tmr_output_channel_config(TMR2, TMR_SELECT_CHANNEL_1, &tmr_oc_struct);//配置通道1
    tmr_channel_value_set(TMR2, TMR_SELECT_CHANNEL_1, 0);                 //设置通道1的占空比为0
    tmr_counter_enable(TMR2, FALSE);                                      //失能PWM

//    //配置FG0为上拉输入
//    GPIO_InitStruct.gpio_pins = MS35774_FG0_PIN;
//    GPIO_InitStruct.gpio_mode = GPIO_MODE_INPUT;
//    GPIO_InitStruct.gpio_pull = GPIO_PULL_UP;
//    gpio_init(MS35774_GPIO_PORT, &GPIO_InitStruct);

//    //配置中断
	exint_init_type exint_struct;
//    gpio_exint_line_config(GPIO_PORT_SOURCE_GPIOA, GPIO_PINS_SOURCE3);//配置FG0（PA3）为中断线
//    exint_default_para_init(&exint_struct);                           //赋初值
//    exint_struct.line_select   = MS35774_FG0_EXTI_LINE;               //选择FG0中断线
//    exint_struct.line_mode     = EXINT_LINE_INTERRUPT;                //中断模式
//    exint_struct.line_polarity = EXINT_TRIGGER_RISING_EDGE;           //上升沿触发
//    exint_init(&exint_struct);

//    //配置NVIC
//    nvic_priority_group_config(NVIC_PRIORITY_GROUP_4);
//    nvic_irq_enable(EXINT3_IRQn, 1, 0);

    //配置FAULT为上拉输入
    GPIO_InitStruct.gpio_pins = MS35774_FAULT_PIN;
    GPIO_InitStruct.gpio_mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.gpio_pull = GPIO_PULL_NONE;
    gpio_init(MS35774_GPIO_PORT, &GPIO_InitStruct);

    //配置中断
    gpio_exint_line_config(GPIO_PORT_SOURCE_GPIOA, GPIO_PINS_SOURCE10);
    exint_default_para_init(&exint_struct);
    exint_struct.line_select   = MS35774_FAULT_EXTI_LINE;
    exint_struct.line_mode     = EXINT_LINE_INTERRUPT;
    exint_struct.line_polarity = EXINT_TRIGGER_FALLING_EDGE;
    exint_struct.line_enable   = TRUE;
    exint_init(&exint_struct);

    //配置NVIC
    nvic_irq_enable(MS35774_FAULT_IRQn, 0, 0);

    //配置VREF为模拟输出
    GPIO_InitStruct.gpio_pins           = MS35774_VREF_PIN;
    GPIO_InitStruct.gpio_mode           = GPIO_MODE_ANALOG;
    GPIO_InitStruct.gpio_out_type       = GPIO_OUTPUT_PUSH_PULL;
    GPIO_InitStruct.gpio_pull           = GPIO_PULL_NONE;
    GPIO_InitStruct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
    gpio_init(MS35774_GPIO_PORT, &GPIO_InitStruct);

    //配置DAC
    dac_output_buffer_enable(DAC1_SELECT, TRUE);//使能DAC1输出缓冲区
    dac_enable(DAC1_SELECT, TRUE);              //使能DAC1

    MS35774_SetVref(1.3f);//设置VREF为1.3V，峰值电流1.46A
}

//void EXINT3_IRQHandler(void)
//{
//    if(exint_interrupt_flag_get(MS35774_FG0_EXTI_LINE))
//    {
//        exint_flag_clear(MS35774_FG0_EXTI_LINE);
//        if(motor_dir == DIR_FORWARD)
//        {
//            motor_total_turns++;
//        }
//        else if(motor_dir == DIR_BACKWARD)
//        {
//            motor_total_turns--;
//        }
//    }
//}

//void EXINT15_10_IRQHandler(void)
//{
//    if(exint_interrupt_flag_get(MS35774_FAULT_EXTI_LINE))
//    {
//        exint_flag_clear(MS35774_FAULT_EXTI_LINE);
//        while(1)
//        {
//            Motor_Disable();
//            CAN_TransmitNO();
//        }
//    }
//}
