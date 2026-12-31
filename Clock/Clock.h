#ifndef CLOCK_H
#define CLOCK_H

#include "STM32.h"

//Function to implement a 72MHZ clock

void SystemClock_72MHZ(){


    //step 1 enable external clock HSE bit 16 and wait for HSERDY bit 17 in Clock control register(RCC_CR)
    RCC_CR |= (1<<16);                      //Turn on HSE
    while (!(RCC_CR & (1<<17)));            //wait till the HSERDY flag enabled

    /*step 2, Enable Prefetch buffer and enable Flash latency to 2 wait cycles.
    !!CORTEX CPU max speed upto 72MHZ, but Flash memory speed only 24MHZ so to match this need to introduce latency for flash read requst by CPU for 2 clock cycles
    By enabling prefetch buffer the flash memory read and stored for next execution in buffer if the execution address are consecutive and not throttle CPU speed,
    but any jmp instruction would disturb this flow.
    */
    FLASH_ACR |= (1<<4);     //Enable Prefetch Buffer, 4th bit in FASH_ACR register
    FLASH_ACR &= ~(0x7);     //clear all the latency bits 0,1,2
    FLASH_ACR |= (0x2);       //set latency 2 wait cycles, 010 is 2 wait cycles in forst 3 bit  

    //Step 3 configure Prescalar for AHB, APB1, APB2 Bus, AHB and APB2 run at max speed butu APB1 runs at 36MHZ max

    RCC_CFGR &= ~(0xF << 4);    //AHB Prescalar, 0000: SYSCLK not divided
    RCC_CFGR &= ~(0x7 << 11);   //APB2 Prescalar, 000: HCLK not divided
    RCC_CFGR &= ~(0x7 << 8);    //clearing all the bits for APB1
    RCC_CFGR |= (0x4 << 8);    //APB1 Prescalar, 100: HCLK divided by 2

    //Step 4 configure PLL source and Prescalar and setPLL multipliar in RCC configiration bit
    RCC_CFGR |= (1 <<16);       //PLLSRC is 1: HSE oscillator clock selected as PLL input clock
    RCC_CFGR &= ~(1 << 17);     //PLLXTPRE is 0: HSE clock not divided
    RCC_CFGR &= ~(0xF << 18);   //Clear PLLMUL bits 18:21
    RCC_CFGR |= (0x7 << 18);    //PLLMUL is 0111: PLL input clock x 9

    //Step 5 Turn PLL on and wait till the PLL ready in RCC_CR
    RCC_CR |= (1 << 24);     //1: PLL ON
    while(!(RCC_CR & (1<<25)));
    
    //Step 6 Set system clock to PLL and wait for Harware confirmation
    RCC_CFGR &= ~(0x3);     //Clear SW bit 0:1
    RCC_CFGR |= (0x2);      //Set 10: PLL selected as system clock
    while ((RCC_CFGR & (0x3 << 2)) != (0x2 << 2));  //wait untill the Bits 3:2 SWS: System clock switch status becames 10: PLL used as system clock
    

}

#endif


