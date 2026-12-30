#include "key.h"
#include "delay.h"

// start snippet init
void KEY_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOE, ENABLE);

    GPIO_InitTypeDef pin;
    pin.GPIO_Speed = GPIO_Speed_2MHz;

    pin.GPIO_Pin  = KEY_UP_PIN;
    pin.GPIO_Mode = GPIO_Mode_IPD;
    GPIO_Init(KEY_UP_PORT, &pin);

    pin.GPIO_Pin  = KEY0_PIN | KEY1_PIN | KEY2_PIN;
    pin.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(KEY_PORT, &pin);
}
// end snippet init

// start snippet which
static int which_key(void)
{
    if (KEY_UP == 1) return KEY_UP_PRESSED;
    if (KEY0 == 0)   return KEY0_PRESSED;
    if (KEY1 == 0)   return KEY1_PRESSED;
    if (KEY2 == 0)   return KEY2_PRESSED;
    return NO_KEY;
}
// end snippet which

// start snippet scan
int KEY_Scan(int repeat)
{
    static int is_held = 0;

    int key = which_key();
    delay_ms(10);
    if (key != which_key()) {
        return NO_KEY;
    }

    if (key == NO_KEY) {
        is_held = 0;
        return NO_KEY;
    }
    if (is_held && !repeat) {
        return NO_KEY;
    }
    is_held = 1;
    return key;
}
// end snippet scan
