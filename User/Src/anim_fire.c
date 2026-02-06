/**
 * @file    anim_fire.c
 * @brief   Implementation of the Fire animation for the LED matrix.
 *
 * Simulates a dynamic fire effect using a pixel buffer and a color palette.
 * Fire originates from the bottom rows and propagates upward with decay
 * and random horizontal variation to create a flickering effect.
 */


#include "animations.h"
#include "led_matrix.h"
#include "stm32f4xx_hal.h"
#include <stdlib.h>
#include <stdint.h>

/* ===== CONFIGURATION ===== */
#define FIRE_DELAY 100  /**< Delay between frames in milliseconds */

/* ===== INTERNAL STATE ===== */
static size_t fire_h;  /**< Height of the LED matrix for fire animation */
static size_t fire_w;  /**< Width of the LED matrix for fire animation */

/** Pixel intensity buffer for the fire animation */
static uint8_t fire[MATRIX_MAX_H][MATRIX_MAX_W];



/**
 * @brief Map a fire intensity value to an RGB color.
 *
 * Provides a gradient from dark to bright colors:
 * - 0 = black (no fire)
 * - 1-59 = dark red
 * - 60-119 = red-orange
 * - 120-199 = orange
 * - 200+ = bright yellow-orange
 *
 * @param v Pixel intensity (0-255)
 * @return Corresponding RGB color
 */
static RgbColor Fire_Palette(uint8_t v)
{
    if (v == 0) return (RgbColor){0, 0, 0};
    if (v < 60)  return (RgbColor){v/2, v/32, 0};
    if (v < 120) return (RgbColor){v, v/8, 0};
    if (v < 200) return (RgbColor){v, v/4, 0};
    return (RgbColor){40, 20, 2};
}


/**
 * @brief Initialize fire animation dimensions.
 *
 * Stores the matrix width and height for the fire effect.
 *
 * @param height LED matrix height
 * @param width  LED matrix width
 */
void Anim_Fire_Init(size_t height, size_t width)
{
	fire_h = height;
	fire_w = width;
}


/**
 * @brief Clear the fire pixel buffer.
 *
 * Sets all fire intensity values to zero, effectively turning
 * off all fire pixels on the LED matrix.
 */
void Anim_Fire_Clear(void)
{
    for (int y=0; y<fire_h; y++)
        for (int x=0; x<fire_w; x++)
            fire[y][x] = 0;
}



/**
 * @brief Update and render the fire animation.
 *
 * Creates fire at the bottom rows, propagates it upward with
 * random horizontal offsets and decay, maps intensity to RGB colors,
 * and updates the LED matrix.
 *
 * Uses HAL_GetTick() to manage frame timing based on FIRE_DELAY.
 */
void Anim_Fire(void)
{
	static uint32_t last = 0;
    uint32_t now = HAL_GetTick();

    if (now - last < FIRE_DELAY) return;
    last = now;

    // Fire source: bottom two rows
    for (int x=0; x<fire_w; x++)
    {
        fire[fire_h-1][x] = 180 + rand()%40;  // bright bottom row
        fire[fire_h-2][x] = 58 + rand()%30;
    }

    // Propagate fire upward with decay and random horizontal shift
    for (int y=fire_h-3; y>=0; y--)
    {
        for (int x=0; x<fire_w; x++)
        {
            int src_x = x + (rand()%3 - 1); // -1,0,+1 horizontal variation
            if (src_x < 0) src_x = 0;
            if (src_x >= fire_w) src_x = fire_w-1;

            int decay = rand() % 10 + 5;       // плавное затухание
            int v = fire[y+1][src_x] - decay;
            if (v < 0) v = 0;

            fire[y][x] = v;
        }
    }

    // Render fire pixels to LED matrix
    Led_Matrix_Clear();
    for (int y=0; y<fire_h; y++)
    {
        for (int x=0; x<fire_w; x++)
        {
            if (fire[y][x] > 0)
                Led_Matrix_Set_Pixel(x, y, Fire_Palette(fire[y][x]));
        }
    }

    Led_Matrix_Update();
}
