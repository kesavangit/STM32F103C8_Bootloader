#include <stdint.h>  //for uint32 datatype


extern uint32_t _estack;   //start address of the stack get from linker script, (end of ram)
extern uint32_t _la_data;  //start address for the initialization values of the .data section in flash
extern uint32_t _sdata;    //start address for the .data section in SRAM defined in the linker script
extern uint32_t _edata;    //end address for the .data section in SRAM defined in the linker script
extern uint32_t _sbss;     //start address for the .bss section in SRAM defined in the linker script
extern uint32_t _ebss;     //end address for the .bss section in SRAM defined in the linker script

extern int main(void);      //main function prototype


void Reset_Handler(void);   //used to initialise data and bss sections in ram  
void Default_Handler(void); //Default function for undefined handlers, it will be used for all the interrupts which are not defined by the user

void NMI_Handler(void)                  __attribute__ ((weak, alias("Default_Handler")));
void HardFault_Handler(void)            __attribute__ ((weak, alias("Default_Handler")));
void MemManage_Handler(void)            __attribute__ ((weak, alias("Default_Handler")));
void BusFault_Handler(void)             __attribute__ ((weak, alias("Default_Handler")));
void UsageFault_Handler(void)           __attribute__ ((weak, alias("Default_Handler")));
void SVCall_Handler(void)               __attribute__ ((weak, alias("Default_Handler")));
void Debug_Monitor_Handler(void)        __attribute__ ((weak, alias("Default_Handler")));
void PendSV_Handler(void)               __attribute__ ((weak, alias("Default_Handler")));
void SysTick_Handler(void)              __attribute__ ((weak, alias("Default_Handler")));


//defining vector table and placing in .isr_vector section using section attribute

const uint32_t Vector_table[]   __attribute__((section(".isr_vector"))) = {

(uint32_t)&_estack,         //initial stack pointer (Main stack pointer)
(uint32_t)Reset_Handler,    //reset handler in Program Counter
(uint32_t)NMI_Handler,
(uint32_t)HardFault_Handler,
(uint32_t)MemManage_Handler,
(uint32_t)BusFault_Handler,
(uint32_t)UsageFault_Handler,
0,
0,
0,
0,                          /* 0x1C - 0x28: Reserved */
(uint32_t)SVCall_Handler,
(uint32_t)Debug_Monitor_Handler,
0,
(uint32_t)PendSV_Handler,
(uint32_t)SysTick_Handler,

};




//Reset Handler used to copy data section from flash to ram and make bss to 0
void Reset_Handler(void){

    uint32_t *src =  &_la_data;      //data section start address in flash
    uint32_t *dst =  &_sdata;        //data section start address in SRAM

    //Step A: Copy .data section from Flash to SRAM */
    while(dst < &_edata){
        *dst++ = *src++;
    }

    /* Step B: Zero out .bss section in SRAM */
    dst = &_sbss;
    while (dst < &_ebss)
    {
        *dst++ = 0U;
    }


    //Step C: call main function
    main();

}

void Default_Handler(void){
    while(1);
}