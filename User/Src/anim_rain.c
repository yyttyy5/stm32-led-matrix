/**
 * @file    anim_rain.c
 * @brief   Implementation of the Rain animation for the LED matrix.
 *
 * Simulates falling raindrops with splash and tail effects.
 * Uses an internal buffer to track raindrop positions and renders
 * them on the LED matrix using colors for drops and splash effects.
 */


#include "animations.h"
#include "led_matrix.h"
#include "stm32f4xx_hal.h"
#include <stdlib.h>

#define RAIN_DELAY       130  /**< Delay between animation frames in milliseconds */

static size_t rain_h;  /**< Matrix height used for rain animation */
static size_t rain_w;  /**< Matrix width used for rain animation */

/** Rain buffer:
 *  0 = empty
 *  1 = falling raindrop
 *  2 = splash particle
 */
static uint8_t rain_buf[MATRIX_MAX_H][MATRIX_MAX_W];



/**
 * @brief Generate a splash at the bottom of a raindrop.
 *
 * @param x X-coordinate of the raindrop
 *
 * Updates the rain_buf to create a splash effect with adjacent pixels.
 */
static void Rain_Splash(int x)
{
    if (x > 0)   rain_buf[rain_h - 2][x-1] = 2;
    rain_buf[rain_h - 1][x] = 2;
    if (x < rain_w - 1)  rain_buf[rain_h - 2][x+1] = 2;
}


/**
 * @brief Shift all raindrops down by one row.
 *
 * Moves each raindrop down, clearing the top row.
 */
static void Rain_Shift_Down(void)
{
    for (int y = rain_h - 1; y > 0; y--)
    {
        for (int x = 0; x < rain_w; x++)
        {
            rain_buf[y][x] = rain_buf[y-1][x];
        }
    }

    for (int x = 0; x < rain_w; x++)
        rain_buf[0][x] = 0;
}


/**
 * @brief Spawn new raindrops randomly at the top row.
 *
 * Each column has a 1 in 20 chance to generate a new drop per frame.
 */
static void Rain_Spawn(void)
{
    for (int x = 0; x < rain_w; x++)
    {
        if ((rand() % 20) == 0)
        {
            rain_buf[0][x] = 1;
        }
    }
}


/**
 * @brief Spawn tail raindrops to elongate falling drops.
 *
 * Creates a trailing effect for raindrops by propagating the top row
 * if the drop in the second row is falling.
 */
static void Rain_tail_Spawn(void)
{
	for (int x = 0; x < rain_w; x++)
	    {
	        if (rain_buf[1][x] == 1 && rain_buf[2][x] != 1)
	        {
	            rain_buf[0][x] = 1;
	        }
	    }
}


/**
 * @brief Draw the current rain buffer to the LED matrix.
 *
 * Renders falling drops in blue and splash particles in grey,
 * then updates the matrix.
 */
static void Rain_Draw(void)
{
    Led_Matrix_Clear();

    for (int y = 0; y < rain_h; y++)
    {
        for (int x = 0; x < rain_w; x++)
        {
            if (rain_buf[y][x] == 1)
                Led_Matrix_Set_Pixel(x, y, (RgbColor){0, 0, 60});
            else if (rain_buf[y][x] == 2)
                Led_Matrix_Set_Pixel(x, y, (RgbColor){30, 30, 30});
        }
    }

    Led_Matrix_Update();
}


/**
 * @brief Initialize the rain animation.
 *
 * Stores matrix dimensions for later use.
 *
 * @param height LED matrix height
 * @param width  LED matrix width
 */
void Anim_Rain_Init(size_t height, size_t width)
{
	rain_h = height;
	rain_w = width;
}


/**
 * @brief Clear the rain buffer.
 *
 * Resets all raindrops and splash particles.
 */
void Anim_Rain_Clear(void)
{
    for (int y=0;y<rain_h;y++)
        for (int x=0;x<rain_w;x++)
        	rain_buf[y][x] = 0;
}


/**
 * @brief Update the rain animation frame.
 *
 * Handles timing, shifting raindrops down, spawning new drops,
 * generating splash effects, and drawing to the LED matrix.
 *
 * Should be called periodically in the main loop.
 */
void Anim_Rain(void)
{
    static uint32_t last = 0;
    uint32_t now = HAL_GetTick();

    if (now - last < RAIN_DELAY)   // control animation speed
        return;

    last = now;

    Rain_Shift_Down();
    Rain_tail_Spawn();

    // Generate splash if drops reach bottom row
    for (int x = 0; x < rain_w; x++)
    {
        if (rain_buf[rain_h - 1][x] == 1)
            Rain_Splash(x);
    }

    Rain_Spawn();
    Rain_Draw();
}

