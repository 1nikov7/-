#ifndef INIT_H
#define INIT_H

#ifndef STM32F429xx
#define STM32F429xx
#endif

#include "../../CMSIS/Devices/stm32f4xx.h"
#include "../../CMSIS/Devices/stm32f429xx.h"
#include <stdbool.h>

/* Страховка для совместимости имён битов между разными версиями CMSIS */
#ifndef GPIO_MODER_MODE15_Msk
#define GPIO_MODER_MODE15_Msk      (0x3UL << (15U * 2U))
#endif
#ifndef GPIO_MODER_MODE15_0
#define GPIO_MODER_MODE15_0      (0x1UL << (15U * 2U))
#endif

#ifndef GPIO_MODER_MODE12_Msk
#define GPIO_MODER_MODE12_Msk      (0x3UL << (12U * 2U))
#endif
#ifndef GPIO_MODER_MODE12_0
#define GPIO_MODER_MODE12_0      (0x1UL << (12U * 2U))
#endif

#ifndef GPIO_MODER_MODE13_Msk
#define GPIO_MODER_MODE13_Msk      (0x3UL << (13U * 2U))
#endif
#ifndef GPIO_MODER_MODE13_0
#define GPIO_MODER_MODE13_0      (0x1UL << (13U * 2U))
#endif

#ifndef GPIO_OTYPER_OT15
#define GPIO_OTYPER_OT15           (0x1UL << 15U)
#endif
#ifndef GPIO_OTYPER_OT14
#define GPIO_OTYPER_OT14           (0x1UL << 14U)
#endif
#ifndef GPIO_OTYPER_OT13
#define GPIO_OTYPER_OT13           (0x1UL << 13U)
#endif
#ifndef GPIO_OTYPER_OT12
#define GPIO_OTYPER_OT12           (0x1UL << 12U)
#endif

#ifndef GPIO_OSPEEDER_OSPEEDR15_Msk
#define GPIO_OSPEEDER_OSPEEDR15_Msk (0x3UL << (15U * 2U))
#endif
#ifndef GPIO_OSPEEDER_OSPEEDR15_0
#define GPIO_OSPEEDER_OSPEEDR15_0 (0x1UL << (15U * 2U))
#endif

#ifndef GPIO_OSPEEDER_OSPEEDR12_Msk
#define GPIO_OSPEEDER_OSPEEDR12_Msk (0x3UL << (12U * 2U))
#endif
#ifndef GPIO_OSPEEDER_OSPEEDR12_0
#define GPIO_OSPEEDER_OSPEEDR12_0 (0x1UL << (12U * 2U))
#endif

#ifndef GPIO_OSPEEDER_OSPEEDR13_Msk
#define GPIO_OSPEEDER_OSPEEDR13_Msk (0x3UL << (13U * 2U))
#endif
#ifndef GPIO_OSPEEDER_OSPEEDR13_0
#define GPIO_OSPEEDER_OSPEEDR13_0 (0x1UL << (13U * 2U))
#endif

#ifndef GPIO_PUPDR_PUPDR15_Msk
#define GPIO_PUPDR_PUPDR15_Msk     (0x3UL << (15U * 2U))
#endif
#ifndef GPIO_PUPDR_PUPDR12_Msk
#define GPIO_PUPDR_PUPDR12_Msk     (0x3UL << (12U * 2U))
#endif
#ifndef GPIO_PUPDR_PUPDR13_Msk
#define GPIO_PUPDR_PUPDR13_Msk     (0x3UL << (13U * 2U))
#endif

#ifndef GPIO_IDR_ID14
#define GPIO_IDR_ID14              (0x1UL << 14U)
#endif

#ifndef GPIO_BSRR_BS15
#define GPIO_BSRR_BS15             (0x1UL << 15U)
#endif
#ifndef GPIO_BSRR_BR15
#define GPIO_BSRR_BR15             (0x1UL << (15U + 16U))
#endif

#ifndef GPIO_BSRR_BS13
#define GPIO_BSRR_BS13             (0x1UL << 13U)
#endif
#ifndef GPIO_BSRR_BR13
#define GPIO_BSRR_BR13             (0x1UL << (13U + 16U))
#endif

#ifndef GPIO_BSRR_BS12
#define GPIO_BSRR_BS12             (0x1UL << 12U)
#endif
#ifndef GPIO_BSRR_BR12
#define GPIO_BSRR_BR12             (0x1UL << (12U + 16U))
#endif

void GPIO_Ini(void);

#endif