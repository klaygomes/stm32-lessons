#include "bits.h"
#include "delay.h"
#include "touch.h"

// start snippet names
#define SCK         PBout(1)
#define MISO        PBin(2)
#define MOSI        PFout(9)
#define PRESSED     PFin(10)
#define TALK_TO_IT  PFout(11)

#define WHERE_X     0xD0
#define WHERE_Y     0x90
#define TRIES       5
#define MOST_WOBBLE 100
// end snippet names

// start snippet init
void Touch_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOF, ENABLE);
    TALK_TO_IT = 1;
    SCK = 0;

    GPIO_InitTypeDef pins;
    pins.GPIO_Speed = GPIO_Speed_2MHz;

    pins.GPIO_Mode = GPIO_Mode_Out_PP;
    pins.GPIO_Pin  = GPIO_Pin_1;
    GPIO_Init(GPIOB, &pins);
    pins.GPIO_Pin  = GPIO_Pin_9 | GPIO_Pin_11;
    GPIO_Init(GPIOF, &pins);

    pins.GPIO_Mode = GPIO_Mode_IPU;
    pins.GPIO_Pin  = GPIO_Pin_2;
    GPIO_Init(GPIOB, &pins);
    pins.GPIO_Pin  = GPIO_Pin_10;
    GPIO_Init(GPIOF, &pins);
}

int Touch_is_pressed(void)
{
    return PRESSED == 0;
}
// end snippet init

// start snippet ask
static uint8_t swap(uint8_t byte)
{
    uint8_t answer = 0;

    for (int i = 7; i >= 0; i--) {
        MOSI = (byte >> i) & 1;
        delay_us(1);
        SCK = 1;
        delay_us(1);
        answer = answer << 1 | MISO;
        SCK = 0;
    }
    return answer;
}

static int ask(uint8_t question)
{
    TALK_TO_IT = 0;
    swap(question);
    int answer = swap(0) << 8;
    answer |= swap(0);
    TALK_TO_IT = 1;
    return (answer >> 3) & 0xFFF;
}
// end snippet ask

// start snippet read
static int middle_of_five(uint8_t question, int *wobble)
{
    int sorted[TRIES];

    for (int i = 0; i < TRIES; i++) {
        int value = ask(question);
        int place = i;
        while (place > 0 && sorted[place - 1] > value) {
            sorted[place] = sorted[place - 1];
            place--;
        }
        sorted[place] = value;
    }
    *wobble = sorted[TRIES - 2] - sorted[1];
    return sorted[TRIES / 2];
}

int Touch_Read(point *glass)
{
    int wobble_x, wobble_y;

    if (!Touch_is_pressed()) {
        return 0;
    }
    glass->x = middle_of_five(WHERE_X, &wobble_x);
    glass->y = middle_of_five(WHERE_Y, &wobble_y);
    return Touch_is_pressed() && wobble_x < MOST_WOBBLE && wobble_y < MOST_WOBBLE;
}
// end snippet read
