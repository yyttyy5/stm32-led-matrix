/**
 * @file    buttons.h
 * @brief   Button input driver for STM32 with debouncing and event latching.
 *
 * This module provides an interface for reading button events using
 * GPIO pins with EXTI interrupts. Button presses are latched until
 * read via Buttons_GetEvent().
 *
 * Features:
 *   - Debounced button input
 *   - Event latching (read-once behavior)
 *   - Extensible to multiple buttons
 */


#ifndef BUTTONS_H
#define BUTTONS_H

#include <stdint.h>
#include <stdbool.h>


/**
 * @enum ButtonId
 * @brief Identifiers for buttons in the system.
 */
typedef enum
{
    BUTTON_ANIMATION_SWITCH = 0,  ///< Button to switch LED animations
	BUTTON_COUNT                  ///< Total number of buttons
} ButtonId;


/**
 * @brief Initialize button subsystem.
 *
 * Configures GPIO and EXTI for button inputs.
 * Must be called once during system initialization.
 */
void Buttons_Init(void);


/**
 * @brief Check and clear button event.
 *
 * Returns true if a button press event occurred
 * since the last call for the specified button.
 *
 * @param id Button identifier
 *
 * @retval true   Button event detected
 * @retval false  No button event or invalid button ID
 */
bool Buttons_GetEvent(ButtonId id);


#endif /* BUTTONS_H */
