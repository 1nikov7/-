#include "init.h"

static void pause(void)
{
    for (uint32_t step = 0; step < DEBOUNCE_DELAY_CYCLES; step++)
    {
    }
}

int main(void)
{
    GPIO_Ini();

    uint8_t count = 1;
    bool flag = false;

    while (1)
    {
        if (IS_BIT_SET(BTN_F14_PORT_INPUT_REG, BTN_F14_PIN_MASK))
        {
            if (flag == false)
            {
                flag = true;
                pause();
            }
            else
            {
                flag = false;
                pause();
            }
        }

        switch (count)
        {
            case 0:
                SET_BITS(LED_D15_PORT_SET_RESET_REG, LED_D15_TURN_OFF);
                SET_BITS(LED_F12_F13_PORT_SET_RST_REG, LED_F13_TURN_OFF);
                SET_BITS(LED_F12_F13_PORT_SET_RST_REG, LED_F12_TURN_OFF);
                if (flag == false)
                {
                    if (IS_BIT_SET(LED_D15_PORT_INPUT_REG, BTN_D14_PIN_MASK))
                    {
                        count++;
                        pause();
                    }
                }
                else
                {
                    flag = false;
                }
                break;

            case 1:
                SET_BITS(LED_D15_PORT_SET_RESET_REG, LED_D15_TURN_ON);
                SET_BITS(LED_F12_F13_PORT_SET_RST_REG, LED_F13_TURN_OFF);
                SET_BITS(LED_F12_F13_PORT_SET_RST_REG, LED_F12_TURN_OFF);
                if (flag == false)
                {
                    if (IS_BIT_SET(LED_D15_PORT_INPUT_REG, BTN_D14_PIN_MASK))
                    {
                        count++;
                        pause();
                    }
                }
                else
                {
                    if (IS_BIT_SET(LED_D15_PORT_INPUT_REG, BTN_D14_PIN_MASK))
                    {
                        count--;
                        pause();
                    }
                }
                break;

            case 2:
                SET_BITS(LED_D15_PORT_SET_RESET_REG, LED_D15_TURN_ON);
                SET_BITS(LED_F12_F13_PORT_SET_RST_REG, LED_F13_TURN_OFF);
                SET_BITS(LED_F12_F13_PORT_SET_RST_REG, LED_F12_TURN_ON);
                if (flag == false)
                {
                    if (IS_BIT_SET(LED_D15_PORT_INPUT_REG, BTN_D14_PIN_MASK))
                    {
                        count++;
                        pause();
                    }
                }
                else
                {
                    if (IS_BIT_SET(LED_D15_PORT_INPUT_REG, BTN_D14_PIN_MASK))
                    {
                        count--;
                        pause();
                    }
                }
                break;

            case 3:
                SET_BITS(LED_D15_PORT_SET_RESET_REG, LED_D15_TURN_ON);
                SET_BITS(LED_F12_F13_PORT_SET_RST_REG, LED_F13_TURN_ON);
                SET_BITS(LED_F12_F13_PORT_SET_RST_REG, LED_F12_TURN_ON);
                if (flag == false)
                {
                    if (IS_BIT_SET(LED_D15_PORT_INPUT_REG, BTN_D14_PIN_MASK))
                    {
                        flag = true;
                        pause();
                    }
                }
                else
                {
                    if (IS_BIT_SET(LED_D15_PORT_INPUT_REG, BTN_D14_PIN_MASK))
                    {
                        count--;
                        pause();
                    }
                }
                break;
        }
    }
}