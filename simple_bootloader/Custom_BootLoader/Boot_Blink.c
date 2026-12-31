#include "STM32.h"


#define APP_ADDRESS  0x08004000UL       //Main application start address

//Simpe Delay function
void delay(){

    for (volatile int Dtime=0; Dtime < 100000; Dtime++){
         __asm("nop");  // No operation Instruction for ARM
    }
    
}

typedef void (*pointer_function)(void);

void jump_to_APP(){

    /*function to Jump to main application*/

    uint32_t app_reset = *(volatile uint32_t *)(APP_ADDRESS + 4UL);     //address of applications reset Handler

    pointer_function App_entry = (pointer_function)app_reset;

    App_entry();        //jump to address

}


// main function where Program starts after Reset Handler
int main(void){

    //enbale PORTC clock in APB2 register
    //PORTC Present in 4th bit of APB2 enabler register
    //Bit set to 1 is clock enable
    *rcc_apb2 |= (1 << 4);

    //configure PIN13 as output
    //Step 1 Clear all the CNF and Mode bits for PIN13, bit 22,23 is CNF and bit 20,21 is mode
    //Step 2 configure CNF bit to output, value 00: General purpose output push-pull
    //Step 3 configure mode bit as ouput and speed, value 10: Output mode, max speed 2 MHz.

    *gpio_c_crh &= ~(0xF << 20);        //clear all 4 bits to zero
    *gpio_c_crh &= ~(0x03 << 22);       //make CNF bit only 22,23 to zero, not required since we cleared the bit
    *gpio_c_crh |= (0x02 << 20);        //make mode bit 20,21 to 10

    //Infinite executable loop
    int i=0;
    while(i++ < 10){

        //Blink the Onboard LED in PIN 13

        *gpio_c_ODR |= (1 << PC13);    //make pin13 bit 1 in ODR register to make the PIN13 HIGH

        delay();                                    //simple busy-wait loop

        *gpio_c_ODR &= ~(1 << PC13);   //make only pin13 bit as 0 use & operation, will make the PIN13 LOW

        delay();                                    //simple busy-wait loop

    }

    jump_to_APP();


}