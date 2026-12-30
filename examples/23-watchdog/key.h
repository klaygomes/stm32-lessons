#ifndef KEY_H
#define KEY_H

#include "bits.h"

// start snippet pins
#define KEY_UP_PORT  GPIOA
#define KEY_UP_PIN   GPIO_Pin_0

#define KEY_PORT     GPIOE
#define KEY0_PIN     GPIO_Pin_4
#define KEY1_PIN     GPIO_Pin_3
#define KEY2_PIN     GPIO_Pin_2

#define KEY_UP  PAin(0)
#define KEY0    PEin(4)
#define KEY1    PEin(3)
#define KEY2    PEin(2)
// end snippet pins

// start snippet names
#define NO_KEY          0
#define KEY_UP_PRESSED  1
#define KEY0_PRESSED    2
#define KEY1_PRESSED    3
#define KEY2_PRESSED    4
// end snippet names

void KEY_Init(void);
int KEY_Scan(int repeat);

#endif
