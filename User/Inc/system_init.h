/**
 * @file    system_init.h
 * @brief   System initialization module for STM32F4.
 *
 * This module provides functions for initializing the STM32 system,
 * including clock setup, GPIO, DMA, and timer for PWM use.
 * Also defines a simple error LED interface for initialization failures.
 *
 * Usage:
 *   1. Call System_Init() once at startup to initialize the hardware.
 *   2. Use System_Get_Timer_Handle() to retrieve the TIM handle for peripherals (e.g., WS2812 driver).
 */


#ifndef SYSTEM_INIT_H
#define SYSTEM_INIT_H

#include "stm32f4xx_hal.h"
#include "stdbool.h"

/* Error LED configuration: indicates system initialization failure */
#define ERROR_LED_PIN           GPIO_PIN_14
#define ERROR_LED_PORT          GPIOG


/**
 * @brief Get pointer to the main system timer handle (TIM3).
 * @return Pointer to TIM_HandleTypeDef used for peripherals.
 *
 * The timer is initialized in System_Init() and can be used for PWM-based drivers.
 */
TIM_HandleTypeDef* System_Get_Timer_Handle(void);


/**
 * @brief Initialize system clocks, GPIOs, DMA, timers, and error LED.
 * @return true on successful initialization, false otherwise.
 *
 * This function must be called once at startup before using other peripherals.
 * It performs the following steps:
 *   - HAL library initialization
 *   - System clock configuration
 *   - GPIO clocks and initialization
 *   - Error LED GPIO setup
 *   - DMA controller initialization
 *   - TIM3 initialization for PWM
 */
bool System_Init(void);

#endif /* SYSTEM_INIT_H */
