/**
 * @file    animations.h
 * @brief   Animation engine interface for LED matrix project.
 *
 * Provides initialization, selection, and update of animations.
 * Includes specific animation functions such as Heart, Rain, and Fire.
 */


#ifndef ANIMATIONS_H
#define ANIMATIONS_H

#include <stdint.h>
#include <stddef.h>


/**
 * @brief Supported animation identifiers.
 */
typedef enum
{
    ANIM_HEART = 0,
    ANIM_FIRE,
    ANIM_RAIN,
    ANIM_COUNT
} AnimationId;


/**
 * @brief Initialize all animations.
 *
 * Sets up internal state and initializes each animation
 * according to the LED matrix dimensions.
 */
void Animations_Init();


/**
 * @brief Set the current animation.
 *
 * Clears necessary buffers when switching animations.
 *
 * @param anim Animation identifier to set
 */
void Animations_Set(AnimationId anim);


/**
 * @brief Get the current active animation.
 *
 * @return AnimationId Currently active animation
 */
AnimationId Animations_Get(void);


/**
 * @brief Update the current animation.
 *
 * Should be called periodically in the main loop to advance
 * frames or effects on the LED matrix.
 */
void Animations_Update(void);


/* ===== SPECIFIC ANIMATION INTERFACES ===== */

/* Heart animation */
void Anim_Heart_Init(size_t height, size_t width);
void Anim_Heart(void);

/* Rain animation */
void Anim_Rain_Init(size_t height, size_t width);
void Anim_Rain_Clear(void);
void Anim_Rain(void);

/* Fire animation */
void Anim_Fire_Init(size_t height, size_t width);
void Anim_Fire_Clear(void);
void Anim_Fire(void);

#endif /* ANIMATIONS_H */
