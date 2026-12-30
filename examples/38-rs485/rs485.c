#include "bits.h"
#include "rs485.h"

// start snippet talk
#define TALK  PDout(7)
// end snippet talk

char message[MESSAGE_SIZE];
volatile int message_is_ready;

void RS485_Init(uint32_t baud_rate)
{
    // start snippet pins
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOD, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
    TALK = 0;

    GPIO_InitTypeDef pin;
    pin.GPIO_Pin   = GPIO_Pin_7;
    pin.GPIO_Mode  = GPIO_Mode_Out_PP;
    pin.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOD, &pin);

    pin.GPIO_Pin   = GPIO_Pin_2;
    pin.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &pin);

    pin.GPIO_Pin   = GPIO_Pin_3;
    pin.GPIO_Mode  = GPIO_Mode_IPU;
    GPIO_Init(GPIOA, &pin);
    // end snippet pins

    USART_InitTypeDef usart;
    usart.USART_BaudRate            = baud_rate;
    usart.USART_WordLength          = USART_WordLength_8b;
    usart.USART_StopBits            = USART_StopBits_1;
    usart.USART_Parity              = USART_Parity_No;
    usart.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    usart.USART_Mode                = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART2, &usart);

    USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);

    NVIC_InitTypeDef nvic;
    nvic.NVIC_IRQChannel = USART2_IRQn;
    nvic.NVIC_IRQChannelPreemptionPriority = 3;
    nvic.NVIC_IRQChannelSubPriority = 2;
    nvic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic);

    USART_Cmd(USART2, ENABLE);
}

// start snippet send
void RS485_Send(const char *text)
{
    TALK = 1;
    while (*text) {
        while (USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET) {
        }
        USART_SendData(USART2, *text++);
    }
    while (USART_GetFlagStatus(USART2, USART_FLAG_TC) == RESET) {
    }
    TALK = 0;
}
// end snippet send

// start snippet listen
void USART2_IRQHandler(void)
{
    static int length;

    int is_new = USART_GetITStatus(USART2, USART_IT_RXNE) != RESET;
    char letter = USART_ReceiveData(USART2);
    if (!is_new || message_is_ready) {
        return;
    }

    if (letter == '\r' || letter == '\n') {
        if (length > 0) {
            message[length] = 0;
            length = 0;
            message_is_ready = 1;
        }
    } else if (length < MESSAGE_SIZE - 1) {
        message[length++] = letter;
    }
}
// end snippet listen
