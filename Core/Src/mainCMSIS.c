#include "init.h"

static void pause(void)
{
    for (uint32_t i = 0; i < 1000000UL; i++)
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
        if (READ_BIT(GPIOF->IDR, GPIO_IDR_ID14) != 0U)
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
                SET_BIT(GPIOD->BSRR, GPIO_BSRR_BR15);
                SET_BIT(GPIOF->BSRR, GPIO_BSRR_BR13);
                SET_BIT(GPIOF->BSRR, GPIO_BSRR_BR12);
                if (flag == false)
                {
                    if (READ_BIT(GPIOD->IDR, GPIO_IDR_ID14) != 0U)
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
                SET_BIT(GPIOD->BSRR, GPIO_BSRR_BS15);
                SET_BIT(GPIOF->BSRR, GPIO_BSRR_BR13);
                SET_BIT(GPIOF->BSRR, GPIO_BSRR_BR12);
                if (flag == false)
                {
                    if (READ_BIT(GPIOD->IDR, GPIO_IDR_ID14) != 0U)
                    {
                        count++;
                        pause();
                    }
                }
                else
                {
                    if (READ_BIT(GPIOD->IDR, GPIO_IDR_ID14) != 0U)
                    {
                        count--;
                        pause();
                    }
                }
                break;

            case 2:
                SET_BIT(GPIOD->BSRR, GPIO_BSRR_BS15);
                SET_BIT(GPIOF->BSRR, GPIO_BSRR_BR13);
                SET_BIT(GPIOF->BSRR, GPIO_BSRR_BS12);
                if (flag == false)
                {
                    if (READ_BIT(GPIOD->IDR, GPIO_IDR_ID14) != 0U)
                    {
                        count++;
                        pause();
                    }
                }
                else
                {
                    if (READ_BIT(GPIOD->IDR, GPIO_IDR_ID14) != 0U)
                    {
                        count--;
                        pause();
                    }
                }
                break;

            case 3:
                SET_BIT(GPIOD->BSRR, GPIO_BSRR_BS15);
                SET_BIT(GPIOF->BSRR, GPIO_BSRR_BS13);
                SET_BIT(GPIOF->BSRR, GPIO_BSRR_BS12);
                if (flag == false)
                {
                    if (READ_BIT(GPIOD->IDR, GPIO_IDR_ID14) != 0U)
                    {
                        flag = true;
                        pause();
                    }
                }
                else
                {
                    if (READ_BIT(GPIOD->IDR, GPIO_IDR_ID14) != 0U)
                    {
                        count--;
                        pause();
                    }
                }
                break;
        }
    }
}