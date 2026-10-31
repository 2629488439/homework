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
#include "bsp_key.h"
#include "bsp_led.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef enum
{
    APP_KEY_EVENT_PRESS = 1
} key_event_t;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define APP_KEY_QUEUE_LENGTH 10U
#define APP_KEY_SCAN_PERIOD_MS 10U
#define APP_LED_QUEUE_LENGTH 10U
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
/* 两条队列分别传递按键事件和 LED 命令。 _DS */
static QueueHandle_t g_key_event_queue = NULL;
static QueueHandle_t g_led_command_queue = NULL;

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
g_key_event_queue = xQueueCreate(
    APP_KEY_QUEUE_LENGTH,
    sizeof(key_event_t));

if (NULL == g_key_event_queue )
  {
    printf("key_queue created failed \r\n");
    Error_Handler();
  } 
  else
  {
    printf("key_queue created successfully \r\n");
  }

g_led_command_queue = xQueueCreate(
    APP_LED_QUEUE_LENGTH,
    sizeof(bsp_led_operation_t));

if (NULL == g_led_command_queue)
  {
    printf("led_queue created failed \r\n");
    Error_Handler();
  }
  else
  {
    printf("led_queue created successfully \r\n");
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
    printf("defaultTask created failed \r\n");
    Error_Handler();
}

if (NULL == Key_TaskHandle)
{
    printf("Key_Task created failed \r\n");
    Error_Handler();
}

if (NULL == Led_TaskHandle)
{
  printf("Led_Task created failed \r\n");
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
key_event_t received_event = APP_KEY_EVENT_PRESS;

(void)argument;

for (;;)
{
    /* 队列为空时阻塞；接收成功后写入 received_event。 */
    if (pdTRUE != xQueueReceive(g_key_event_queue,&received_event,portMAX_DELAY))
    {
        Error_Handler();
    }

    if (APP_KEY_EVENT_PRESS == received_event)
    {
        const bsp_led_operation_t led_command = BSP_LED_OPERATION_TOGGLE;

        /* 检查 printf 的返回值；串口发送结果未由重定向反馈。 */
        if (printf("Key pressed\r\n") < 0)
        {
            Error_Handler();
        }

        /* 复制 LED 命令到队尾；发送成功只代表命令已入队。 */
        if (pdTRUE != xQueueSendToBack(g_led_command_queue,&led_command,portMAX_DELAY))
        {
            printf("led send failed \r\n");
            Error_Handler();
        }
    }
    else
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
  /* 初始稳定状态和上次采样状态均设为释放。 */
bsp_key_result_t read_result = BSP_KEY_RESULT_OK;
/* stable_state 保存已确认状态；previous_state 保存上次采样。 */
bsp_key_state_t stable_state = BSP_KEY_STATE_RELEASED;
bsp_key_state_t previous_state = BSP_KEY_STATE_RELEASED;
bsp_key_state_t current_state = BSP_KEY_STATE_RELEASED;
const key_event_t press_event = APP_KEY_EVENT_PRESS;

(void)argument;

for (;;)
{
    /* 函数通过地址写入本次状态，返回值表示调用结果。 */
    read_result = bsp_key_read(&current_state);

    if (BSP_KEY_RESULT_OK != read_result)
    {
         printf("key invalue \r\n");
         Error_Handler();
    }

    /* 两次采样相同，且不同于已确认状态时，才更新状态。 */
    /* 采样间有延时，但不能证明期间电平始终稳定。 */
    if ((current_state == previous_state) &&
        (current_state != stable_state))
    {
        stable_state = current_state;              //更新按键稳定状态

        if (BSP_KEY_STATE_PRESSED == stable_state)
        {
            /* 按下时复制事件到队尾；队列满时等待空位。 */
            if (pdPASS == xQueueSendToBack(g_key_event_queue,&press_event,portMAX_DELAY))
            {
                printf("send successfully\r\n");
            }else
            {
              printf("send failed\r\n");
            }
            
        }
    }

    /* 保存本次采样，供下一次比较。 */
    previous_state = current_state;

    vTaskDelay(pdMS_TO_TICKS(APP_KEY_SCAN_PERIOD_MS));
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
bsp_led_operation_t led_command = BSP_LED_OPERATION_OFF;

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

/* USER CODE END Application */

