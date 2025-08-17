/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    usart.c
  * @brief   This file provides code for the configuration
  *          of the USART instances.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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
#include "usart.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

UART_HandleTypeDef huart1;
DMA_HandleTypeDef hdma_usart1_rx;
DMA_HandleTypeDef hdma_usart1_tx;

/* USART1 init function */

void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

void HAL_UART_MspInit(UART_HandleTypeDef* uartHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(uartHandle->Instance==USART1)
  {
  /* USER CODE BEGIN USART1_MspInit 0 */

  /* USER CODE END USART1_MspInit 0 */
    /* USART1 clock enable */
    __HAL_RCC_USART1_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**USART1 GPIO Configuration
    PA9     ------> USART1_TX
    PA10     ------> USART1_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_9|GPIO_PIN_10;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* USART1 DMA Init */
    /* USART1_RX Init */
    hdma_usart1_rx.Instance = DMA2_Stream2;
    hdma_usart1_rx.Init.Channel = DMA_CHANNEL_4;
    hdma_usart1_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_usart1_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart1_rx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart1_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart1_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart1_rx.Init.Mode = DMA_NORMAL;
    hdma_usart1_rx.Init.Priority = DMA_PRIORITY_HIGH;
    hdma_usart1_rx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    if (HAL_DMA_Init(&hdma_usart1_rx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle,hdmarx,hdma_usart1_rx);

    /* USART1_TX Init */
    hdma_usart1_tx.Instance = DMA2_Stream7;
    hdma_usart1_tx.Init.Channel = DMA_CHANNEL_4;
    hdma_usart1_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_usart1_tx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart1_tx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart1_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart1_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart1_tx.Init.Mode = DMA_NORMAL;
    hdma_usart1_tx.Init.Priority = DMA_PRIORITY_HIGH;
    hdma_usart1_tx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    if (HAL_DMA_Init(&hdma_usart1_tx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(uartHandle,hdmatx,hdma_usart1_tx);

    /* USART1 interrupt Init */
    HAL_NVIC_SetPriority(USART1_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(USART1_IRQn);
  /* USER CODE BEGIN USART1_MspInit 1 */

  /* USER CODE END USART1_MspInit 1 */
  }
}

void HAL_UART_MspDeInit(UART_HandleTypeDef* uartHandle)
{

  if(uartHandle->Instance==USART1)
  {
  /* USER CODE BEGIN USART1_MspDeInit 0 */

  /* USER CODE END USART1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART1_CLK_DISABLE();

    /**USART1 GPIO Configuration
    PA9     ------> USART1_TX
    PA10     ------> USART1_RX
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_9|GPIO_PIN_10);

    /* USART1 DMA DeInit */
    HAL_DMA_DeInit(uartHandle->hdmarx);
    HAL_DMA_DeInit(uartHandle->hdmatx);

    /* USART1 interrupt Deinit */
    HAL_NVIC_DisableIRQ(USART1_IRQn);
  /* USER CODE BEGIN USART1_MspDeInit 1 */

  /* USER CODE END USART1_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

static volatile uint8_t g_uart1_tx_cplt = 0;  /* 串口全局发�?�完成中断标志位 */
static volatile uint8_t g_uart1_rx_cplt = 0;  /* 串口全局接收完成中断标志�?? */

static uint8_t g_RcvTmpBuf[10];                /* 串口接收临时缓冲�?? */

circle_buf_t  g_uart1_rx_buf_handler;         /* 串口接收循环缓冲区管理器 */
uint8_t g_RcvBuf[100];                         /* 串口接收循环缓冲�?? */

/**
 * @brief 串口发�?�完成中断回调函�??
 * @param huart 串口句柄
 */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart == &huart1)
  {
    /* 更新串口发�?�完成中断标志位 */
    g_uart1_tx_cplt = 1;
  }
}

/**
 * @brief 等待串口发�?�完�??
 * @param huart
 */
void Wait_UART_TxCplt(UART_HandleTypeDef *huart)
{
  if (huart == &huart1)
  {
    /* 串口发�?�完成中断回调函数执行后结束等待 */
    while (!g_uart1_tx_cplt)
      ;
    /* 标志位清零等待下次发送完�?? */
    g_uart1_tx_cplt = 0;
  }
}

/**
 * @brief 串口接收完成中断回调函数
 * @param huart 
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart == &huart1)
  {
    /* 更新串口接收完成中断标志�?? */
    g_uart1_rx_cplt = 1;

    for (uint8_t i = 0; i < 10; i++)
    {
      /* 将串口接收过程中存入临时缓冲区中的数据读到循环buf�?? */
      circle_buf_write(&g_uart1_rx_buf_handler, g_RcvTmpBuf[i]);
    }

    /* 再将 UART1 DR中的数据读到临时缓冲�?? */
    HAL_UARTEx_ReceiveToIdle_DMA(&huart1, g_RcvTmpBuf, 10);
  }
}

/**
 * @brief 等待串口接收完成
 * @param huart
 */
void Wait_UART_RxCplt(UART_HandleTypeDef *huart)
{
  if (huart == &huart1)
  {
    while (!g_uart1_rx_cplt)
      ;
    g_uart1_tx_cplt = 0;
  }
}

/**
 * @brief �??始串口接�??
 * @param circle_buf_handler 循环接收缓冲区句�??
 * @param rcv_buf 循环缓冲�??
 * @param buf_size 缓冲区大�??
 */
void Start_UART_Receive(p_circle_buf_t circle_buf_handler, uint8_t* rcv_buf ,uint32_t buf_size)
{
  /* init circle buffer */
  circle_buf_init(circle_buf_handler, rcv_buf, buf_size);

  /* use dma+idle to recv */
	HAL_UARTEx_ReceiveToIdle_DMA(&huart1, g_RcvTmpBuf, 10);
}

/**
 * @brief 
 * @param pVal 
 * @return 
 */
uint8_t UART1GetChar(uint8_t *pVal)
{
  return circle_buf_read(&g_uart1_rx_buf_handler, pVal);
}

/**
 * @brief 串口接收完成中断回调函数
 * @param huart 串口句柄
 * @param Size 
 */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	if (huart == &huart1)
	{
		for (int i = 0; i < Size; i++)
		{
			circle_buf_write(&g_uart1_rx_buf_handler, g_RcvTmpBuf[i]);
		}

		/* re-use dma+idle to recv */
		HAL_UARTEx_ReceiveToIdle_DMA(&huart1, g_RcvTmpBuf, 10);
	}
}



/**** 重写 Micro Lib �?? printf 的回调，�?? printf 打印的内容输出到串口 *****/
int fputc(int ch, FILE *f)
{
	HAL_UART_Transmit(&huart1, (uint8_t*)&ch, 1, 10);
	return ch;
}

int fgetc(FILE *f)
{
    uint8_t ch = 0;
    HAL_UART_Receive(&huart1, (uint8_t*)&ch, 1, 10);
    return (int)ch;
}

/* USER CODE END 1 */
