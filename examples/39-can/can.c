#include <string.h>

#include "can.h"
#include "delay.h"

void CAN_Start(uint8_t mode)
{
    // start snippet pins
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_CAN1, ENABLE);

    GPIO_InitTypeDef pin;
    pin.GPIO_Speed = GPIO_Speed_50MHz;

    pin.GPIO_Pin  = GPIO_Pin_11;
    pin.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(GPIOA, &pin);

    pin.GPIO_Pin  = GPIO_Pin_12;
    pin.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &pin);
    // end snippet pins

    // start snippet form
    CAN_InitTypeDef can;
    CAN_StructInit(&can);
    can.CAN_Mode      = mode;
    can.CAN_Prescaler = 4;
    can.CAN_BS1       = CAN_BS1_13tq;
    can.CAN_BS2       = CAN_BS2_4tq;
    can.CAN_SJW       = CAN_SJW_1tq;
    can.CAN_ABOM      = ENABLE;
    CAN_Init(CAN1, &can);
    // end snippet form

    // start snippet filter
    CAN_FilterInitTypeDef filter;
    filter.CAN_FilterNumber         = 0;
    filter.CAN_FilterMode           = CAN_FilterMode_IdMask;
    filter.CAN_FilterScale          = CAN_FilterScale_32bit;
    filter.CAN_FilterIdHigh         = 0;
    filter.CAN_FilterIdLow          = 0;
    filter.CAN_FilterMaskIdHigh     = 0;
    filter.CAN_FilterMaskIdLow      = 0;
    filter.CAN_FilterFIFOAssignment = CAN_Filter_FIFO0;
    filter.CAN_FilterActivation     = ENABLE;
    CAN_FilterInit(&filter);
    // end snippet filter
}

// start snippet say
int CAN_Say(const can_message *message)
{
    CanTxMsg frame = {0};
    frame.StdId = message->id;
    frame.IDE   = CAN_Id_Standard;
    frame.RTR   = CAN_RTR_Data;
    frame.DLC   = message->length;
    memcpy(frame.Data, message->data, message->length);

    uint8_t mailbox = CAN_Transmit(CAN1, &frame);
    if (mailbox == CAN_TxStatus_NoMailBox) {
        return 0;
    }

    for (int ms = 0; ms < 10; ms++) {
        if (CAN_TransmitStatus(CAN1, mailbox) == CAN_TxStatus_Ok) {
            return 1;
        }
        delay_ms(1);
    }
    CAN_CancelTransmit(CAN1, mailbox);
    return 0;
}
// end snippet say

// start snippet hear
int CAN_Hear(can_message *message)
{
    CanRxMsg frame;

    if (CAN_MessagePending(CAN1, CAN_FIFO0) == 0) {
        return 0;
    }
    CAN_Receive(CAN1, CAN_FIFO0, &frame);
    message->id     = frame.StdId;
    message->length = frame.DLC > 8 ? 8 : frame.DLC;
    memcpy(message->data, frame.Data, message->length);
    return 1;
}
// end snippet hear
