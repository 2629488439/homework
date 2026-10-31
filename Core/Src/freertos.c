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
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
static QueueHandle_t g_key_event_queue = NULL;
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

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void StartKey_Task(void *argument);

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
g_key_event_queue = xQueueCreate(APP_KEY_QUEUE_LENGTH,sizeof(key_event_t));

if (NULL == g_key_event_queue )
  {
      printf("queue created failed \r\n");
      Error_Handler();
  } 
  else
  {
      printf("queue created successfully \r\n");
  }

  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of Key_Task */
  Key_TaskHandle = osThreadNew(StartKey_Task, NULL, &Key_Task_attributes);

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
    if (pdTRUE != xQueueReceive(g_key_event_queue,&received_event,portMAX_DELAY))  //若没拿到队列内容
    {
        Error_Handler();
    }

    if (APP_KEY_EVENT_PRESS == received_event)
    {
        if (printf("Key pressed\r\n") < 0)       //printf正常情况返回字符数，错误时返回负值
        {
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
  /* 初始化各变量 */
bsp_key_result_t read_result = BSP_KEY_RESULT_OK;
bsp_key_state_t stable_state = BSP_KEY_STATE_RELEASED;
bsp_key_state_t previous_state = BSP_KEY_STATE_RELEASED;
bsp_key_state_t current_state = BSP_KEY_STATE_RELEASED;
const key_event_t press_event = APP_KEY_EVENT_PRESS;

(void)argument;

for (;;)
{
    read_result = bsp_key_read(&current_state);   //每次调用传入目前按键状态

    if (BSP_KEY_RESULT_OK != read_result)
    {
         printf("key invalue \r\n");
         Error_Handler();
    }

    if ((current_state == previous_state) &&       //当前电平与上次一样，也就是消抖，时长为下面的10ms
        (current_state != stable_state))           //与原先的状态不同，也就是按键状态有新变化了
    {
        stable_state = current_state;              //更新按键状态

        if (BSP_KEY_STATE_PRESSED == stable_state)
        {
            if (pdPASS == xQueueSendToBack(g_key_event_queue,&press_event,portMAX_DELAY))    //成功发送到队列
            {
                printf("send successfully\r\n");
            }else
            {
              printf("send failed\r\n");
            }
            
        }
    }

    previous_state = current_state;    //保存本次状态，供下次比较

    vTaskDelay(pdMS_TO_TICKS(APP_KEY_SCAN_PERIOD_MS));
}
  /* USER CODE END StartKey_Task */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

