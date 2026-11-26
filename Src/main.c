#include "led.h"

/* 简易延时：168MHz 下约 500ms 一档，仅用于跑通现象，正式工程请用 SysTick */
static void delay(unsigned int ticks)
{
    volatile unsigned int i;
    while (ticks > 0u) {
        ticks--;
        i = 0u;
        while (i < 8000u) {
            i++;
        }
    }
}

int main(void)
{
    LED_Init();

    for (;;) {
        LED_On(LED0);
        LED_Off(LED1);
        delay(500u);

        LED_Off(LED0);
        LED_On(LED1);
        delay(500u);
    }
}
