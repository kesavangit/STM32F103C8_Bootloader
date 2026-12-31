#ifndef APPLICATION_H
#define APPLICATION_H


#define APP_ADDRESS 0x08004000UL      //Main application start address
#define SCB_VTOR    (*(volatile uint32_t *)0xE000ED08UL)        //Vector table offset register

#define STACK_POINTER APP_ADDRESS

#endif