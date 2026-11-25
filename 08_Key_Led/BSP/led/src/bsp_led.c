/******************************************************************************
 * @file    bsp_led.c
 *
 * @par dependencies
 * - bsp_led.h
 * - stdio.h
 * - stdint.h
 * - FreeRTOS.h
 * - task.h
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
#include <stdint.h>
#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"


#define BSP_LED_BLINK_TOGGLE_COUNT 6U      //led翻转次数
#define BSP_LED_BLINK_INTERVAL_MS 300U     //led闪烁间隔时间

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
            printf("led is on at [%lu] ms\r\n",
                (unsigned long)HAL_GetTick());
            return BSP_LED_RESULT_OK;

        case BSP_LED_OPERATION_OFF:
            HAL_GPIO_WritePin(Led_GPIO_Port, Led_Pin, GPIO_PIN_RESET);
            printf("led is off at [%lu] ms\r\n",
                (unsigned long)HAL_GetTick());
            return BSP_LED_RESULT_OK;

        case BSP_LED_OPERATION_TOGGLE:
            HAL_GPIO_TogglePin(Led_GPIO_Port, Led_Pin);
            printf("led has changed at [%lu] ms\r\n",
                (unsigned long)HAL_GetTick());
            return BSP_LED_RESULT_OK;

        case BSP_LED_OPERATION_BLINK_THREE_TIMES:
            printf("led start blink at [%lu] ms\r\n",
                (unsigned long)HAL_GetTick());
            for (uint32_t i = 0U; i < BSP_LED_BLINK_TOGGLE_COUNT; i++)
            {
                HAL_GPIO_TogglePin(Led_GPIO_Port, Led_Pin);
                vTaskDelay(pdMS_TO_TICKS(BSP_LED_BLINK_INTERVAL_MS));
            }
            return BSP_LED_RESULT_OK;

        default:
            return BSP_LED_RESULT_INVALID_ARGUMENT;
    }
}
