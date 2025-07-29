/*
 * can_lib.h
 *
 *  Created on: Jul 28, 2025
 *      Author: milmast
 */

#ifndef INC_CAN_LIB_H_
#define INC_CAN_LIB_H_

#include "stm32f4xx_hal.h"

typedef struct {
    CAN_HandleTypeDef *hcan;
    CAN_TxHeaderTypeDef TxHeader;
    CAN_RxHeaderTypeDef RxHeader;
    uint8_t TxData[8];
    uint8_t RxData[8];
    uint32_t TxMailbox;
} CAN_LIB_HandleTypeDef;

extern CAN_TxHeaderTypeDef TxHeader;
extern CAN_RxHeaderTypeDef RxHeader;

extern uint8_t TxData[8];
extern uint8_t RxData[8];

extern uint32_t TxMailbox;

//extern int datacheck = 0;

//extern CAN_HandleTypeDef hcan1;



void Rx_message(void);
void Process(void);
//void Process_2(void);
void CAN_Response(uint8_t* data, uint8_t length);

#endif /* INC_CAN_LIB_H_ */
