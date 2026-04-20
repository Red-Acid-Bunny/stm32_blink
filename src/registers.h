#ifndef STM32F446RE_H
#define STM32F446RE_H

/* === RCC === */
// #include <sys/select.h>
#define RCC_BASE 0x40023800
#define RCC_AHB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x30))
#define RCC_APB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x40))
#define RCC_APB2ENR (*(volatile uint32_t *)(RCC_BASE + 0x44))
#define RCC_APB2ENR_USART1 (1U << 4)

/* === GPIOA === */
#define GPIOA_BASE 0x40020000
#define GPIOA_MODER (*(volatile uint32_t *)(GPIOA_BASE + 0x00))
#define GPIOA_OTYPER (*(volatile uint32_t *)(GPIOA_BASE + 0x04))
#define GPIOA_OSPEEDR (*(volatile uint32_t *)(GPIOA_BASE + 0x08))
#define GPIOA_PUPDR (*(volatile uint32_t *)(GPIOA_BASE + 0x0C))
#define GPIOA_AFRL (*(volatile uint32_t *)(GPIOA_BASE + 0x20))
#define GPIOA_AFRH (*(volatile uint32_t *)(GPIOA_BASE + 0x24))
#define GPIOA_ODR (*(volatile uint32_t *)(GPIOA_BASE + 0x14))

/* === USART1 === */
#define USART1_BASE 0x40011000

/* === USART2 === */
#define USART2_BASE 0x40004400

/* === USART3 === */
#define USART3_BASE 0x40004800

/* === UART4 === */
#define UART4_BASE 0x40004C00

/* === UART5 === */
#define UART5_BASE 0x40005000

/* === Смещения регистров (одинаковы для всех экземпляров) === */
#define USART_SR_OFF 0x00
#define USART_DR_OFF 0x04
#define USART_BRR_OFF 0x08
#define USART_CR1_OFF 0x0C
#define USART_CR2_OFF 0x10
#define USART_CR3_OFF 0x14
#define USART_GTPR_OFF 0x18

/* === Автоматическое сопоставление параметров === */
#if !defined(USE_USART)
#define USE_USART 2 /* Default: USART2 на NUCLEO-F446RE */
#endif

#if USE_USART == 1
#define USARTx_BASE USART1_BASE
#define USARTx_EN() (RCC_APB2ENR |= (1U << 4)) /* USART1EN = бит 4 APB2 */
#define GPIO_PIN_TX 9                          /* PA9 */
#define GPIO_PIN_RX 10                         /* PA10 */
#define GPIO_AF_USARTx 7                       /* AF7 для USART1 */
#define DELAY_COUNT 800000                     /* Для QEMU */

#elif USE_USART == 2
#define USARTx_BASE USART2_BASE
#define USARTx_EN() (RCC_APB1ENR |= (1U << 17)) /* USART2EN = бит 17 APB1 */
#define GPIO_PIN_TX 2                           /* PA2 */
#define GPIO_PIN_RX 3                           /* PA3 */
#define GPIO_AF_USARTx 7                        /* AF7 для USART2 */
#define DELAY_COUNT 800000                      /* Реальная задержка */

#elif USE_USART == 3
#define USARTx_BASE USART3_BASE
#define USARTx_EN() (RCC_APB1ENR |= (1U << 18)) /* USART3EN = бит 18 */
#define GPIO_PIN_TX 10                          /* PB10 */
#define GPIO_PIN_RX 11                          /* PB11 */
#define GPIO_AF_USARTx 7
#define DELAY_COUNT 800000

#elif USE_USART == 4
#define USARTx_BASE UART4_BASE
#define USARTx_EN() (RCC_APB1ENR |= (1U << 19)) /* UART4EN = бит 19 */
#define GPIO_PIN_TX 10                          /* PC10 */
#define GPIO_PIN_RX 11                          /* PC11 */
#define GPIO_AF_USARTx 7
#define DELAY_COUNT 800000

#elif USE_USART == 5
#define USARTx_BASE UART5_BASE
#define USARTx_EN() (RCC_APB1ENR |= (1U << 20)) /* UART5EN = бит 20 */
#define GPIO_PIN_TX 13                          /* PB13 */
#define GPIO_PIN_RX 12                          /* PB12 */
#define GPIO_AF_USARTx 7
#define DELAY_COUNT 800000

#else
#error "Invalid USE_USART value. Use 1..5"
#endif

/* === Универсальные макросы для регистров (работают для любого экземпляра) ===
 */
#define USARTx_SR (*(volatile uint32_t *)(USARTx_BASE + USART_SR_OFF))
#define USARTx_DR (*(volatile uint32_t *)(USARTx_BASE + USART_DR_OFF))
#define USARTx_BRR (*(volatile uint32_t *)(USARTx_BASE + USART_BRR_OFF))
#define USARTx_CR1 (*(volatile uint32_t *)(USARTx_BASE + USART_CR1_OFF))
#define USARTx_CR2 (*(volatile uint32_t *)(USARTx_BASE + USART_CR2_OFF))
#define USARTx_CR3 (*(volatile uint32_t *)(USARTx_BASE + USART_CR3_OFF))
#define USARTx_GTPR (*(volatile uint32_t *)(USARTx_BASE + USART_GTPR_OFF))

#define USART_SR_PE (1U << 0)
#define USART_SR_FE (1U << 1)
#define USART_SR_NF (1U << 2)
#define USART_SR_ORE (1U << 3)
#define USART_SR_IDLE (1U << 4)
#define USART_SR_RXNE (1U << 5)
#define USART_SR_TC (1U << 6)
#define USART_SR_TXE (1U << 7)
#define USART_SR_LBD (1U << 8)
#define USART_SR_CTS (1U << 9)

#define USART_CR1_SBK (1U << 0)
#define USART_CR1_RWU (1U << 1)
#define USART_CR1_RE (1U << 2)
#define USART_CR1_TE (1U << 3)
#define USART_CR1_IDLEIE (1U << 4)
#define USART_CR1_RXNEIE (1U << 5)
#define USART_CR1_TCIE (1U << 6)
#define USART_CR1_TXEIE (1U << 7)
#define USART_CR1_PEIE (1U << 8)
#define USART_CR1_PS (1U << 9)
#define USART_CR1_PCE (1U << 10)
#define USART_CR1_WAKE (1U << 11)
#define USART_CR1_M (1U << 12)
#define USART_CR1_UE (1U << 13)
#define USART_CR1_OVER8 (1U << 15)

#define USART_CR2_LINEN (1U << 14)
// #define USART_CR2_STOP[1:0] (1U << 13)
#define USART_CR2_CLKEN (1U << 11)
#define USART_CR2_CPOL (1U << 10)
#define USART_CR2_CPHA (1U << 9)
#define USART_CR2_LBCL (1U << 8)
#define USART_CR2_LBDIE (1U << 6)
#define USART_CR2_LBDL (1U << 5)
// #define USART_CR2_ADD[3:0] (1U << 3)

#define USART_CR3_EIE (1U << 0)
#define USART_CR3_IREN (1U << 1)
#define USART_CR3_IRLP (1U << 2)
#define USART_CR3_HDSEL (1U << 3)
#define USART_CR3_NACK (1U << 4)
#define USART_CR3_SCEN (1U << 5)
#define USART_CR3_DMAR (1U << 6)
#define USART_CR3_DMAT (1U << 7)
#define USART_CR3_RTSE (1U << 8)
#define USART_CR3_CTSE (1U << 9)
#define USART_CR3_CTSIE (1U << 10)
#define USART_CR3_ONEBI (1U << 11)

#endif
