/********************************************************************************************************
 * @file     app_buffer.h
 *
 * @brief    This is the header file for BLE SDK
 *
 * @author	 BLE GROUP
 * @date         12,2021
 *
 * @par     Copyright (c) 2021, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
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
 *******************************************************************************************************/

#ifndef _APP_H_
#define _APP_H_


typedef enum {
	star_H2,
	star_H1_3,
	star_H4,
	star_H5,
	star_H3_4,
	star_H4_5,
	star_end,
	star_off
}_TEMP_STAR;

typedef enum
{
    off,//关闭
    on  //打开
} time_state_info_t;

typedef enum
{
    fail,//坏的
    ok  //好的
} self_results_t;

typedef struct
{
	self_results_t H1_t;
	self_results_t H2_t;
	self_results_t H3_t;
	self_results_t H4_t;
	self_results_t H5_t;

} self_results__info_t;

/**
 * @brief	ADC 初始化
 * refer to BLE SPEC "4.5.10 Data PDU length management" & "2.4.2.21 LL_LENGTH_REQ and LL_LENGTH_RSP"
 * usage limitation:
 * 1. should be in range of 27 ~ 251
 */
void app_set_kb_wakeup(u8 e, u8 *p, int n);
void main_loop(void);
void user_init_normal(void);
void slf_check(void);
/**
 * @brief	connMaxTxOctets
 * refer to BLE SPEC "4.5.10 Data PDU length management" & "2.4.2.21 LL_LENGTH_REQ and LL_LENGTH_RSP"
 * usage limitation:
 * 1. connMaxTxOctets should be in range of 27 ~ 251
 */
//#define ACL_CONN_MAX_TX_OCTETS			27



//extern	u8 app_xx[];
/***************** ACL connection L2CAP layer RX data FIFO allocation, End **********************************/




#endif /* _APP_H_ */
