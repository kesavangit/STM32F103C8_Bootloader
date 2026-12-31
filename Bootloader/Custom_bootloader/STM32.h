#ifndef STM32_H
#define STM32_H

#include <stdint.h>


#define RCC_BASE    0x40021000UL        //RCC Base address
#define PORTC_BASE  0x40011000UL        //PORTC Base address
#define STK_BASE    0xE000E010UL        //sytick Base address

#define RCC_APB2ENR (volatile uint32_t *)(RCC_BASE + 0x18UL)         //Address offset 0x18 for RCC_APB2ENR clock control register
#define GPIOC_CRH   (volatile uint32_t *)(PORTC_BASE + 0x04UL)       //Configuration Register High(CRH) register offset 4 where pin13 Present
#define GPIOC_ODR   (volatile uint32_t *)(PORTC_BASE + 0x0CUL)       //Output Direction Register(ODR) register offset 12 where pin13 Present

//Clock Related Registers
#define RCC_CR *(volatile uint32_t *)RCC_BASE                        //RCC_CR register with offset 0
#define RCC_CFGR *(volatile uint32_t *)(RCC_BASE + 0x04)             //RCC_CFGR register with offset 4  

//Flash Related Macros
#define FLASH_ACR (*(volatile uint32_t *)0x40022000UL)               //Flash Interface address

//Systick Related Registers
#define STK_CTRL *(volatile uint32_t *)STK_BASE                      //Systick control register
#define STK_LOAD *(volatile uint32_t *)(STK_BASE + 0x04)             //Systick reload value register
#define STK_VAL *(volatile uint32_t *)(STK_BASE + 0x08)              //Systick current value register
#define STK_CALIB *(volatile uint32_t *)(STK_BASE + 0x0C)            //Systick calibration value register

#define PC13 13        //Macro for Pin 13 onboard LED                 

volatile uint32_t *rcc_apb2     = RCC_APB2ENR;
volatile uint32_t *gpio_c_crh   = GPIOC_CRH;
volatile uint32_t *gpio_c_ODR   = GPIOC_ODR;

#endif