/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "queue.h"
#include "bsp_key_irq.h"
#include "bsp_led.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef enum
{
    APP_KEY_EVENT_SHORT_PRESS = 1,
    APP_KEY_EVENT_LONG_PRESS  = 2,
} app_key_event_t;

typedef struct
{
    bsp_key_state_t sampled_state;    ///中断时读到的按键状态/
    uint32_t edge_ms;                 //中断产生的时间tick
} app_key_edge_t;

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define APP_KEY_QUEUE_LENGTH 10U          //按键队列长度
#define APP_KEY_EDGE_QUEUE_LENGTH 16U     //中断边沿队列长度
#define APP_KEY_LONG_PRESS_MS 1000U       //按键长按阈值

#define APP_LED_QUEUE_LENGTH 10U          //led队列长度
#define APP_KEY_DEBOUNCE_MS 5U           //消抖时间

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
/* 两条队列分别传递按键事件和 LED 命令。 _DS */
static QueueHandle_t g_key_event_queue = NULL;
static QueueHandle_t g_led_command_queue = NULL;

static QueueHandle_t g_p_key_edge_queue = NULL;

/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Key_Task */
osThreadId_t Key_TaskHandle;
const osThreadAttr_t Key_Task_attributes = {
  .name = "Key_Task",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityHigh,
};
/* Definitions for Led_Task */
osThreadId_t Led_TaskHandle;
const osThreadAttr_t Led_Task_attributes = {
  .name = "Led_Task",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityBelowNormal7,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void StartKey_Task(void *argument);
void StartLed_Task(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
/* 调度器启动前创建队列；队列元素按值复制。 */

g_p_key_edge_queue = xQueueCreate(
    APP_KEY_EDGE_QUEUE_LENGTH,
    sizeof(app_key_edge_t));
if (NULL == g_p_key_edge_queue)
{
    printf("key edge queue create failed at [%lu] ms\r\n",
            (unsigned long)HAL_GetTick());
    Error_Handler();
}
 else
  {
    printf("key edge queue created successfully at [%lu] ms\r\n",
        (unsigned long)HAL_GetTick());
  }

g_key_event_queue = xQueueCreate(
    APP_KEY_QUEUE_LENGTH,
    sizeof(app_key_event_t));

if (NULL == g_key_event_queue )
  {
    printf("key_queue created failed at [%lu] ms\r\n",
        (unsigned long)HAL_GetTick());
    Error_Handler();
  } 
  else
  {
    printf("key_queue created successfully at [%lu] ms\r\n",
        (unsigned long)HAL_GetTick());
  }

g_led_command_queue = xQueueCreate(
    APP_LED_QUEUE_LENGTH,
    sizeof(bsp_led_operation_t));

if (NULL == g_led_command_queue)
  {
    printf("led_queue created failed at [%lu] ms\r\n",
        (unsigned long)HAL_GetTick());
    Error_Handler();
  }
  else
  {
    printf("led_queue created successfully at [%lu] ms\r\n",
        (unsigned long)HAL_GetTick());
  }

  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of Key_Task */
  Key_TaskHandle = osThreadNew(StartKey_Task, NULL, &Key_Task_attributes);

  /* creation of Led_Task */
  Led_TaskHandle = osThreadNew(StartLed_Task, NULL, &Led_Task_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
if (NULL == defaultTaskHandle)
{
    printf("defaultTask created failed at [%lu] ms\r\n",
        (unsigned long)HAL_GetTick());
    Error_Handler();
}

if (NULL == Key_TaskHandle)
{
    printf("Key_Task created failed at [%lu] ms\r\n",
        (unsigned long)HAL_GetTick());
    Error_Handler();
}

if (NULL == Led_TaskHandle)
{
  printf("Led_Task created failed at [%lu] ms\r\n",
      (unsigned long)HAL_GetTick());
  Error_Handler();
}

  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
app_key_event_t received_event = APP_KEY_EVENT_SHORT_PRESS;
bsp_led_operation_t led_command = BSP_LED_OPERATION_TOGGLE;

(void)argument;

for (;;)
{
    /* 队列为空时阻塞；接收成功后写入 received_event。 */
    if (pdTRUE != xQueueReceive(g_key_event_queue,&received_event,portMAX_DELAY))
    {
        Error_Handler();
        continue;
    }

    switch (received_event)
    {
        case APP_KEY_EVENT_SHORT_PRESS:
            led_command = BSP_LED_OPERATION_TOGGLE;
            printf("short press command at [%lu] ms\r\n",
                (unsigned long)HAL_GetTick());
            break;

        case APP_KEY_EVENT_LONG_PRESS:
            led_command = BSP_LED_OPERATION_BLINK_THREE_TIMES;
            printf("long press command at [%lu] ms\r\n",
                (unsigned long)HAL_GetTick());
            break;

        default:
            Error_Handler();
            continue;
    }

    if (pdTRUE != xQueueSendToBack(g_led_command_queue, &led_command,
                                   portMAX_DELAY))
    {
        Error_Handler();
    }
}
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_StartKey_Task */
/**
* @brief Function implementing the Key_Task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartKey_Task */
void StartKey_Task(void *argument)
{
  /* USER CODE BEGIN StartKey_Task */
  /* Infinite loop */
const TickType_t debounce_ticks = pdMS_TO_TICKS(APP_KEY_DEBOUNCE_MS);
TickType_t wait_ticks = portMAX_DELAY;

/* 上电时按松手状态开始。候选保存最近一次采样。 */
bsp_key_state_t stable_state = BSP_KEY_STATE_RELEASED;
/* 进入稳定按下后，记录用于配对的采样时刻。 */
uint32_t press_started_ms = 0U;
app_key_edge_t candidate_edge = {
    .sampled_state = BSP_KEY_STATE_RELEASED,
    .edge_ms = 0U,
};
(void)argument;

/* 队列与调度器就绪后，清除挂起标志并启用按键中断。 */
__HAL_GPIO_EXTI_CLEAR_IT(Key_Pin);
HAL_NVIC_ClearPendingIRQ(Key_EXTI_IRQn);
HAL_NVIC_EnableIRQ(Key_EXTI_IRQn);

for (;;)
{
    /* 收到边沿就更新候选，并重新开启限时等待。 */
    if (pdTRUE ==
        xQueueReceive(g_p_key_edge_queue, &candidate_edge, wait_ticks))
    {
        wait_ticks = debounce_ticks;
        continue;
    }

    /* 空闲时用无限等待。接收异常时沿用工程的错误处理。 */
    if (portMAX_DELAY == wait_ticks)
    {
        Error_Handler();
    }


    /* 超时后复读 */
    bsp_key_state_t current_state = stable_state;
    if (BSP_KEY_RESULT_OK != bsp_key_read(&current_state))
    {
        Error_Handler();
    }

    /* 电平不一致时，以这次读数重新确认。 */
    if (current_state != candidate_edge.sampled_state)
    {
        candidate_edge.sampled_state = current_state;
        candidate_edge.edge_ms = HAL_GetTick();
        continue;
    }

    /* 结束本轮消抖。只有稳定状态 ‘发生变化’ 才输出。 */
    wait_ticks = portMAX_DELAY;
    if (stable_state == current_state)
    {
        continue;
    }

    /* 上次是松手，确认的新状态就是按下。 */
    if (BSP_KEY_STATE_RELEASED == stable_state)
    {
        press_started_ms = candidate_edge.edge_ms;
        stable_state = BSP_KEY_STATE_PRESSED;
        continue;
    }

    /* 已确认松手。按两个采样时刻的无符号差计算时长。 */
    const uint32_t held_ms = candidate_edge.edge_ms - press_started_ms;
    const app_key_event_t key_event = (held_ms >= APP_KEY_LONG_PRESS_MS)
                                            ? APP_KEY_EVENT_LONG_PRESS
                                            : APP_KEY_EVENT_SHORT_PRESS;


    /* 将判定结果交给 defaultTask，发送成功后回到等待按下。 */
    if (pdPASS !=
        xQueueSendToBack(g_key_event_queue, &key_event, portMAX_DELAY))
    {
        Error_Handler();
    }

    stable_state = BSP_KEY_STATE_RELEASED;
    printf("PA12 held [%lu] ms\r\n", (unsigned long)held_ms);

}
  /* USER CODE END StartKey_Task */
}

/* USER CODE BEGIN Header_StartLed_Task */
/**
* @brief Function implementing the Led_Task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartLed_Task */
void StartLed_Task(void *argument)
{
  /* USER CODE BEGIN StartLed_Task */
  /* Infinite loop */
bsp_led_operation_t led_command = BSP_LED_OPERATION_TOGGLE;

(void)argument;

for (;;)
{
    /* 队列为空时阻塞；接收成功后覆盖 led_command。 */
    if (pdTRUE != xQueueReceive(g_led_command_queue,&led_command,portMAX_DELAY))
    {
        Error_Handler();
        
    }

    /* LED 任务在此执行命令；返回 OK 不代表物理灯状态已确认。 */
    if (BSP_LED_RESULT_OK != bsp_led_apply(led_command))
    {
        Error_Handler();
    }
}
  /* USER CODE END StartLed_Task */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
/**
 * @brief 在 EXTI 中断上下文中采集 PA12 状态并尝试送入队列。
 * @param gpio_pin HAL 传入的 GPIO 引脚掩码。
 */
void HAL_GPIO_EXTI_Callback(uint16_t gpio_pin)
{
    /* 中断引脚对不上，或者队列还没创建成功，就直接返回 */
    if ((Key_Pin != gpio_pin) || (NULL == g_p_key_edge_queue))
    {
        return;
    }

    bsp_key_state_t sampled_state = BSP_KEY_STATE_RELEASED;
     /* BSP 读取 PA12，并通过输出指针写入 sampled_state。 */
    if (BSP_KEY_RESULT_OK != bsp_key_read(&sampled_state))
    {
        return;
    }

    /* 把采样状态和中断回调时间打包为一条队列消息。 */
    const app_key_edge_t key_edge =
    {
        .sampled_state = sampled_state,
        .edge_ms = HAL_GetTick(),
    };

    /* 发送队列，给StartKey_Task使用 */
    BaseType_t higher_priority_task_woken = pdFALSE;
    if (pdPASS != xQueueSendToBackFromISR(
            g_p_key_edge_queue,
            &key_edge,
            &higher_priority_task_woken))
    {
        return;
    }

    /* 唤醒更高优先级任务时，中断退出后进入PenSV进行任务调度。 */
    portYIELD_FROM_ISR(higher_priority_task_woken);
}
/* USER CODE END Application */

