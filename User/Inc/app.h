/**
 * @file    app.h
 * @brief   High-level application interface for LED matrix project.
 *
 * Provides initialization and main loop functions for the application.
 * This module coordinates system initialization, LED matrix, animations,
 * and button input handling.
 */


#ifndef APP_H
#define APP_H


/**
 * @brief Initialize the application.
 *
 * Sets up system peripherals, LED matrix, WS2812 driver, animations,
 * and button input subsystem. Should be called once at startup.
 */
void App_Init(void);


/**
 * @brief Main application loop.
 *
 * Should be called repeatedly in the main program loop. Handles:
 *   - Reading button events
 *   - Switching animations
 *   - Updating current animation frame on LED matrix
 */
void App_Loop(void);


#endif /* APP_H */
