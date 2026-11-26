#ifndef __LED_H
#define __LED_H

/* 正点原子战舰 F407: LED0 = PF9, LED1 = PF10, 低电平点亮 */
#define LED0 9u
#define LED1 10u

void LED_Init(void);
void LED_On(unsigned int pin);
void LED_Off(unsigned int pin);
void LED_Toggle(unsigned int pin);

#endif
