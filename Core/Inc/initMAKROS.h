#ifndef INIT_H
#define INIT_H

#include <stdint.h>
#include <stdbool.h>

/* Адреса регистров */
#define CLOCK_AHB1_ENABLE_REG        (*(uint32_t*)(0x40023800UL + 0x30UL))

#define LED_D15_PORT_MODE_REG        (*(uint32_t*)(0x40020C00UL + 0x00UL))
#define LED_D15_PORT_TYPE_REG        (*(uint32_t*)(0x40020C00UL + 0x04UL))
#define LED_D15_PORT_SPEED_REG       (*(uint32_t*)(0x40020C00UL + 0x08UL))
#define LED_D15_PORT_PULL_REG        (*(uint32_t*)(0x40020C00UL + 0x0CUL))
#define LED_D15_PORT_INPUT_REG       (*(uint32_t*)(0x40020C00UL + 0x10UL))
#define LED_D15_PORT_SET_RESET_REG   (*(uint32_t*)(0x40020C00UL + 0x18UL))

#define LED_F12_F13_PORT_MODE_REG    (*(uint32_t*)(0x40021400UL + 0x00UL))
#define LED_F12_F13_PORT_TYPE_REG    (*(uint32_t*)(0x40021400UL + 0x04UL))
#define LED_F12_F13_PORT_SPEED_REG   (*(uint32_t*)(0x40021400UL + 0x08UL))
#define LED_F12_F13_PORT_PULL_REG    (*(uint32_t*)(0x40021400UL + 0x0CUL))
#define BTN_F14_PORT_INPUT_REG       (*(uint32_t*)(0x40021400UL + 0x10UL))
#define LED_F12_F13_PORT_SET_RST_REG (*(uint32_t*)(0x40021400UL + 0x18UL))

/* Включение тактирования портов D, E, F */
#define ENABLE_PORTS_DEF_CLOCK       0x38UL

/* Настройки светодиода на PD15 */
#define LED_D15_MODE_MASK            0xC0000000UL
#define LED_D15_OUTPUT_MODE          0x40000000UL
#define LED_D15_TYPE_MASK            0xC000UL
#define LED_D15_PUSH_PULL_MODE       0x4000UL
#define LED_D15_SPEED_MASK           0xC0000000UL
#define LED_D15_MEDIUM_SPEED         0x40000000UL
#define LED_D15_PULL_MASK            0xC0000000UL
#define BTN_D14_PIN_MASK             0x4000UL
#define LED_D15_TURN_ON              0x00008000UL
#define LED_D15_TURN_OFF             0x80000000UL

/* Настройки светодиодов на PF12, PF13 и кнопки на PF14 */
#define LED_F12_F13_MODE_MASK        0x0F000000UL
#define LED_F12_F13_OUTPUT_MODE      0x05000000UL
#define LED_F12_F13_TYPE_MASK        0x3000UL
#define LED_F12_F13_SPEED_MASK       0x0F000000UL
#define LED_F12_F13_MEDIUM_SPEED     0x05000000UL
#define LED_F12_F13_PULL_MASK        0x0F000000UL
#define BTN_F14_PIN_MASK             0x4000UL

#define LED_F13_TURN_ON              0x00002000UL
#define LED_F13_TURN_OFF             0x20000000UL
#define LED_F12_TURN_ON              0x00001000UL
#define LED_F12_TURN_OFF             0x10000000UL

/* Длительность программной задержки */
#define DEBOUNCE_DELAY_CYCLES        1000000UL

/* Макросы операций над битами */
#define SET_BITS(REG, MASK)          ((REG) |= (MASK))
#define CLEAR_BITS(REG, MASK)        ((REG) &= ~(MASK))
#define IS_BIT_SET(REG, MASK)        (((REG) & (MASK)) != 0U)

void GPIO_Ini(void);

#endif