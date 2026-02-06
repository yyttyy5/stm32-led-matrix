/**
 * @file    system_init.c
 * @brief   STM32F4 system initialization implementation.
 *
 * Handles clock setup, GPIO, DMA, and TIM3 initialization for PWM.
 * Provides an error LED output to indicate initialization failures.
 *
 * Features:
 *   - Configures PLL and bus clocks
 *   - Enables GPIO ports
 *   - Sets up DMA controller
 *   - Initializes TIM3 for PWM (used by WS2812 driver)
 *   - Provides a system timer handle for other modules
 */


#include "system_init.h"


/* Forward declaration for HAL post-initialization function */
void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* TIM3 handle for system-wide use */
static TIM_HandleTypeDef htim3;

/* DMA handle for TIM3 channel (used in hal_msp.c) */
DMA_HandleTypeDef hdma_tim3_ch1_trig;



/**
 * @brief Configure system clocks using HSE and PLL.
 * @return true on success, false otherwise.
 *
 * Sets up:
 *   - Main PLL for 168 MHz system clock
 *   - APB1 at 42 MHz, APB2 at 84 MHz
 *   - Flash latency and voltage scaling
 */
static bool SystemClock_Config(void)
{
	RCC_OscInitTypeDef RCC_OscInitStruct = {0};
	RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    /** Configure the main internal regulator output voltage
    */
    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

    /** Initializes the RCC Oscillators according to the specified parameters
    * in the RCC_OscInitTypeDef structure.
    */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLM = 8;
    RCC_OscInitStruct.PLL.PLLN = 336;
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
    RCC_OscInitStruct.PLL.PLLQ = 4;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        return false;
    }

    /** Initializes the CPU, AHB and APB buses clocks
    */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
    {
    	return false;
    }

    return true;
}


/**
 * @brief Initialize TIM3 for PWM output.
 * @return true on success, false otherwise.
 *
 * Configures TIM3 for standard PWM mode.
 * Calls HAL_TIM_MspPostInit() to complete GPIO setup for PWM pins.
 */
static bool MX_TIM3_Init(void)
{
    TIM_MasterConfigTypeDef sMasterConfig = {0};

    htim3.Instance = TIM3;
    htim3.Init.Prescaler = 0;
    htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim3.Init.Period = 0xFFFF;;
    htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_PWM_Init(&htim3) != HAL_OK)
    {
    	return false;
    }
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
    {
    	return false;
    }

    HAL_TIM_MspPostInit(&htim3);

    return true;
}


/**
 * @brief Initialize DMA controller and NVIC for TIM3 channel.
 */
static void MX_DMA_Init(void)
{
    /* DMA controller clock enable */
    __HAL_RCC_DMA1_CLK_ENABLE();

    /* DMA interrupt init */
    /* DMA1_Stream4_IRQn interrupt configuration */
    HAL_NVIC_SetPriority(DMA1_Stream4_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(DMA1_Stream4_IRQn);
}


/**
 * @brief Enable GPIO clocks for system ports.
 */
static void MX_GPIO_Init(void)
{
    /* GPIO Ports Clock Enable */
    __HAL_RCC_GPIOH_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

}


/**
 * @brief Initialize error LED GPIO for output.
 *
 * Used to indicate system initialization failure.
 */
static void Error_LED_Init(void)
{
    __HAL_RCC_GPIOG_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = ERROR_LED_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(ERROR_LED_PORT, &GPIO_InitStruct);
    HAL_GPIO_WritePin(ERROR_LED_PORT, ERROR_LED_PIN, GPIO_PIN_RESET);
}


/**
 * @brief Return pointer to system TIM3 handle.
 * @return Pointer to TIM3 handle.
 */
TIM_HandleTypeDef* System_Get_Timer_Handle(void)
{
    return &htim3;
}


/**
 * @brief Initialize the STM32 system.
 * @return true if all initialization steps succeed, false otherwise.
 *
 * Performs:
 *   - HAL initialization
 *   - System clock configuration
 *   - GPIO, error LED, DMA, TIM3 initialization
 */
bool System_Init(void)
{
	  if (HAL_Init() != HAL_OK)
		  return false;
	  if (!SystemClock_Config())
		  return false;

	  MX_GPIO_Init();
	  Error_LED_Init();
	  MX_DMA_Init();

	  if (!MX_TIM3_Init())
		  return false;;

	  return true;
}
