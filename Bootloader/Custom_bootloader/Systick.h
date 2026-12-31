#ifndef SYSTICK_H
#define SYSTICK_H

#include "STM32.h"

//Function To implement Systick Timer and Delay Function

volatile uint32_t Millisec = 0;


//Function to initialise systick registers 
void systic_init(){

/*SysTick reload value register (STK_LOAD)
used to load the value to the STK_VAL register when it gets to 0
its 24 bit wide so max value 0xFFFFFF which is 16,777,215 but the CPU speed is 72,000,000 so
for each clock pulse the STK_VAL value will decrement 1, 
72MHZ = 1sec, we dont have that range so will calculate for each millisec
72000000/1000 = 72000
counter reach till 0 so subtract 1, reload value = 71999
*/

STK_LOAD = 71999;

/*SysTick current value register (STK_VAL)
current value register is the counter which value decrement for each clock cycle
and reach value 0 and trigger interupt, after relaod value from STK_LOAD register
STK_VAL = 0 guarantees that the very first tick starts cleanly from 71,999
*/
STK_VAL = 0;


/*STK_CTRL - SysTick control and status register used to enable and configure the Systick
enable Systick in STK_CTRL bit 0
enable Systick Interupt in STK_CTRL bit 1
assign clock source as Processor clock in bit 2 */
STK_CTRL = (1 << 0) | (1 << 1) | (1 << 2);  // ENABLE: start counter  // TICKINT: enable interrupt  // CLKSOURCE: use CPU clock
}


void systic_end(void){
    
    //function to disble Systick

    STK_CTRL = 0;       //disable control register
    STK_LOAD = 0;       //clear load register
    STK_VAL  = 0;       //clear current value register


}

//Systick Interupt Hnadler function
//will triggered for each 1 millisec
void SysTick_Handler(void){

    //Increment at each millisec till reach max value
    Millisec++;
}

void delay_ms(uint32_t des_millisec){

    uint32_t start_count = Millisec;
    while((Millisec - start_count) < des_millisec);

}

#endif