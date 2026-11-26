#include "led.h"

/* 寄存器地址：STM32F407，APB1 = 42MHz, AHB1 = 168MHz */
#define RCC_BASE      0x40023800u
#define GPIOF_BASE    0x40021400u

#define RCC_AHB1ENR   (*(volatile unsigned int *)(RCC_BASE  + 0x30u))
#define GPIOF_MODER   (*(volatile unsigned int *)(GPIOF_BASE + 0x00u))
#define GPIOF_OTYPER  (*(volatile unsigned int *)(GPIOF_BASE + 0x04u))
#define GPIOF_OSPEEDR (*(volatile unsigned int *)(GPIOF_BASE + 0x08u))
#define GPIOF_PUPDR   (*(volatile unsigned int *)(GPIOF_BASE + 0x0Cu))
#define GPIOF_ODR     (*(volatile unsigned int *)(GPIOF_BASE + 0x14u))
#define GPIOF_BSRR    (*(volatile unsigned int *)(GPIOF_BASE + 0x18u))

#define GPIOF_EN      (1u << 5u)
#define MODE_MASK(p)  (3u << ((p) * 2u))
#define MODE_OUT(p)   (1u << ((p) * 2u))
#define PIN_MASK(p)   (1u << (p))

void LED_Init(void)
{
    RCC_AHB1ENR |= GPIOF_EN;

    GPIOF_MODER &= ~(MODE_MASK(LED0) | MODE_MASK(LED1));
    GPIOF_MODER |=  (MODE_OUT(LED0)  | MODE_OUT(LED1));

    GPIOF_OTYPER  &= ~(PIN_MASK(LED0) | PIN_MASK(LED1));
    GPIOF_OSPEEDR &= ~(MODE_MASK(LED0) | MODE_MASK(LED1));
    GPIOF_PUPDR   &= ~(MODE_MASK(LED0) | MODE_MASK(LED1));

    /* BSRR 高 16 位置位 = 输出高电平 = LED 灭 */
    GPIOF_BSRR = (PIN_MASK(LED0) | PIN_MASK(LED1)) << 16;
}

void LED_On(unsigned int pin)
{
    GPIOF_BSRR = PIN_MASK(pin);
}

void LED_Off(unsigned int pin)
{
    GPIOF_BSRR = PIN_MASK(pin) << 16;
}

void LED_Toggle(unsigned int pin)
{
    if ((GPIOF_ODR & PIN_MASK(pin)) != 0u) {
        LED_On(pin);
    } else {
        LED_Off(pin);
    }
}
