/**
 * @file    buttons.c
 * @brief   Button input driver implementation with software debouncing.
 *
 * This module handles GPIO configuration, EXTI interrupts, and
 * software debouncing for buttons on STM32 MCUs.
 * Button events are latched and must be cleared by reading.
 */


#include "buttons.h"
#include "stm32f4xx_hal.h"


/* Button debounce time (milliseconds) */
#define DEBOUNCE_MS                      200

/* Button GPIO configuration */
#define BUTTON_ANIMATION_SWITCH_PIN            GPIO_PIN_0
#define BUTTON_ANIMATION_SWITCH_PORT           GPIOA

/* Latched button events (set in EXTI ISR, cleared on read) */
static volatile uint8_t button_events[BUTTON_COUNT];

/* Timestamp of last valid button event (for debouncing) */
static uint32_t last_tick[BUTTON_COUNT];


/**
 * @brief Initialize button subsystem.
 *
 * Configures GPIO pins and EXTI interrupts for all buttons.
 * Must be called once during system initialization.
 */
void Buttons_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // Enable clocks for GPIO ports and SYSCFG (EXTI)
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_SYSCFG_CLK_ENABLE();

    /* ===== BUTTON_SET_BASE_PRESSURE : PA0 ===== */
    GPIO_InitStruct.Pin  = BUTTON_ANIMATION_SWITCH_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(BUTTON_ANIMATION_SWITCH_PORT, &GPIO_InitStruct);

    // Configure NVIC for EXTI0 interrupt
    HAL_NVIC_SetPriority(EXTI0_IRQn, 2, 0);
    HAL_NVIC_EnableIRQ(EXTI0_IRQn);
}

/**
 * @brief Check and clear button event.
 *
 * Returns true if a button press event occurred
 * since the last call for the specified button.
 *
 * @param id Button identifier
 *
 * @retval true   Button event detected
 * @retval false  No button event or invalid ID
 */
bool Buttons_GetEvent(ButtonId id)
{
    if (id >= BUTTON_COUNT)
        return false;

    if (button_events[id])
    {
        button_events[id] = 0;
        return true;
    }
    return false;
}

/**
 * @brief GPIO EXTI interrupt callback.
 *
 * This function is called from HAL EXTI ISR context.
 * Performs software debouncing and latches button events.
 *
 * @param GPIO_Pin GPIO pin that triggered the interrupt
 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    uint32_t now = HAL_GetTick();

    if (GPIO_Pin == BUTTON_ANIMATION_SWITCH_PIN)
    {
        if (now - last_tick[BUTTON_ANIMATION_SWITCH] > DEBOUNCE_MS)
        {
            last_tick[BUTTON_ANIMATION_SWITCH] = now;
            button_events[BUTTON_ANIMATION_SWITCH] = 1;
        }
    }
}
