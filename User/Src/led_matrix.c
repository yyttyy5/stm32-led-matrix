/**
 * @file    led_matrix.c
 * @brief   LED matrix driver implementation.
 *
 * This module provides a 2D abstraction over a WS2812 LED strip.
 * It maintains an internal pixel buffer and supports basic drawing operations:
 *   - Individual pixel set
 *   - Full color fill
 *   - Bresenham line drawing
 *   - Clear and update
 *
 * Matrix supports zig-zag wiring: every other row is reversed.
 */


#include "led_matrix.h"
#include "ws2812.h" // Low-level WS2812 driver
#include <stdlib.h>
#include <string.h>

/* Current matrix dimensions */
static size_t matrix_width = 0;
static size_t matrix_height = 0;

/* Pixel buffer storing RGB values for the matrix */
static RgbColor matrix_buffer[MATRIX_MAX_H * MATRIX_MAX_W];



/**
 * @brief Initialize the LED matrix.
 */
bool Led_Matrix_Init(size_t height, size_t width) {
    if (height > MATRIX_MAX_H || width > MATRIX_MAX_W)
        return false;
    matrix_width = width;
    matrix_height = height;

    Led_Matrix_Clear(); // Reset buffer

    return true;
}


/**
 * @brief Set a pixel's color.
 * @note Handles zig-zag wiring by flipping every odd row.
 */
void Led_Matrix_Set_Pixel(size_t x, size_t y, RgbColor color) {
    if (x >= matrix_width || y >= matrix_height) return;
    if (y % 2) // Odd rows are reversed
    	x = (matrix_width - 1) - x;
    matrix_buffer[y * matrix_width + x] = color;
}


/**
 * @brief Fill the entire matrix with a single color.
 */
void Led_Matrix_Color_Fill(RgbColor color) {
	for (uint16_t i = 0; i <  matrix_width * matrix_height; i++)
		matrix_buffer[i] = color;
}


/**
 * @brief Draw a line using Bresenham's algorithm.
 */
void Led_Matrix_Set_Line(size_t x0, size_t y0, size_t x1, size_t y1, RgbColor color)
{
    int dx = abs((int)x1 - (int)x0);
    int dy = abs((int)y1 - (int)y0);

    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;

    int err = dx - dy;

    while (1)
    {
        Led_Matrix_Set_Pixel(x0, y0, color);

        if (x0 == x1 && y0 == y1)
            break;

        int e2 = 2 * err;

        if (e2 > -dy)
        {
            err -= dy;
            x0 += sx;
        }

        if (e2 < dx)
        {
            err += dx;
            y0 += sy;
        }
    }
}


/**
 * @brief Clear the matrix buffer.
 */
void Led_Matrix_Clear(void) {
    memset(matrix_buffer, 0, sizeof(RgbColor) * matrix_width * matrix_height);
}


/**
 * @brief Update the LED strip with the current buffer.
 * @note Does not block if WS2812 DMA transfer is ongoing.
 */
void Led_Matrix_Update(void) {
    if (Ws2812_Is_Busy()) return;

    Ws2812_Send(
        (uint8_t*)matrix_buffer,
        matrix_width * matrix_height
    );
}


/**
 * @brief Return matrix width in pixels.
 */
size_t Led_Matrix_Get_Width(void) {
    return matrix_width;
}


/**
 * @brief Return matrix height in pixels.
 */
size_t Led_Matrix_Get_Height(void) {
    return matrix_height;
}
