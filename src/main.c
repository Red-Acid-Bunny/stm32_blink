#include <stdint.h>

#define USE_USART 1
#include "registers.h"

#define LED_PIN 5
#define CPU_FREQ_HZ 16000000U

static void led_init();
static void led_togle();

/* === Простая задержка === */
static void delay_simple(uint32_t count) {
  while (count--) {
    __asm__ volatile("nop");
  }
}

void int_to_string_signed(int num, char *str) {
  char temp[12];
  int i = 0, is_negative = 0;

  if (num < 0) {
    is_negative = 1;
    num = -num; // Работаем с положительным числом
  }

  if (num == 0) {
    temp[i++] = '0';
  } else {
    while (num > 0) {
      temp[i++] = '0' + (num % 10);
      num /= 10;
    }
  }

  temp[i] = '\0';

  // Формируем итоговую строку с учётом знака
  int j = 0;
  if (is_negative) {
    str[j++] = '-';
  }
  for (int k = i - 1; k >= 0; k--) {
    str[j++] = temp[k];
  }
  str[j] = '\0';
}

/* === UART: инициализация с доп. проверками === */
static void uart_init(void) {
  RCC_AHB1ENR |= (1U << 0); /* GPIOA */
  USARTx_EN();

  GPIOA_MODER &= ~(3U << (GPIO_PIN_TX * 2));
  GPIOA_MODER |= (2U << (GPIO_PIN_TX * 2));
  GPIOA_OSPEEDR |= (3U << (GPIO_PIN_TX * 2));
  GPIOA_PUPDR &= ~(3U << (GPIO_PIN_TX * 2));

  if (GPIO_PIN_TX < 8) {
    GPIOA_AFRL &= ~(0xFU << (GPIO_PIN_TX * 4));
    GPIOA_AFRL |= (GPIO_AF_USARTx << (GPIO_PIN_TX * 4));
  } else {
    GPIOA_AFRH &= ~(0xFU << ((GPIO_PIN_TX - 8) * 4));
    GPIOA_AFRH |= (GPIO_AF_USARTx << ((GPIO_PIN_TX - 8) * 4));
  }

  USARTx_BRR = (CPU_FREQ_HZ + 57600) / 115200;
  USARTx_CR1 = USART_CR1_TE | USART_CR1_UE;
  delay_simple(1000);
}

/* === Отправка символа с тайм-аутом === */
static void uart_putc(char c) {
  volatile uint32_t timeout = 1000; /* ~6 мс @ 16 MHz */
  while (((USARTx_SR & USART_SR_TXE) == 0) && timeout--) {
    /* Ждём, пока передатчик не освободится */
  }
  /* Если тайм-аут истёк — пропускаем символ, чтобы не зависнуть */
  if (timeout) {
    USARTx_DR = (uint8_t)c;
  }
}

static void uart_puts(const char *s) {
  while (*s) {
    uart_putc(*s++);
  }
}

static void led_init() {
  /* LED setup */
  RCC_AHB1ENR |= (1U << 0);
  GPIOA_MODER &= ~(3U << 10);
  GPIOA_MODER |= (1U << 10);
}

static void led_togle() { GPIOA_ODR ^= (1U << LED_PIN); }

/* === Main === */
int main(void) {
  led_init();

  /* UART init */
  uart_init();

  /* Мигать и отправлять счётчик */
  uint32_t cnt = 0;
  while (1) {
    led_togle();
    char str[32];
    int_to_string_signed(cnt, str);

    /* Отправить цифру простейшим способом */
    uart_puts(str);
    uart_putc('\r');
    uart_putc('\n');
    cnt--;

    delay_simple(DELAY_COUNT);
  }
}
