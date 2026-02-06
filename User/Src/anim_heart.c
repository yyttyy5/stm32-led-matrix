/**
 * @file    anim_heart.c
 * @brief   Implementation of the Heart animation for the LED matrix.
 *
 * Displays a beating heart using two frame sizes to simulate a pulse.
 * Supports configurable fill and outline colors, frame delays, and
 * automatic centering on the LED matrix.
 */


#include "animations.h"
#include "stdbool.h"
#include "led_matrix.h"
#include "stm32f4xx_hal.h"


/* ===== CONFIGURATION ===== */

#define HEART_H         16   /**< Heart frame height in pixels */
#define HEART_W         16   /**< Heart frame width in pixels */


/**
 * @brief Single frame of a heart animation.
 *
 * Contains a pointer to a 16x16 pixel map and a delay in milliseconds
 * for how long this frame is displayed.
 */
typedef struct
{
    const uint8_t (*map)[HEART_W]; /**< Pointer to 16x16 pixel map */
    uint16_t delay;                /**< Frame display duration in milliseconds */
} HeartFrame;


/* ===== INTERNAL STATE ===== */

/* Height and Width of the LED matrix */
static size_t matrix_h;
static size_t matrix_w;

/* Current animation frame index */
static uint8_t current_frame = 0;
/* Current frame delay in milliseconds */
static uint16_t current_delay = 0;

/* Color for filled heart pixels (red) */
RgbColor fill_heart_color = { 25, 0, 0 };
/* Color for heart outline pixels and shine */
RgbColor outline_heart_color = { 5, 5, 5 };


/* ===== HEART FRAMES ===== */

/** Small heart (idle frame) */
static const uint8_t heart_small[HEART_H][HEART_W] = {
	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
	{0,0,0,0,1,1,0,0,0,0,1,1,0,0,0,0},
	{0,0,0,1,1,1,1,0,0,1,1,1,1,0,0,0},
	{0,0,1,1,2,2,1,1,1,1,1,1,1,1,0,0},
	{0,0,1,1,2,1,1,1,1,1,1,1,1,1,0,0},
	{0,0,1,1,2,1,1,1,1,1,1,1,1,1,0,0},
	{0,0,1,1,1,1,1,1,1,1,1,1,1,1,0,0},
	{0,0,0,1,1,1,1,1,1,1,1,1,1,0,0,0},
	{0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0},
	{0,0,0,0,0,1,1,1,1,1,1,0,0,0,0,0},
	{0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0},
	{0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0},
	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
};

/** Large heart (pulse frame) */
static const uint8_t heart_large[HEART_H][HEART_W] = {
	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
	{0,0,0,0,1,1,0,0,0,0,1,1,0,0,0,0},
	{0,0,0,1,1,1,1,0,0,1,1,1,1,0,0,0},
	{0,0,1,1,2,1,1,1,1,1,1,1,1,1,0,0},
	{0,1,1,2,2,2,1,1,1,1,1,1,1,1,1,0},
	{0,1,1,2,2,1,1,1,1,1,1,1,1,1,1,0},
	{0,1,1,2,2,1,1,1,1,1,1,1,1,1,1,0},
	{0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0},
	{0,0,1,1,1,1,1,1,1,1,1,1,1,1,0,0},
	{0,0,0,1,1,1,1,1,1,1,1,1,1,0,0,0},
	{0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0},
	{0,0,0,0,0,1,1,1,1,1,1,0,0,0,0,0},
	{0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0},
	{0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0},
	{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
};

/** Sequence of heart frames to create a double-beat effect */
static const HeartFrame heart_frames[] = {
    {heart_small, 700},
    {heart_large, 200},
    {heart_small, 100},
    {heart_large, 200},
};

/* Total number of frames */
#define NUM_FRAMES (sizeof(heart_frames)/sizeof(heart_frames[0]))



/**
 * @brief Check if a pixel is part of the heart outline.
 *
 * A pixel is considered outline if it is non-zero and has
 * at least one adjacent zero pixel.
 *
 * @param map  Heart frame map
 * @param x    X-coordinate of pixel
 * @param y    Y-coordinate of pixel
 * @return true  Pixel is on outline
 * @return false Pixel is not outline
 */
static bool Heart_Is_Outline(const uint8_t map[HEART_H][HEART_W], int x, int y)
{
    if (!map[y][x]) return false;

    if (x>0 && !map[y][x-1]) return true;
    if (x<HEART_W-1 && !map[y][x+1]) return true;
    if (y>0 && !map[y-1][x]) return true;
    if (y<HEART_H-1 && !map[y+1][x]) return true;

    return false;
}


/**
 * @brief Initialize the heart animation.
 *
 * Stores LED matrix dimensions for centering the heart.
 *
 * @param height LED matrix height
 * @param width  LED matrix width
 */
void Anim_Heart_Init(size_t height, size_t width)
{
	matrix_h = height;
	matrix_w = width;
}


/**
 * @brief Update and render the heart animation frame.
 *
 * Handles timing, selects the current frame, determines pixel
 * colors for fill and outline, centers the heart on the matrix,
 * and updates the LED matrix. Advances to the next frame automatically.
 */
void Anim_Heart(void)
{
    static uint32_t last = 0;
    uint32_t now = HAL_GetTick();
    RgbColor color;

    if (now - last < current_delay)
        return;

    last = now;

    const HeartFrame *frame = &heart_frames[current_frame];
    current_delay = frame->delay;


    Led_Matrix_Clear();

    // Compute offsets to center the heart on the matrix
    int y_offset = (matrix_h > HEART_H) ? (matrix_h - HEART_H) / 2 : 0;
    int x_offset = (matrix_w > HEART_W) ? (matrix_w - HEART_W) / 2 : 0;

    for (int y=0; y<HEART_H; y++)
    {
        for (int x=0; x<HEART_W; x++)
        {
            if (frame->map[y][HEART_W - 1 - x] == 0)
            {
            	continue;
            }
            else if (frame->map[y][HEART_W - 1 - x] == 1)
            {
				if (Heart_Is_Outline(frame->map, x, y))
					color = outline_heart_color;
				else
					color = fill_heart_color;

				Led_Matrix_Set_Pixel(x, y, color);
            }
            else if (frame->map[y][HEART_W - 1 - x] == 2)
            {
            	color = outline_heart_color;
            	Led_Matrix_Set_Pixel(x + x_offset, y + y_offset, color);
            }
        }
    }

    Led_Matrix_Update();

    // Advance to the next frame
    current_frame = (current_frame + 1) % NUM_FRAMES;
}
