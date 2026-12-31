ENTRY(Reset_Handler)  /*Entry Point: tell the debugger/linker where execution logically begins */

/*MEMORY command used to describe different memory present in the target and their start address and size information, */
/*also we can fine tune various memories available in your target and allow different sections to occupy different memory areas */

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 16K         /* deticating only 16kb for Application */
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 20K

}
 

/* Initial Stack Pointer: very end of SRAM (full descending stack) */
_estack = ORIGIN(SRAM) + LENGTH(SRAM);  /* 0x20005000 this line calculates the top address of SRAM and stores it in a symbol _estack*/

SECTIONS{

    /* The Dot (.) — The Location Counter Think of . as a moving cursor that tracks the current memory address as the linker lays out your program. */
    /* The Asterisk (*) — The Wildcard * means "match anything / everything." Before the parentheses (File matching), Inside the parentheses (Section name matching) */

    .text :                     /*creating a new section to store code and constant */
    {
        *(.isr_vector)           /* Vector table MUST be first at 0x08000000 */
        *(.text*)               /*look for .text section from all the object file and grab section name start with .text and place*/
        *(.rodata*)             /*look for .rodata section from all the object file and grab section name start with .rodata and place*/
        . = ALIGN(4);           /*tound up the location counter to multiplayer of 4, to start next section from new address line for fast 32bit access*/
        _etext = .;             /*get the end address of the text section*/
    } > FLASH                    /* Code & Constants live in Flash */


    _la_data = LOADADDR(.data); /* Address in Flash where initial values of .data are stored (LMA) */

    .data :                     /*data section contains Initialized global/static variables: stored in Flash, run in SRAM */
    {
         _sdata = .;            /*get the start address of the data section in sram(VMA)*/
        *(.data*)               /*look for .data section from all the object file and grab section name start with .data and place */
        . = ALIGN(4);           /*tound up the location counter to multiplayer of 4, to start next section from new address line for fast 32bit access*/
        _edata = .;             /*get the end address of the data section in sram(VMA)*/
    } > SRAM AT> FLASH          /* Load address(LMA) is flash and execution address(VMA) sram */


    .bss :                      /*bss section contains Uninitialized global/static variables, needs to assigned with 0 during startup */
    {
        _sbss = .;              /*get the start address of the bss section in sram */
        *(.bss*)                /*look for .bss section from all the object file and grab section name start with .bss and place */
        *(COMMON)               /* Grabs any tentative uninitialized globals and zeroes them too */
        . = ALIGN(4);           /*tound up the location counter to multiplayer of 4, to start next section from new address line for fast 32bit access*/
        _ebss = .;              /*get the end address of the bss section in sram*/
    } > SRAM


}