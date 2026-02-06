/**
 * @file    app.c
 * @brief   High-level application logic for LED matrix project.
 *
 * Coordinates initialization and main loop execution.
 * Handles system setup, error handling, button input, animations,
 * and LED matrix updates.
 */


#include "app.h"
#include "system_init.h"
#include "ws2812.h"
#include "led_matrix.h"
#include "animations.h"
#include "buttons.h"


/** LED matrix dimensions */
#define LED_MATRIX_HEIGHT     16
#define LED_MATRIX_WIDTH      16


/**
 * @brief Handle critical system errors.
 *
 * Disables interrupts and enters infinite loop with LED error indication.
 * This function is called when a fatal initialization error occurs.
 */
static void Error_Handler(void)
{
	__disable_irq();

	// LED indication
	while (1) {
	    HAL_GPIO_WritePin(ERROR_LED_PORT, ERROR_LED_PIN, GPIO_PIN_SET);
	}
}


void App_Init(void)
{
    // Initialize system peripherals
	if (!System_Init())
		Error_Handler();

	// Initialize WS2812 LED driver
	if (!Ws2812_Init(System_Get_Timer_Handle()))
		Error_Handler();

	// Initialize LED matrix with configured dimensions
	if (!Led_Matrix_Init(LED_MATRIX_HEIGHT, LED_MATRIX_WIDTH))
		Error_Handler();

	// Initialize button input subsystem
	Buttons_Init();

	// Initialize animation engine
	Animations_Init();
}

void App_Loop(void)
{
	// Handle button press to switch animation
    if (Buttons_GetEvent(BUTTON_ANIMATION_SWITCH))
    {
    	AnimationId a = Animations_Get();
    	a = (a + 1) % ANIM_COUNT;
    	Animations_Set(a);
    }

    // Update current animation frame on the LED matrix
	Animations_Update();
}
