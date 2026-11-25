/******************************************************************************
 * @file    bsp_key.h
 *
 * @par dependencies
 * - None
 *
 * @author  YDS
 *
 * @brief   Declare the key.
 *
 * @par Processing flow

 *
 * @version V0.1 2026-10-31
 *
 * @note    Use 4 spaces for indentation; do not use tabs.
 *
 * _DS
 *****************************************************************************/

#ifndef BSP_KEY_IRQ_H
#define BSP_KEY_IRQ_H

typedef enum
{
    BSP_KEY_RESULT_OK = 0,
    /*若后面一个枚举值没有写数字,C 语言会在前一个值的基础上加 1*/
    BSP_KEY_RESULT_INVALID_ARGUMENT = 1
} bsp_key_result_t;

typedef enum
{
    BSP_KEY_STATE_PRESSED = 0,
    BSP_KEY_STATE_RELEASED = 1
} bsp_key_state_t;

/*
 * 读取一次按键状态；调用前须完成 GPIO 初始化。
 * p_state：输出参数，指向可写的按键状态变量。
 * 返回 OK 时写入状态；参数为 NULL 时返回错误且不写入。
 */
bsp_key_result_t bsp_key_read(bsp_key_state_t *p_state);

#endif
