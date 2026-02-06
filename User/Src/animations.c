/**
 * @file    animations.c
 * @brief   Animation engine implementation for LED matrix.
 *
 * Handles initialization, switching, and updating of multiple animations.
 * Currently supports Heart, Rain, and Fire animations.
 */


#include "animations.h"
#include "led_matrix.h"

/** Currently active animation */
static AnimationId current_anim;

/** LED matrix dimensions used by animations */
static size_t animation_height = 0;
static size_t animation_width = 0;


/**
 * @brief Initialize all animations.
 *
 * Queries LED matrix size and initializes each animation
 * with proper dimensions. Sets default animation to Heart.
 */
void Animations_Init()
{
	animation_height = Led_Matrix_Get_Height();
	animation_width = Led_Matrix_Get_Width();

	Anim_Heart_Init(animation_height, animation_width);
	Anim_Rain_Init(animation_height, animation_width);
	Anim_Fire_Init(animation_height, animation_width);

    current_anim = ANIM_HEART;
}


/**
 * @brief Set the active animation.
 *
 * Clears animation-specific buffers when necessary and
 * resets the LED matrix.
 *
 * @param anim Animation identifier to switch to
 */
void Animations_Set(AnimationId anim)
{
    current_anim = anim;
    if (current_anim == ANIM_RAIN)
    	Anim_Rain_Clear();
    if (current_anim == ANIM_FIRE)
    	Anim_Fire_Clear();
    Led_Matrix_Clear();
}


/**
 * @brief Get the currently active animation.
 *
 * @return AnimationId Currently active animation
 */
AnimationId Animations_Get(void)
{
	return current_anim;
}


/**
 * @brief Update the current animation frame.
 *
 * Calls the corresponding animation update function
 * depending on the currently active animation.
 * Should be called periodically in the main application loop.
 */
void Animations_Update(void)
{
    switch(current_anim)
    {
        case ANIM_HEART:
            Anim_Heart();
            break;
        case ANIM_RAIN:
            Anim_Rain();
            break;
        case ANIM_FIRE:
            Anim_Fire();
            break;
        default:
            break;
    }
}
