.syntax unified
.cpu cortex-m4
.fpu softvfp
.thumb

.global _estack
.global Reset_Handler

.section .isr_vector, "a", %progbits
.type g_pfnVectors, %object
g_pfnVectors:
    .word _estack
    .word Reset_Handler
    .word Default_Handler  /* NMI */
    .word Default_Handler  /* HardFault */
    .word Default_Handler  /* MemManage */
    .word Default_Handler  /* BusFault */
    .word Default_Handler  /* UsageFault */
    .word 0                /* Reserved */
    .word 0                /* Reserved */
    .word 0                /* Reserved */
    .word 0                /* Reserved */
    .word Default_Handler  /* SVCall */
    .word 0                /* Reserved */
    .word 0                /* Reserved */
    .word Default_Handler  /* PendSV */
    .word Default_Handler  /* SysTick */

.text
.thumb_func
.type Reset_Handler, %function
Reset_Handler:
    ldr sp, =_estack

    /* Копируем .data из Flash в RAM */
    ldr r0, =_sdata
    ldr r1, =_edata
    ldr r2, =_etext
    b data_loop
data_copy:
    ldr r3, [r2], #4
    str r3, [r0], #4
data_loop:
    cmp r0, r1
    blt data_copy

    /* Обнуляем .bss */
    ldr r0, =_sbss
    ldr r1, =_ebss
    movs r2, #0
    b bss_loop
bss_zero:
    str r2, [r0], #4
bss_loop:
    cmp r0, r1
    blt bss_zero

    bl main
    b .

.thumb_func
Default_Handler:
    b Default_Handler
