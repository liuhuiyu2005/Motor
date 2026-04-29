#include "CAN.h"

void CAN_Init(void)
{
    crm_periph_clock_enable(CAN_CLOCK, TRUE);             //打开CAN时钟
    crm_periph_clock_enable(CAN_GPIO_CLOCK, TRUE);        //打开CAN GPIO端口时钟
    crm_periph_clock_enable(CRM_IOMUX_PERIPH_CLOCK, TRUE);//打开复用时钟

    //配置RX为上拉输入
    gpio_init_type GPIO_InitStruct;
    GPIO_InitStruct.gpio_pins = CAN_RX_PIN;
    GPIO_InitStruct.gpio_mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.gpio_pull = GPIO_PULL_UP;
    gpio_init(CAN_GPIO_PORT, &GPIO_InitStruct);
    
    //配置TX为复用推挽输出
    GPIO_InitStruct.gpio_pins           = CAN_TX_PIN;
    GPIO_InitStruct.gpio_mode           = GPIO_MODE_MUX;
    GPIO_InitStruct.gpio_out_type       = GPIO_OUTPUT_PUSH_PULL;
    GPIO_InitStruct.gpio_pull           = GPIO_PULL_NONE;
    GPIO_InitStruct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
    gpio_init(CAN_GPIO_PORT, &GPIO_InitStruct);

	//配置CAN
    can_reset(CANx);//复位CAN（先清除状态）
    can_base_type CAN_BaseStruct;
    can_default_para_init(&CAN_BaseStruct);                          //赋初值
    CAN_BaseStruct.mode_selection    = CAN_MODE_COMMUNICATE;         //正常模式
    CAN_BaseStruct.ttc_enable        = FALSE;                        //关闭时间触发
    CAN_BaseStruct.aebo_enable       = FALSE;                         //自动退出总线关闭
    CAN_BaseStruct.aed_enable        = FALSE;                        //不自动唤醒
    CAN_BaseStruct.prsf_enable       = FALSE;                        //允许自动重发
    CAN_BaseStruct.mdrsel_selection  = CAN_DISCARDING_FIRST_RECEIVED;//溢出删除旧数据
    CAN_BaseStruct.mmssr_selection   = CAN_SENDING_BY_ID;            //ID小的先发
    can_base_init(CANx, &CAN_BaseStruct);

    //配置波特率 120MHz / 15 / （1 + 11 + 4） = 500KHz
    can_baudrate_type CAN_BaudStruct;
    can_baudrate_default_para_init(&CAN_BaudStruct);//赋初值
    CAN_BaudStruct.baudrate_div   = 15;
    CAN_BaudStruct.rsaw_size      = CAN_RSAW_1TQ;
    CAN_BaudStruct.bts1_size      = CAN_BTS1_11TQ;
    CAN_BaudStruct.bts2_size      = CAN_BTS2_4TQ;
    can_baudrate_set(CANx, &CAN_BaudStruct);

	//配置过滤器
    can_filter_init_type CAN_FilterStruct;
    can_filter_default_para_init(&CAN_FilterStruct);//赋初值
    CAN_FilterStruct.filter_activate_enable = TRUE;              //打开过滤器
    CAN_FilterStruct.filter_number    = 0;                       //0号过滤器
    CAN_FilterStruct.filter_mode      = CAN_FILTER_MODE_ID_MASK; //掩码模式（识别ID）
    CAN_FilterStruct.filter_bit       = CAN_FILTER_32BIT;        //32位格式（标准模式固定）
    CAN_FilterStruct.filter_fifo      = CAN_FILTER_FIFO0;        //放FIFO0邮箱里面
    CAN_FilterStruct.filter_id_high   = (CAN_MY_ID << 5);        //ID是11位要左移5位才能到高11位去
    CAN_FilterStruct.filter_id_low    = 0;                       //低位补0
    CAN_FilterStruct.filter_mask_high = 0xFFE0;                  //确保前11位和我的ID一模一样
    CAN_FilterStruct.filter_mask_low  = 0;                       //低位补0
    can_filter_init(CANx, &CAN_FilterStruct);

    //配置NVIC
    nvic_priority_group_config(NVIC_PRIORITY_GROUP_4);//配置4位抢占优先级
    nvic_irq_enable(CAN2_RX0_IRQn, 0x00, 0x00);       //使能NVIC中断
    can_interrupt_enable(CANx, CAN_RF0MIEN_INT, TRUE);//使能CAN2接收中断
}


void CAN_TransmitStepInfo(uint16_t steps, uint16_t freq)
{
    can_tx_message_type tx_msg;
    tx_msg.standard_id = CAN_MY_ID;
    tx_msg.extended_id = CAN_MY_ID;
    tx_msg.id_type = CAN_ID_STANDARD;
    tx_msg.frame_type = CAN_TFT_DATA;
    tx_msg.dlc = 4;
    tx_msg.data[0] = (steps >> 8) & 0xFF;
    tx_msg.data[1] = steps & 0xFF;
    tx_msg.data[2] = (freq >> 8) & 0xFF;
    tx_msg.data[3] = freq & 0xFF;

    uint8_t transmit_mailbox = can_message_transmit(CANx, &tx_msg);
    while(can_transmit_status_get(CANx, (can_tx_mailbox_num_type)transmit_mailbox) != CAN_TX_STATUS_SUCCESSFUL);
}


void CAN_TransmitOK(void)
{
    can_tx_message_type tx_msg;
    tx_msg.standard_id = CAN_MY_ID;
    tx_msg.extended_id = CAN_MY_ID;
    tx_msg.id_type = CAN_ID_STANDARD;
    tx_msg.frame_type = CAN_TFT_DATA;
    tx_msg.dlc = 2;
    tx_msg.data[0] = 'O';
    tx_msg.data[1] = 'K';

    uint8_t transmit_mailbox = can_message_transmit(CANx, &tx_msg);
    while(can_transmit_status_get(CANx, (can_tx_mailbox_num_type)transmit_mailbox) != CAN_TX_STATUS_SUCCESSFUL);
}


void CAN_TransmitNO(void)
{
    can_tx_message_type tx_msg;
    tx_msg.standard_id = CAN_MY_ID;
    tx_msg.extended_id = CAN_MY_ID;
    tx_msg.id_type = CAN_ID_STANDARD;
    tx_msg.frame_type = CAN_TFT_DATA;
    tx_msg.dlc = 2;
    tx_msg.data[0] = 'N';
    tx_msg.data[1] = 'O';

    uint8_t transmit_mailbox = can_message_transmit(CANx, &tx_msg);
    while(can_transmit_status_get(CANx, (can_tx_mailbox_num_type)transmit_mailbox) != CAN_TX_STATUS_SUCCESSFUL);
}

//前2位是目标位置，然后2位是目标频率，最后4位是比例系数k
void CAN_Receive(S_value *s)
{
    can_rx_message_type rx_msg;
    uint32_t k_bytes;

    can_message_receive(CANx, CAN_RX_FIFO0, &rx_msg);

    //高8位左移8位再或上低8位得到十进制
    can_target_position = (rx_msg.data[0] << 8) | rx_msg.data[1];
    s -> Vmax = (rx_msg.data[2] << 8) | rx_msg.data[3];
    k_bytes = rx_msg.data[4] | (rx_msg.data[5] << 8) | (rx_msg.data[6] << 16) | (rx_msg.data[7] << 24);
    s -> k = *(float*)&k_bytes;
}

// 发送4字节数据（编码器步数 + 软件步数）
void CAN_TransmitBoth(uint16_t encoder_step, uint16_t software_step)
{
    can_tx_message_type tx_msg;
    tx_msg.standard_id = CAN_MY_ID;
    tx_msg.extended_id = CAN_MY_ID;
    tx_msg.id_type = CAN_ID_STANDARD;
    tx_msg.frame_type = CAN_TFT_DATA;
    tx_msg.dlc = 4;  // 4字节
    tx_msg.data[0] = (encoder_step >> 8) & 0xFF;
    tx_msg.data[1] = encoder_step & 0xFF;
    tx_msg.data[2] = (software_step >> 8) & 0xFF;
    tx_msg.data[3] = software_step & 0xFF;

    uint8_t transmit_mailbox = can_message_transmit(CANx, &tx_msg);
    while(can_transmit_status_get(CANx, (can_tx_mailbox_num_type)transmit_mailbox) != CAN_TX_STATUS_SUCCESSFUL);
}
