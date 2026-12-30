#include "usart.h"

void USART1_Init(uint32_t baud_rate)
{
    // start snippet pins
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_USART1, ENABLE);

    GPIO_InitTypeDef pin;
    pin.GPIO_Pin   = GPIO_Pin_9;
    pin.GPIO_Mode  = GPIO_Mode_AF_PP;
    pin.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &pin);

    pin.GPIO_Pin  = GPIO_Pin_10;
    pin.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &pin);
    // end snippet pins

    // start snippet form
    USART_InitTypeDef usart;
    usart.USART_BaudRate            = baud_rate;
    usart.USART_WordLength          = USART_WordLength_8b;
    usart.USART_StopBits            = USART_StopBits_1;
    usart.USART_Parity              = USART_Parity_No;
    usart.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    usart.USART_Mode                = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART1, &usart);
    // end snippet form

    // start snippet bell
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

    NVIC_InitTypeDef nvic;
    nvic.NVIC_IRQChannel = USART1_IRQn;
    nvic.NVIC_IRQChannelPreemptionPriority = 3;
    nvic.NVIC_IRQChannelSubPriority = 3;
    nvic.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic);

    USART_Cmd(USART1, ENABLE);
    // end snippet bell
}

// start snippet send
void send_char(char letter)
{
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET) {
    }
    USART_SendData(USART1, letter);
}

void send_text(const char *text)
{
    while (*text) {
        send_char(*text++);
    }
}
// end snippet send

// start snippet receive
char line[LINE_SIZE];
volatile int line_is_ready;

void USART1_IRQHandler(void)
{
    static int length;

    int is_new = USART_GetITStatus(USART1, USART_IT_RXNE) != RESET;
    char letter = USART_ReceiveData(USART1);
    if (!is_new || line_is_ready) {
        return;
    }

    if (letter == '\r' || letter == '\n') {
        if (length > 0) {
            line[length] = 0;
            length = 0;
            line_is_ready = 1;
        }
    } else if (length < LINE_SIZE - 1) {
        line[length++] = letter;
    }
}
// end snippet receive
