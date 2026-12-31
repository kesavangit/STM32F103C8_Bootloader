#include "STM32.h"
#include "Clock.h"
#include "Systick.h"


// main function where Program starts after Reset Handler
int main(void){

    //Configure System clock speed to 72MHZ
    SystemClock_72MHZ();
    systic_init();          //enable systick timer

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

    while(1){

        //Blink the Onboard LED in PIN 13

        *gpio_c_ODR |= (1 << PC13);    //make pin13 bit 1 in ODR register to make the PIN13 HIGH

        delay_ms(1000);                                    //simple busy-wait loop

        *gpio_c_ODR &= ~(1 << PC13);   //make only pin13 bit as 0 use & operation, will make the PIN13 LOW

        delay_ms(1000);                                    //simple busy-wait loop

    }


}