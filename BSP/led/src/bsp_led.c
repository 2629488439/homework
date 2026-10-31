/******************************************************************************
 * @file    bsp_led.c
 *
 * @par dependencies
 * - bsp_led.h
 * - stdio.h
 * - main.h
 *
 * @author  YDS
 *
 * @brief   Apply LED commands to the configured GPIO.
 *
 * @par Processing flow
 * 1. Check the requested LED operation.
 * 2. Apply the corresponding GPIO operation.
 * 3. Return the operation result.
 *
 * @version V0.1 2026-10-31
 *
 * @note    Use 4 spaces for indentation; do not use tabs.
 *          The LED is active high. Initialize GPIO before calling.
 *
 * _DS
 *****************************************************************************/

#include "bsp_led.h"
#include <stdio.h>
#include "main.h"

/**
 * @brief Apply a supported LED operation to the GPIO.
 */
bsp_led_result_t bsp_led_apply(bsp_led_operation_t led_operation)
{
    /* 本板 LED 高电平亮；翻转操作改变 GPIO 输出电平。 */
    switch (led_operation)
    {
        case BSP_LED_OPERATION_ON:
            HAL_GPIO_WritePin(Led_GPIO_Port, Led_Pin, GPIO_PIN_SET);
            printf("led is on\r\n");
            return BSP_LED_RESULT_OK;

        case BSP_LED_OPERATION_OFF:
            HAL_GPIO_WritePin(Led_GPIO_Port, Led_Pin, GPIO_PIN_RESET);
            printf("led is off\r\n");
            return BSP_LED_RESULT_OK;

        case BSP_LED_OPERATION_TOGGLE:
            HAL_GPIO_TogglePin(Led_GPIO_Port, Led_Pin);
            printf("led has changed\r\n");
            return BSP_LED_RESULT_OK;

        default:
            return BSP_LED_RESULT_INVALID_ARGUMENT;
    }
}
