#include <stdint.h>
#include "registers.h"

static void led_init();
static void led_togle();

/* === Простая задержка === */
static void delay_simple(uint32_t count) {
    while (count--) { __asm__ volatile ("nop"); }
}

/* === UART: инициализация с доп. проверками === */
static void uart_init(void) {
    RCC_AHB1ENR |= (1U << 0);   /* GPIOA */
    RCC_APB1ENR |= (1U << 17);  /* USART2 */
    
    /* PA2 (TX) -> AF7, high speed, no pull */
    GPIOA_MODER &= ~(3U << 4); GPIOA_MODER |= (2U << 4);
    GPIOA_OSPEEDR |= (3U << 4);
    GPIOA_PUPDR &= ~(3U << 4);  /* явно: no pull */
    GPIOA_AFRL &= ~(0xFU << 8); GPIOA_AFRL |= (7U << 8);
    
    /* USART2: 115200 8N1 */
    USART2_BRR = 0x8B;
    USART2_CR1 = USART_CR1_TE | USART_CR1_UE;
    
    /* Ждём, пока USART реально включится (флаг TEACK в ISR, но у F4 его нет) */
    /* Поэтому просто подождем ~1 мс */
    delay_simple(16000);  /* ~1 мс @ 16 MHz */
}

/* === Отправка символа с тайм-аутом === */
static void uart_putc(char c) {
    volatile uint32_t timeout = 10;  /* ~6 мс @ 16 MHz */
    while (((USART2_SR & USART_SR_TXE) == 0) && timeout--) {
        /* Ждём, пока передатчик не освободится */
        led_togle();
        delay_simple(800000);  /* ~500 мс */
    }
    /* Если тайм-аут истёк — пропускаем символ, чтобы не зависнуть */
    if (timeout) {
        USART2_DR = (uint8_t)c;
    }
}

static void led_init(){
    /* LED setup */
    RCC_AHB1ENR |= (1U << 0);
    GPIOA_MODER &= ~(3U << 10); GPIOA_MODER |= (1U << 10);
}
static void led_togle(){
    GPIOA_ODR ^= (1U << LED_PIN);
}

/* === Main === */
int main(void) {
    led_init();
    
    /* UART init */
    uart_init();
    
    
    /* Мигать и отправлять счётчик */
    uint32_t cnt = 0;
    while (1) {
        //GPIOA_ODR ^= (1U << LED_PIN);
        //led_togle();
        
        /* Отправить цифру простейшим способом */
        uart_putc(0x55);
        uart_putc('\r');
        uart_putc('\n');
        cnt++;
        
        delay_simple(8000000);
    }
}
