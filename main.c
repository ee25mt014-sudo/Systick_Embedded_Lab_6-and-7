#include <stdint.h>
#include "tm4c123gh6pm.h"

#define LED_RED    (1U << 1)
#define LED_BLUE   (1U << 2)
#define LED_GREEN  (1U << 3)
#define LED_MASK   0x0EU
#define LED_MASK_PCTL 0x0000FFF0UL

#define SW1_MASK   0x10U
#define SW2_MASK   0x01U
#define SW_MASK    (SW1_MASK | SW2_MASK)
#define SW_MASK_PCTL 0x000F000FUL

void portf_init(void)
{
    volatile unsigned long delay;
    SYSCTL_RCGC2_R |= 0x20;
    delay = SYSCTL_RCGC2_R;

    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R |= SW2_MASK;
    GPIO_PORTF_LOCK_R = 0;

    GPIO_PORTF_AFSEL_R &= ~LED_MASK;
    GPIO_PORTF_PCTL_R &= ~LED_MASK_PCTL;
    GPIO_PORTF_AMSEL_R &= ~LED_MASK;
    GPIO_PORTF_DIR_R |= LED_MASK;
    GPIO_PORTF_DEN_R |= LED_MASK;

    GPIO_PORTF_AFSEL_R &= ~SW_MASK;
    GPIO_PORTF_PCTL_R &= ~SW_MASK_PCTL;
    GPIO_PORTF_AMSEL_R &= ~SW_MASK;
    GPIO_PORTF_DIR_R &= ~SW_MASK;
    GPIO_PORTF_PUR_R |= SW_MASK;
    GPIO_PORTF_DEN_R |= SW_MASK;

    GPIO_PORTF_IS_R &= ~SW_MASK;
    GPIO_PORTF_IBE_R |= SW_MASK; // both edges
    GPIO_PORTF_ICR_R = SW_MASK;
    GPIO_PORTF_IM_R |= SW_MASK;

    NVIC_PRI7_R = (NVIC_PRI7_R & 0xF0FFFFFF) | (3 << 21);
    NVIC_EN0_R |= (1U << 30);
}

void GPIOF_Handler(void)
{
    if (GPIO_PORTF_MIS_R & SW1_MASK)
    {
        GPIO_PORTF_DATA_R ^= LED_BLUE;
        GPIO_PORTF_ICR_R = SW1_MASK;
    }
    if (GPIO_PORTF_MIS_R & SW2_MASK)
    {
        GPIO_PORTF_DATA_R ^= LED_RED;
        GPIO_PORTF_ICR_R = SW2_MASK;
    }
}

void SysTickHandler(void)
{
    GPIO_PORTF_DATA_R ^= LED_GREEN;
}

int main(void)
{
    portf_init();

    NVIC_ST_CURRENT_R = 0;
    NVIC_ST_RELOAD_R = 8000000 - 1; // 0.5s at 16 MHz
    NVIC_ST_CTRL_R = 0x07;

    while (1);
}
