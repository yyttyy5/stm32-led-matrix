# STM32 WS2812 LED Matrix Animations

Modular LED matrix animation system based on **STM32F4**.
The project drives a WS2812 (NeoPixel) LED matrix using a hardware timer,
PWM and DMA, and implements several real-time animations with button control.

## Features
- STM32F4 MCU (HAL)
- WS2812 / NeoPixel LEDs (TIM + PWM + DMA)
- Non-blocking LED data transmission
- Configurable LED matrix size
- Multiple animations:
  - Heart
  - Rain
  - Fire
- Button-based animation switching (EXTI + debounce)
- Centralized system initialization
- Clean, modular and scalable architecture

## Architecture

App layer:
- app
- animations

Service layer:
- led_matrix

Driver layer:
- ws2812
- buttons

Hardware layer:
- system_init

## Hardware
- STM32F4 microcontroller
- WS2812 LED strip or matrix
- GPIO button (EXTI)
- Status / error LED (optional)

## Build
- STM32CubeIDE
- GCC ARM Embedded Toolchain

## Notes
- WS2812 timing is generated using a hardware timer with dynamically calculated period
- PWM duty cycles are adjusted at runtime to match WS2812 protocol requirements
- All animations are time-based and non-blocking
- In `docs/videos` you can find **demo video**
- User-created modules are located in the `/User` directory

