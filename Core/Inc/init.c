#include "init.h"

oid RCC_Init(void){ 
    /* Предварительная очистка регистров RCC */ 
    MODIFY_REG(RCC->CR, RCC_CR_HSITRIM, 0x80U); 
    CLEAR_REG(RCC->CFGR); 
    while(READ_BIT(RCC->CFGR, RCC_CFGR_SWS) != RESET); 
    CLEAR_BIT(RCC->CR, RCC_CR_PLLON); 
    while (READ_BIT(RCC->CR, RCC_CR_PLLRDY) != RESET); 
    CLEAR_BIT(RCC->CR, RCC_CR_HSEON | RCC_CR_CSSON); 
    while (READ_BIT(RCC->CR, RCC_CR_HSERDY) != RESET); 
    CLEAR_BIT(RCC->CR, RCC_CR_HSEBYP); 
 
    /* Настройка главного регистра RCC */ 
    SET_BIT(RCC->CR, RCC_CR_HSEON); //Запускаем внешний кварцевый резонатор 
    while(READ_BIT(RCC->CR, RCC_CR_HSERDY) == RESET); //Ждём пока он запустится 
    CLEAR_BIT(RCC->CR, RCC_CR_HSEBYP); //Сбросим бит байпаса в 0, если вдруг там что-то лежит 
    SET_BIT(RCC->CR, RCC_CR_CSSON); //Запустим Clock detector 
     
    /* Настройка регистров PLL 
     * Предварительная очистка регистра 
     * В качестве источника тактирования для PLL выбирается HSE 
     * Мы сначала делим входную частоту (HSE) на 4 (получаем 2 МГц), затем умножаем на 180 и снова делим на 2, таким образом получаем 180МГц 
     * Включаем работу PLL */ 
    CLEAR_REG(RCC->PLLCFGR); 
    SET_BIT(RCC->PLLCFGR, RCC_PLLCFGR_PLLSRC_HSE); 
    MODIFY_REG(RCC->PLLCFGR, RCC_PLLCFGR_PLLM, RCC_PLLCFGR_PLLM_2); //Выставляем предделитель входной частоты PLL на 4  
    MODIFY_REG(RCC->PLLCFGR, RCC_PLLCFGR_PLLN_Msk, RCC_PLLCFGR_PLLN_2 | RCC_PLLCFGR_PLLN_4 | 
    RCC_PLLCFGR_PLLN_5 | RCC_PLLCFGR_PLLN_7); 
    CLEAR_BIT(RCC->PLLCFGR, RCC_PLLCFGR_PLLP_Msk); //Настраиваем предделитель получившейся частоты после умножения. Иными словами, получаем итоговую частоту PLL 
    SET_BIT(RCC->CR, RCC_CR_PLLON); //Запустим PLL 
    while(READ_BIT(RCC->CR, RCC_CR_PLLRDY)); //Ждём запуска PLL 
 
    /* Настройка основных конфигураций RCC 
     * В качетсве системных часов выбираем выход PLL 
     * Настраиваем предделители шин AHB и APB 
     * Настраиваем выходы MCO1 и MCO2 для внешней оценки настроенной системы тактирования 
     */ 
    MODIFY_REG(RCC->CFGR, RCC_CFGR_SW, RCC_CFGR_SW_PLL); //Выбираем PLL в качестве System Clock 
    MODIFY_REG(RCC->CFGR, RCC_CFGR_HPRE, RCC_CFGR_HPRE_DIV1); //Предделитель AHB, без делителя 
    MODIFY_REG(RCC->CFGR, RCC_CFGR_PPRE1, RCC_CFGR_PPRE1_DIV4); //Предделитель APВ1, делим на 4 
    MODIFY_REG(RCC->CFGR, RCC_CFGR_PPRE2, RCC_CFGR_PPRE2_DIV2); //Предделитель APВ2, делим на 2 
    MODIFY_REG(RCC->CFGR, RCC_CFGR_MCO2PRE, RCC_CFGR_MCO2PRE_Msk); //Предделитель на выходе 
    MCO2 (PC9) = 5 
    CLEAR_BIT(RCC->CFGR, RCC_CFGR_MCO2); //Настраиваем на выход MCO2 - System clock 
    /* Настройка задержки внутренней памяти 
     * Выставление битов LATENCY регистра FLASH_ACR в позицию 5SW (6 CPU cycles).  
     * Данная настройка необходима при увеличении системной частоты тактирования свыше 20 МГц. Таблица 12 RM0090 */ 
    MODIFY_REG(FLASH->ACR, FLASH_ACR_LATENCY, FLASH_ACR_LATENCY_5WS); 
} 

void GPIO_Ini(void)
{
    /* Включение тактирования портов GPIOD, GPIOE и GPIOF (0x38 = биты 3, 4, 5) */
    SET_BIT(RCC->AHB1ENR, RCC_AHB1ENR_GPIODEN | RCC_AHB1ENR_GPIOEEN | RCC_AHB1ENR_GPIOFEN);

    /* Настройка 15-го пина GPIOD */
    CLEAR_BIT(GPIOD->MODER, GPIO_MODER_MODE15_Msk);
    SET_BIT(GPIOD->MODER, GPIO_MODER_MODE15_0);

    CLEAR_BIT(GPIOD->OTYPER, GPIO_OTYPER_OT15 | GPIO_OTYPER_OT14);
    SET_BIT(GPIOD->OTYPER, GPIO_OTYPER_OT14);

    CLEAR_BIT(GPIOD->OSPEEDR, GPIO_OSPEEDER_OSPEEDR15_Msk);
    SET_BIT(GPIOD->OSPEEDR, GPIO_OSPEEDER_OSPEEDR15_0);

    CLEAR_BIT(GPIOD->PUPDR, GPIO_PUPDR_PUPDR15_Msk);

    /* Настройка 12-го и 13-го пинов GPIOF */
    CLEAR_BIT(GPIOF->MODER, GPIO_MODER_MODE12_Msk | GPIO_MODER_MODE13_Msk);
    SET_BIT(GPIOF->MODER, GPIO_MODER_MODE12_0 | GPIO_MODER_MODE13_0);

    CLEAR_BIT(GPIOF->OTYPER, GPIO_OTYPER_OT12 | GPIO_OTYPER_OT13);

    CLEAR_BIT(GPIOF->OSPEEDR, GPIO_OSPEEDER_OSPEEDR12_Msk | GPIO_OSPEEDER_OSPEEDR13_Msk);
    SET_BIT(GPIOF->OSPEEDR, GPIO_OSPEEDER_OSPEEDR12_0 | GPIO_OSPEEDER_OSPEEDR13_0);

    CLEAR_BIT(GPIOF->PUPDR, GPIO_PUPDR_PUPDR12_Msk | GPIO_PUPDR_PUPDR13_Msk);
    
    SET_BIT(GPIOC->MODER, GPIO_MODER_MODER9_1); //Настраиваем пин на альтернативный режим 
    SET_BIT(GPIOC->OSPEEDR, GPIO_OSPEEDR_OSPEED9_Msk); //Настраиваем пин на максимальную скорость работы 
    MODIFY_REG(GPIOC->AFR[1], GPIO_AFRH_AFSEL9_Msk, 0x0); //Выбираем тип альтернативной функции – Выход MCO2 
}