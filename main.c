#include <stdint.h>
#include "tm4c123gh6pm.h"

#define LED_RED     (1U << 1)   // PF1
#define LED_BLUE    (1U << 2)   // PF2
#define LED_MASK    (LED_RED | LED_BLUE)

#define SW2_MASK    (1U << 0)   // PF0 (SW2)

//--------------------------------------------------
// PORTF INITIALIZATION
//--------------------------------------------------
void portf_init(void)
{
    volatile unsigned long delay;
    SYSCTL_RCGC2_R |= 0x20;         // Enable clock for Port F
    delay = SYSCTL_RCGC2_R;         // Delay for clock stabilization

    // Unlock PF0 (SW2)
    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R |= SW2_MASK;
    GPIO_PORTF_LOCK_R = 0;

    // Configure LEDs (PF1, PF2) as output
    GPIO_PORTF_AFSEL_R &= ~LED_MASK;
    GPIO_PORTF_PCTL_R &= ~(0x00000FF0);
    GPIO_PORTF_AMSEL_R &= ~LED_MASK;
    GPIO_PORTF_DIR_R |= LED_MASK;
    GPIO_PORTF_DEN_R |= LED_MASK;

    // Configure SW2 (PF0) as input with pull-up
    GPIO_PORTF_AFSEL_R &= ~SW2_MASK;
    GPIO_PORTF_PCTL_R &= ~(0x0000000F);
    GPIO_PORTF_AMSEL_R &= ~SW2_MASK;
    GPIO_PORTF_DIR_R &= ~SW2_MASK;
    GPIO_PORTF_PUR_R |= SW2_MASK;
    GPIO_PORTF_DEN_R |= SW2_MASK;

    // Configure interrupt for SW2 (falling edge)
    GPIO_PORTF_IS_R &= ~SW2_MASK;   // Edge-sensitive
    GPIO_PORTF_IBE_R &= ~SW2_MASK;  // Not both edges
    GPIO_PORTF_IEV_R &= ~SW2_MASK;  // Falling edge
    GPIO_PORTF_ICR_R = SW2_MASK;    // Clear any prior interrupt
    GPIO_PORTF_IM_R |= SW2_MASK;    // Arm interrupt

    // NVIC configuration for Port F interrupt
    NVIC_PRI7_R = (NVIC_PRI7_R & 0xF0FFFFFF) | (3 << 21); // Priority 3
    NVIC_EN0_R |= (1U << 30);      // Enable IRQ30 (GPIOF)
}

//--------------------------------------------------
// GPIOF Interrupt Handler
//--------------------------------------------------
void GPIOF_Handler(void)
{
    if (GPIO_PORTF_MIS_R & SW2_MASK)  // Check if SW2 triggered
    {
        GPIO_PORTF_DATA_R ^= LED_BLUE; // Toggle BLUE LED
        GPIO_PORTF_ICR_R = SW2_MASK;   // Clear interrupt
    }
}

//--------------------------------------------------
// SysTick Interrupt Handler
//--------------------------------------------------
void SysTickHandler(void)
{
    GPIO_PORTF_DATA_R ^= LED_RED;   // Toggle RED LED
}

//--------------------------------------------------
// MAIN FUNCTION
//--------------------------------------------------
int main(void)
{
    portf_init();

    // Configure SysTick for 0.5s interval (assuming 16 MHz clock)
    NVIC_ST_CURRENT_R = 0;
    NVIC_ST_RELOAD_R = 8000000 - 1;  // 0.5s delay
    NVIC_ST_CTRL_R = 0x07;           // Enable SysTick with interrupt

    while (1)
    {
        // Do nothing, wait for interrupts
    }
}
