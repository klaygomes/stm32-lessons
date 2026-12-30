#ifndef REGISTERS_H
#define REGISTERS_H

// start snippet addresses
#define REGISTER(address) (*(volatile unsigned int *)(address))

#define PERIPH_BASE     0x40000000u
#define APB2PERIPH_BASE (PERIPH_BASE + 0x00010000u)
#define AHBPERIPH_BASE  (PERIPH_BASE + 0x00020000u)

#define GPIOB_BASE (APB2PERIPH_BASE + 0x0C00u)
#define RCC_BASE   (AHBPERIPH_BASE + 0x1000u)

#define GPIOB_CRL   REGISTER(GPIOB_BASE + 0x00u)
#define GPIOB_BSRR  REGISTER(GPIOB_BASE + 0x10u)
#define RCC_APB2ENR REGISTER(RCC_BASE + 0x18u)
// end snippet addresses

#endif
