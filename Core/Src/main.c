/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main entry point for the LED matrix application.
  *
  * This file initializes the application and enters the main loop.
  * All application logic is handled in the App_* modules.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is provided "AS-IS" unless a LICENSE file is included.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "app.h"

/**
  * @brief  Main program entry point.
  *
  * Initializes the application and enters an infinite loop
  * where the main application logic runs.
  *
  * @retval int This function should never return under normal operation.
  */
int main(void)
{
    App_Init();   /**< Initialize system, LED matrix, animations, buttons */
    while (1)
    {
        App_Loop();   /**< Main application loop: handles animations and input */
    }
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the source file name and line number of an assert failure.
  *
  * This function is called by the HAL assert macros in case of a wrong parameter.
  *
  * @param  file Pointer to the source file name
  * @param  line Line number where the assert failed
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
    /* User can implement logging or error handling here, e.g.:
       printf("Wrong parameter value: file %s on line %lu\r\n", file, line); */
}
#endif /* USE_FULL_ASSERT */
