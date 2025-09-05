#include <stdint.h>
#include "tm4c123gh6pm.h"

#define ENABLE 0x01

#define RED_LED (1U << 1)
#define BLUE_LED (1U <<2)

#define STCTRL (*((volatile uint32_t *)0xE000E010))
#define STRELOAD (*((volatile uint32_t *)0xE000E014))
#define STRCURRENT (*((volatile uint32_t *)0xE000E018))

#define SW1 (1U << 4) // PF4
#define SW2 (1U << 0) // PF0

int main()
{
    SYSCTL_RCGC2_R |= 0x00000020;        // ENABLE CLOCK TO GPIOF
    GPIO_PORTF_LOCK_R = 0x4C4F434B;      // UNLOCK COMMIT REGISTER
    GPIO_PORTF_CR_R   = 0x1F;            // MAKE PORTF0 CONFIGURABLE
    GPIO_PORTF_DEN_R  = 0x1E;            // SET PORTF PINS 4 PIN
    GPIO_PORTF_DIR_R  = 0x0E;            // SET PORTF4 PIN AS INPUT USER SWITCH PIN
    GPIO_PORTF_PUR_R  = 0x11;            // PORTF4 IS PULLED UP
    GPIO_PORTF_DATA_R = 0x0;
    STRELOAD = 16000000;
    STCTRL |= (1<<2);

    int x;

    while(1)
    {
        STCTRL |= 1;
        x=0;
        while(x==0)
        {
            x= STCTRL & (1<<16);

            if ((GPIO_PORTF_DATA_R & SW1)==0)

            {
                GPIO_PORTF_DATA_R |= BLUE_LED;
            }
            else
            {
                GPIO_PORTF_DATA_R &= ~BLUE_LED;
            }

        }



        GPIO_PORTF_DATA_R ^= RED_LED;
        STCTRL &= ~ENABLE;
        STRCURRENT =0x0;
        STCTRL |= ENABLE;

    }

}


