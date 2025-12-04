/********************************************************************************************************
 * @file	app_dma.h
 *
 * @brief	This is the header file for B85m
 *
 * @author	Driver Group
 * @date	2018
 *
 * @par     Copyright (c) 2018, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
 *          All rights reserved.
 *
 *          Licensed under the Apache License, Version 2.0 (the "License");
 *          you may not use this file except in compliance with the License.
 *          You may obtain a copy of the License at
 *
 *              http://www.apache.org/licenses/LICENSE-2.0
 *
 *          Unless required by applicable law or agreed to in writing, software
 *          distributed under the License is distributed on an "AS IS" BASIS,
 *          WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *          See the License for the specific language governing permissions and
 *          limitations under the License.
 *
 *******************************************************************************************************/
#if(0)
#ifndef _APP_DMA_H_
#define _APP_DMA_H_
#pragma once
#include "driver.h"

#define TX     1
#define RX     2
//#define UART_MODE_TRX RX
uart_dmairq_tx_cnt




//#define UART_TX_PIN				GPIO_PA7//GPIO_PD0
#define UART_RX_PIN				GPIO_PD7//GPIO_PD1
#define REV_DATA_NUM        32      //接收的数据个数
#define rec_buff_Len    32
#define trans_buff_Len  16

void user_init(void);
void rx_handle();
/***********set uart_dma interrupt type*************/

#endif
#endif
