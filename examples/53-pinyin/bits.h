#ifndef BITS_H
#define BITS_H

#include "stm32f10x.h"

// start snippet alias
#define ALIAS(address, bit)  (((address) & 0xF0000000) + 0x02000000 \
                              + (((address) & 0x000FFFFF) << 5) + ((bit) << 2))
#define BIT(reg, bit)        (*(volatile uint32_t *)ALIAS((uint32_t)&(reg), bit))
// end snippet alias

// start snippet pins
#define PAout(n)  BIT(GPIOA->ODR, n)
#define PBout(n)  BIT(GPIOB->ODR, n)
#define PCout(n)  BIT(GPIOC->ODR, n)
#define PDout(n)  BIT(GPIOD->ODR, n)
#define PEout(n)  BIT(GPIOE->ODR, n)
#define PFout(n)  BIT(GPIOF->ODR, n)
#define PGout(n)  BIT(GPIOG->ODR, n)

#define PAin(n)   BIT(GPIOA->IDR, n)
#define PBin(n)   BIT(GPIOB->IDR, n)
#define PCin(n)   BIT(GPIOC->IDR, n)
#define PDin(n)   BIT(GPIOD->IDR, n)
#define PEin(n)   BIT(GPIOE->IDR, n)
#define PFin(n)   BIT(GPIOF->IDR, n)
#define PGin(n)   BIT(GPIOG->IDR, n)
// end snippet pins

#endif
