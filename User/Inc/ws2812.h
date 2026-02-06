/**
 * @file    ws2812.h
 * @brief   Low-level driver interface for WS2812 (NeoPixel) LEDs using STM32 HAL PWM + DMA.
 *
 * This module provides initialization, data transmission, and status checking
 * for WS2812 LED strips. Designed for use with STM32 timers configured in PWM mode.
 *
 * Usage:
 *   1. Initialize the driver with Ws2812_Init() and provide a TIM handle.
 *   2. Send LED data using Ws2812_Send().
 *   3. Check if a previous transmission is still in progress using Ws2812_Is_Busy().
 *
 * @note    The driver supports up to 1024 LEDs per instance and uses DMA for non-blocking transmission.
 */


#ifndef WS2812_H
#define WS2812_H

#include "stdbool.h"
#include "stm32f4xx_hal.h"


/**
 * @brief Initialize WS2812 driver.
 * @param ht Pointer to TIM handle configured for PWM output.
 * @return true on success, false on failure.
 *
 * This function configures the timer for WS2812 timing and prepares the driver for use.
 */
bool Ws2812_Init(TIM_HandleTypeDef* ht);


/**
 * @brief Send LED color data to the strip.
 * @param rgb_buffer Pointer to array of RGB values (3 bytes per LED, order: R,G,B).
 * @param led_count Number of LEDs to send (max 1024).
 *
 * This function formats the RGB values into a PWM signal using DMA.
 * If a previous transmission is still in progress, the function returns immediately.
 */
void Ws2812_Send(uint8_t *rgb_buffer, uint16_t led_count);


/**
 * @brief Check if a DMA transfer is still in progress.
 * @return true if transmission is in progress, false otherwise.
 *
 * Can be used to avoid sending new data before the previous frame is complete.
 */
bool Ws2812_Is_Busy(void);


#endif /* WS2812_H */
