/**
 * @file    ws2812.c
 * @brief   WS2812 (NeoPixel) LED driver using STM32 HAL PWM with DMA.
 *
 * Implements timing-critical LED control via PWM and DMA for smooth, non-blocking updates.
 * Supports up to 1024 LEDs and 24-bit color (RGB). Uses a static PWM buffer internally.
 */


#include "ws2812.h"
#include "stm32f4xx_hal.h"

/* ==== WS2812 TIMING CONFIGURATION ==== */
#define WS2812_FREQ               800000      ///< LED data rate (800 kHz)
#define WS2812_BITS_PER_LED       24          ///< Each LED requires 24 bits (RGB)
#define WS2812_RESET_SLOTS        80          ///< Extra PWM slots for reset signal
#define WS2812_MAX_LEDS           1024        ///< Maximum number of LEDs supported


/* Pointer to the timer used for PWM output */
static TIM_HandleTypeDef* htim;


/* ==== INTERNAL DATA ==== */
static uint16_t pwm_buffer[WS2812_MAX_LEDS * WS2812_BITS_PER_LED + WS2812_RESET_SLOTS]; ///< DMA PWM buffer
static uint32_t ws2812_0_duty;  ///< PWM duty cycle for logic 0
static uint32_t ws2812_1_duty;  ///< PWM duty cycle for logic 1
static volatile bool dma_busy = false;  ///< Indicates if DMA transfer is in progress

/**
 * @brief Prepare PWM buffer from RGB data for DMA transmission.
 * @param rgb Pointer to array of RGB bytes (R,G,B per LED).
 * @param led_cnt Number of LEDs to process.
 *
 * Converts RGB data into a sequence of PWM duty cycles according to WS2812 protocol.
 */
static void Ws2812_Prepare_Buffer(uint8_t *rgb, uint16_t led_cnt)
{
	if (led_cnt > WS2812_MAX_LEDS)
	    led_cnt = WS2812_MAX_LEDS;

    uint32_t idx = 0;

    for (uint16_t led = 0; led < led_cnt; led++)
    {
    	uint8_t g = rgb[led*3 + 1];
    	uint8_t r = rgb[led*3 + 0];
    	uint8_t b = rgb[led*3 + 2];

        for (int8_t i = 7; i >= 0; i--)
            pwm_buffer[idx++] = (g & (1 << i)) ? ws2812_1_duty : ws2812_0_duty;

        for (int8_t i = 7; i >= 0; i--)
            pwm_buffer[idx++] = (r & (1 << i)) ? ws2812_1_duty : ws2812_0_duty;

        for (int8_t i = 7; i >= 0; i--)
            pwm_buffer[idx++] = (b & (1 << i)) ? ws2812_1_duty : ws2812_0_duty;
    }

    for (uint16_t i = 0; i < WS2812_RESET_SLOTS; i++)
        pwm_buffer[idx++] = 0;
}



/**
 * @brief Send RGB data to WS2812 LEDs using DMA.
 * @param rgb Pointer to RGB array (3 bytes per LED).
 * @param led_cnt Number of LEDs to send.
 *
 * Starts a non-blocking DMA transfer. If a transfer is already in progress, the function returns immediately.
 */
void Ws2812_Send(uint8_t *rgb, uint16_t led_cnt)
{
    if (dma_busy || led_cnt > WS2812_MAX_LEDS)
        return;

    Ws2812_Prepare_Buffer(rgb, led_cnt);

    dma_busy = true;

    HAL_TIM_PWM_Start_DMA(
    	htim,
		TIM_CHANNEL_1,
        (uint32_t *)pwm_buffer,
        led_cnt * WS2812_BITS_PER_LED + WS2812_RESET_SLOTS
    );
}



/**
 * @brief Check whether the DMA transfer is still in progress.
 * @return true if DMA transfer is ongoing, false otherwise.
 */
bool Ws2812_Is_Busy(void)
{
    return dma_busy;
}



/**
 * @brief DMA transfer completion callback from HAL.
 * @param htim Pointer to timer handle.
 *
 * Called by HAL after PWM DMA transfer is complete.
 * Stops DMA and clears the busy flag.
 */
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM3)
    {
        HAL_TIM_PWM_Stop_DMA(htim, TIM_CHANNEL_1);
        dma_busy = false;
    }
}



/**
 * @brief Initialize WS2812 driver and configure the timer for PWM.
 * @param ht Pointer to TIM handle configured for PWM output.
 * @return true on success, false on failure.
 *
 * Configures PWM period according to WS2812 frequency and calculates
 * duty cycles for logic 0 and logic 1. Resets DMA state.
 */
bool Ws2812_Init(TIM_HandleTypeDef* ht)
{
    TIM_OC_InitTypeDef sConfigOC = {0};
    uint32_t timer_clk;
    uint32_t period;

    /* Calculate actual timer clock frequency */
    if ((RCC->CFGR & RCC_CFGR_PPRE1) != RCC_CFGR_PPRE1_DIV1)
        timer_clk = HAL_RCC_GetPCLK1Freq() * 2;
    else
        timer_clk = HAL_RCC_GetPCLK1Freq();

    period = (timer_clk / WS2812_FREQ) - 1;

    /* Configure timer */
    __HAL_TIM_DISABLE(ht);
    ht->Init.Period = period;

    HAL_TIM_PWM_Init(ht);

    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = 0;
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;

    HAL_TIM_PWM_ConfigChannel(ht, &sConfigOC, TIM_CHANNEL_1);


	htim = ht;
    dma_busy = false;

    /* Calculate PWM duty cycles for 0 and 1 */
    ws2812_0_duty = period * 33 / 100;   ///< 33% duty cycle for logic 0
    ws2812_1_duty = period * 66 / 100;   ///< 66% duty cycle for logic 1

    return true;
}
