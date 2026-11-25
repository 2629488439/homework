/* bsp_key.c：读取开发板按键状态 _DS */
#include "bsp_key_irq.h"
#include "main.h"


/* 单次读取按键电平，并转换成按下或释放状态。 */
bsp_key_result_t bsp_key_read(bsp_key_state_t *p_state)
{
    GPIO_PinState key_pin_level;

    if (NULL == p_state)
    {
        return BSP_KEY_RESULT_INVALID_ARGUMENT;
    }

    /* 按键引脚使用上拉输入，低电平表示按下。 */
    key_pin_level = HAL_GPIO_ReadPin(Key_GPIO_Port, Key_Pin);

    if (GPIO_PIN_RESET == key_pin_level)
    {
        /* 通过输出指针把读取结果写回调用者。 */
        *p_state = BSP_KEY_STATE_PRESSED;
    }
    else
    {
        *p_state = BSP_KEY_STATE_RELEASED;
    }

    return BSP_KEY_RESULT_OK;
}
