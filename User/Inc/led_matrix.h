/**
 * @file    led_matrix.h
 * @brief   LED matrix driver interface for WS2812-based RGB LED panels.
 *
 * This module provides a high-level API for controlling a 2D RGB LED matrix.
 * Features:
 *   - Set individual pixel colors
 *   - Fill entire matrix with a single color
 *   - Draw lines
 *   - Clear and update the matrix
 *   - Query current matrix dimensions
 *
 * The module internally manages a buffer that is sent to the WS2812 LED strip.
 */


#ifndef LED_MATRIX_H
#define LED_MATRIX_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>


/* Maximum dimensions supported by the driver */
#define MATRIX_MAX_H 32
#define MATRIX_MAX_W 32


/**
 * @struct RgbColor
 * @brief Represents an RGB color for a single LED.
 *
 * Values range from 0 (off) to 255 (full brightness).
 */
typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} RgbColor;



/**
 * @brief Initialize the LED matrix with specified dimensions.
 * @param height Number of rows
 * @param width  Number of columns
 * @return true if initialization succeeded, false if dimensions exceed maximum
 *
 * This function also clears the internal buffer.
 */
bool Led_Matrix_Init(size_t height, size_t width);


/**
 * @brief Set the color of a single pixel.
 * @param x Column index (0-based)
 * @param y Row index (0-based)
 * @param color RGB color to set
 *
 * Pixels outside the matrix dimensions are ignored.
 * Handles zig-zag wiring of LED strips (even/odd row inversion).
 */
void Led_Matrix_Set_Pixel(size_t x, size_t y, RgbColor color);


/**
 * @brief Fill the entire matrix with a single color.
 * @param color RGB color to fill
 */
void Led_Matrix_Color_Fill(RgbColor color);


/**
 * @brief Draw a line between two points using Bresenham's algorithm.
 * @param x0 Starting column
 * @param y0 Starting row
 * @param x1 Ending column
 * @param y1 Ending row
 * @param color RGB color of the line
 */
void Led_Matrix_Set_Line(size_t x0, size_t y0, size_t x1, size_t y1, RgbColor color);


/**
 * @brief Clear the LED matrix (set all pixels to black).
 */
void Led_Matrix_Clear(void);


/**
 * @brief Send the current buffer to the WS2812 LED strip.
 *
 * If the WS2812 driver is busy with a previous update, this function returns immediately.
 */
void Led_Matrix_Update(void);

/**
 * @brief Get current width of the matrix.
 * @return Width in pixels
 */
size_t Led_Matrix_Get_Width(void);

/**
 * @brief Get current height of the matrix.
 * @return Height in pixels
 */
size_t Led_Matrix_Get_Height(void);

#endif /* LED_MATRIX_H */
