/******************************************************************************
 * @file    bsp_led.h
 *
 * @par dependencies
 * - None
 *
 * @author  YDS
 *
 * @brief   Declare the LED operation interface.
 *
 * @par Processing flow
 * 1. Select an LED operation.
 * 2. Call bsp_led_apply after GPIO initialization.
 *
 * @version V0.1 2026-10-31
 *
 * @note    Use 4 spaces for indentation; do not use tabs.
 *          This interface controls the LED configured by CubeMX.
 *
 * _DS
 *****************************************************************************/

#ifndef BSP_LED_H
#define BSP_LED_H

typedef enum
{
    BSP_LED_OPERATION_ON = 0,
    BSP_LED_OPERATION_OFF = 1,
    BSP_LED_OPERATION_TOGGLE = 2,
    BSP_LED_OPERATION_BLINK_THREE_TIMES = 3
} bsp_led_operation_t;

typedef enum
{
    BSP_LED_RESULT_OK = 0,
    BSP_LED_RESULT_INVALID_ARGUMENT = 1
} bsp_led_result_t;

/**
 * @brief Apply an operation to the LED.
 *
 * @param[in] led_operation LED on, off, toggle,or blink command.
 *
 * @return BSP_LED_RESULT_OK if the operation is supported and issued;
 *         BSP_LED_RESULT_INVALID_ARGUMENT for an unsupported operation.
 */
bsp_led_result_t bsp_led_apply(bsp_led_operation_t led_operation);

#endif
