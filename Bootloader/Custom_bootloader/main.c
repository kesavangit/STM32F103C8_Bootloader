#include "STM32.h"
#include "Clock.h"
#include "Systick.h"
#include "Application.h"


typedef void (*fn_pointer)(void);

/*Function to implement jumping from Bootloader to Application*/
void Jump_To_App(){

    //assign function pointer to Main application address
    uint32_t app_reset = *(volatile uint32_t*)(APP_ADDRESS + 4UL);
    fn_pointer Application_Jump = (fn_pointer)app_reset;

    //disable systick interupt and systick timer before jumping to main application
    systic_end();

    //VTOR register used to set the offset for Vector table, it tells the CPU where in memory the active Vector Table starts.
    //so for any interupt or reset we can use seperate vector table for main application
    SCB_VTOR = APP_ADDRESS;

    //stack pointer reset to start of the stack before jumping to bootloder
    //do not perform any operations once stack pointer reset
    uint32_t app_stack = *(volatile uint32_t*)(STACK_POINTER);
    __asm volatile ("msr msp, %0" : : "r" (app_stack));       // Resets MSP to top of SRAM

    //Jump to address by calling the function pointer
    Application_Jump();

}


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
    int i=0;
    while(i++ < 10){

        //Blink the Onboard LED in PIN 13

        *gpio_c_ODR |= (1 << PC13);    //make pin13 bit 1 in ODR register to make the PIN13 HIGH

        delay_ms(1000);                                    //simple busy-wait loop

        *gpio_c_ODR &= ~(1 << PC13);   //make only pin13 bit as 0 use & operation, will make the PIN13 LOW

        delay_ms(100);                                    //simple busy-wait loop



    }

    Jump_To_App();


}