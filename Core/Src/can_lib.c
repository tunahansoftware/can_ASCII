/*
 * can_lib.c
 *
 *  Created on: Jul 28, 2025
 *      Author: milmast
 */
#include "can_lib.h"
#include "string.h"
#include "stdio.h"
#include "main.h"


 CAN_TxHeaderTypeDef TxHeader;
 CAN_RxHeaderTypeDef RxHeader;

 uint8_t TxData[8];
 uint8_t RxData[8];

 uint32_t TxMailbox;

 int datacheck = 0;

 extern CAN_HandleTypeDef hcan1;


void Rx_message(void)
{
	HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &RxHeader, RxData);
//	if (RxHeader.DLC == 2)
//	{
		datacheck = 1;
//	}
}

void Process(void)
{
	  if(datacheck)
	  {
		  if(RxData[0]==0x10)
		  {
			  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_8, GPIO_PIN_SET);
			  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_9, GPIO_PIN_SET);
			  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_10, GPIO_PIN_SET);
			  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_11, GPIO_PIN_SET);
			  uint8_t msg_on[] = "LEDs ON";


			  CAN_Response(msg_on, sizeof(msg_on));


		  }
		  else if(RxData[0]==0x00)
		  {
			  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_8, GPIO_PIN_RESET);
			  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_9, GPIO_PIN_RESET);
			  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_10, GPIO_PIN_RESET);
			  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_11, GPIO_PIN_RESET);


			  uint8_t msg_off[] = "LEDs OFF";


			  CAN_Response(msg_off, sizeof(msg_off));
		  }
		  datacheck = 0;
	  }
}


void CAN_Response(uint8_t* data, uint8_t length)
{
    TxHeader.DLC = length;
    TxHeader.StdId = 0x001;
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.TransmitGlobalTime = DISABLE;

    HAL_CAN_AddTxMessage(&hcan1, &TxHeader, data, &TxMailbox);
}


