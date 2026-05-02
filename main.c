#include <stdint.h>

#define RCC_BASE        0x40023800
#define GPIOA_BASE      0x40020000

#define RCC_AHB1ENR     (*(volatile uint32_t*)(RCC_BASE + 0x30))

#define GPIOA_MODER     (*(volatile uint32_t*)(GPIOA_BASE + 0x00))
#define GPIOA_ODR       (*(volatile uint32_t*)(GPIOA_BASE + 0x14))

void delay(void)
{
    for(uint32_t i = 0; i < 500000; i++);
}

int main(void)
{
    RCC_AHB1ENR |= (1 << 0);

    GPIOA_MODER &= ~(3 << (5 * 2));
    GPIOA_MODER |=  (1 << (5 * 2));

    while(1)
    {
        GPIOA_ODR |= (1 << 5);

        delay();
        
        GPIOA_ODR &= ~(1 << 5);

        delay();
    }
}