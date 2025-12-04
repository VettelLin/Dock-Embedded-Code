/********************************************************************************************************
 * @file	app_dma.c
 *
 * @brief	This is the source file for B85m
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
#include "app_config.h"
//#include "app_dma.h"
#include "tl_common.h"
//#include ""
//#include "stack/ble/host/attr/gatt.h"
//#include "tl_common.h"
//#include "stack/ble/ble.h"
#include "uart.h"
#include "app_dma.h"
#include "uart.h"
#include "flash.h"
/**
 * rec_buff_Len Set up rules:(Both conditions have to be met)
 * 1.The rec_buff_Len value is a multiple of 16 	(16 * n)
 * 2.The length of the receive data is less than (16 * n -4)
 * APP_TRC
 */
volatile unsigned char uart_dmairq_tx_cnt;
volatile unsigned char uart_dmairq_rx_cnt;
u8 ID[8]={0};
//extern volatile unsigned char rts_count;
volatile unsigned char uart_dmairq_err_cnt;
volatile unsigned char uart_dma_send_flag = 1;
u8 comd_start = 0;
//extern u8 ID;
u8 receive_data_buf[REV_DATA_NUM]={0};   //接收数据缓存数组-如果一帧数据有多个数据打开注释
__attribute__((aligned(4))) unsigned char rec_buff[rec_buff_Len]={0};
__attribute__((aligned(4))) unsigned char trans_buff[trans_buff_Len] = {7,0x00,0x00,0x00,0x0D,0x0A,0x2B,0x4F,0x4B,0x0D,0x0A,0x00,0x00,0x00,0x00,0x00};// /r/n +OK /r/n
//__attribute__((aligned(4))) unsigned char ERROE_buff[trans_buff_Len] = {7,0x00,0x00,0x00,0x0D,0x0A,0x2B,0x4F,0x4B,0x0D,0x0A,0x00,0x00,0x00,0x00,0x00};
void user_init()
{
	sleep_ms(2000);  //leave enough time for SWS_reset when power on  上电时，为SWS_reset留出足够的时间

	//note: dma addr must be set first before any other uart initialization! (confirmed by sihui)在任何其他uart初始化之前，必须首先设置Dma addr !
	uart_recbuff_init( (unsigned char *)rec_buff, sizeof(rec_buff));


	uart_gpio_set(GPIO_PA2, UART_RX_PIN);// uart tx/rx pin set
	//uart_set_pin_mux(UART_RX_PIN,(UART_RX_PIN != GPIO_PA1) ? UART_RX_I:1);

	uart_reset();  //uart module power-on again. Uart模块再次上电。

	//baud rate: 115200
	uart_init_baudrate(115200,CLOCK_SYS_CLOCK_HZ,PARITY_NONE, STOP_BIT_ONE);
	uart_dma_enable(1, 1); 	//uart data in hardware buffer moved by dma, so we need enable them first 硬件缓冲区中的Uart数据通过dma移动，因此我们需要首先启用它们


	irq_enable_type(FLD_IRQ_DMA_EN);// uart_rx use dma_rx irq  Uart_rx使用dma_rx irq

	dma_chn_irq_enable(FLD_DMA_CHN_UART_RX, 1);   	//uart Rx dma irq enable  uart Rx dma irq使能

	uart_mask_tx_done_irq_enable();

	uart_mask_error_irq_enable();// open uart_error_mask,when stop bit error or parity error,it will enter error_interrupt.  打开uart_error_mask，当停止比特错误或奇偶校验错误时，它将进入error_interrupt。
	irq_enable_type(FLD_IRQ_UART_EN);// uart_tx use uart_txdone irq  Uart_tx使用uart_txdone irq
	//irq_enable();
}

void rx_handle()
{
		   //一帧数据接收成功后先根据协议要求进行校验和，验证数据的正确性
		   //如果数据正确，根据接收的数据进行分析获取需要的内容
	//AT1024BT1024
	 u8 lenth = 0;

	 u16 tempa = 0;
	 u16 tempb = 0;
				   lenth = rec_buff[0];

				   memcpy(receive_data_buf, rec_buff+4, lenth);

				   if(rec_buff[4]=='A' && rec_buff[5]=='T'){

						   tempa = (rec_buff[6]-0x30)*1000 + (rec_buff[7]-0x30)*100 + (rec_buff[8]-0x30)*10 +(rec_buff[9]-0x30);
						   tempb = (rec_buff[12]-0x30)*1000 + (rec_buff[13]-0x30)*100 + (rec_buff[14]-0x30)*10 +(rec_buff[15]-0x30);
						   ID[0] = (u8)tempa;
						   ID[1] = (u8)(tempa >> 8);
						   ID[2] = (u8)tempb;
						   ID[3] = (u8)(tempb >> 8);
				   		//comd_start= 2;
				   		flash_erase_sector(0XD000);
				   		sleep_ms(10);
				   		flash_page_program(0XD000, 4, ID);    //此处读出来的数据高八位在后
//				   		trans_buff[0]= 0;
//				   		trans_buff[1]= 0;
//				   		trans_buff[2]= 0;
//				   		trans_buff[3]= 4;
//				   		trans_buff[3]= ID[0];
//				   		trans_buff[3]= ID[1];
//				   		trans_buff[3]= ID[2];
//				   		trans_buff[3]= ID[3];
//				   		uart_send_dma(trans_buff);
				   	}
				   else{
					   //gpio_set_func(GPIO_SWS, SWS);
				   }

}
