/********************************************************************************************************
 * @file     app_att.c
 *
 * @brief    This is the source file for BLE SDK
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
#include "tl_common.h"
#include "stack/ble/ble.h"
#include "app_att.h"
#include "app_led_key.h"
#include "app_dma.h"
/**
 *  @brief  connect parameters structure for ATT
 */
typedef struct
{
  /** Minimum value for the connection event (interval. 0x0006 - 0x0C80 * 1.25 ms) */
  u16 intervalMin;
  /** Maximum value for the connection event (interval. 0x0006 - 0x0C80 * 1.25 ms) */
  u16 intervalMax;
  /** Number of LL latency connection events (0x0000 - 0x03e8) */
  u16 latency;
  /** Connection Timeout (0x000A - 0x0C80 * 10 ms) */
  u16 timeout;
} gap_periConnectParams_t;

static const u16 clientCharacterCfgUUID = GATT_UUID_CLIENT_CHAR_CFG;

static const u16 extReportRefUUID = GATT_UUID_EXT_REPORT_REF;

static const u16 reportRefUUID = GATT_UUID_REPORT_REF;

static const u16 characterPresentFormatUUID = GATT_UUID_CHAR_PRESENT_FORMAT;

static const u16 userdesc_UUID	= GATT_UUID_CHAR_USER_DESC;

static const u16 serviceChangeUUID = GATT_UUID_SERVICE_CHANGE;

static const u16 my_primaryServiceUUID = GATT_UUID_PRIMARY_SERVICE;

static const u16 my_characterUUID = GATT_UUID_CHARACTER;

static const u16 my_devServiceUUID = SERVICE_UUID_DEVICE_INFORMATION;

static const u16 my_PnPUUID = CHARACTERISTIC_UUID_PNP_ID;

static const u16 my_devNameUUID = GATT_UUID_DEVICE_NAME;

static const u16 my_gapServiceUUID = SERVICE_UUID_GENERIC_ACCESS;

static const u16 my_appearanceUIID = GATT_UUID_APPEARANCE;

static const u16 my_periConnParamUUID = GATT_UUID_PERI_CONN_PARAM;

static const u16 my_appearance = GAP_APPEARE_UNKNOWN;

static const gap_periConnectParams_t my_periConnParameters = {20, 40, 0, 1000};

static const u16 my_gattServiceUUID = SERVICE_UUID_GENERIC_ATTRIBUTE;

static u16 serviceChangeVal[2] = {0};

static u8 serviceChangeCCC[2] = {0,0};
extern u8	tbl_advData[];
//uart_dma_send_flag
//receive_data_buf
extern  unsigned char trans_buff[];
extern u8 work_mode;
u8  my_devName[MAX_DEV_NAME_LEN] = {'A','T','i','l','a','-','0','0','0','0','0','0'};

static const u8 my_PnPtrs [] = {0x02, 0x8a, 0x24, 0x66, 0x82, 0x01, 0x00};

 u8 dat_len = 0;
 u8 data_len_bao = 0;
u8 test_mode = 0;
u8 Handel;
u8 dated = 0;
u8 tset_star = 0;

//////////////////////// OTA  ////////////////////////////////////////////////////
static const  u8 my_OtaUUID[16]					    = WRAPPING_BRACES(TELINK_SPP_DATA_OTA);
static const  u8 my_OtaServiceUUID[16]				= WRAPPING_BRACES(TELINK_OTA_UUID_SERVICE);
static u8 my_OtaData 						        = 0x00;
static const  u8 my_OtaName[] 						= {'O', 'T', 'A'};

////////////////////// SPP ////////////////////////////////////
static const u8 TelinkSppServiceUUID[16]	      	    = WRAPPING_BRACES(TELINK_SPP_UUID_SERVICE);
static const u8 TelinkSppDataServer2ClientUUID[16]      = WRAPPING_BRACES(TELINK_SPP_DATA_SERVER2CLIENT);
static const u8 TelinkSppDataClient2ServerUUID[16]      = WRAPPING_BRACES(TELINK_SPP_DATA_CLIENT2SERVER);

static const u8 tx_rx_ServiceUUID[16]	      	    = {0xFB, 0x34, 0x9B, 0x5F, 0x80, 0x00, 0x00, 0x80, 0x00, 0x10, 0x00, 0x00, 0xE0, 0xFF, 0x00, 0x00};
static const u8 Tx_SppServiceUUID[4]	      	    = WRAPPING_BRACES(UART_TX_UUID);
static const u8 Rx_SppServiceUUID[4]	      	    = WRAPPING_BRACES(UART_RX_UUID);

static const u8 ATC_SppServiceUUID[16]	      	    = {0xFB, 0x34, 0x9B, 0x5F, 0x80, 0x00, 0x00, 0x80, 0x00, 0x10, 0x00, 0x00, 0xC0, 0xFF, 0x00, 0x00};
static const u8 AT_SppServiceUUID[4]	      	    = WRAPPING_BRACES(UART_ATC_UUID);



static u8 SppDataClient2ServerData[1] 					= {0};  //SppDataClient2ServerData[20]


//SPP data descriptor
static const u8 SPPC_UART_TX[] 		 		= "UART-TX";
static const u8 SPPC_UART_RX[]        		= "UART-RX";
static const u8 SPPC_ATCMD[]        		= "ATCMD in Out";


//// GAP attribute values
static const u8 my_devNameCharVal[5] = {
	CHAR_PROP_READ | CHAR_PROP_NOTIFY,
	U16_LO(GenericAccess_DeviceName_DP_H), U16_HI(GenericAccess_DeviceName_DP_H),
	U16_LO(GATT_UUID_DEVICE_NAME), U16_HI(GATT_UUID_DEVICE_NAME)
};
static const u8 my_appearanceCharVal[5] = {
	CHAR_PROP_READ,
	U16_LO(GenericAccess_Appearance_DP_H), U16_HI(GenericAccess_Appearance_DP_H),
	U16_LO(GATT_UUID_APPEARANCE), U16_HI(GATT_UUID_APPEARANCE)
};
static const u8 my_periConnParamCharVal[5] = {
	CHAR_PROP_READ,
	U16_LO(CONN_PARAM_DP_H), U16_HI(CONN_PARAM_DP_H),
	U16_LO(GATT_UUID_PERI_CONN_PARAM), U16_HI(GATT_UUID_PERI_CONN_PARAM)
};


//// GATT attribute values
static const u8 my_serviceChangeCharVal[5] = {
	CHAR_PROP_INDICATE,
	U16_LO(GenericAttribute_ServiceChanged_DP_H), U16_HI(GenericAttribute_ServiceChanged_DP_H),
	U16_LO(GATT_UUID_SERVICE_CHANGE), U16_HI(GATT_UUID_SERVICE_CHANGE)
};
//// device Information  attribute values
static const u8 my_PnCharVal[5] = {
	CHAR_PROP_READ,
	U16_LO(DeviceInformation_pnpID_DP_H), U16_HI(DeviceInformation_pnpID_DP_H),
	U16_LO(CHARACTERISTIC_UUID_PNP_ID), U16_HI(CHARACTERISTIC_UUID_PNP_ID)
};

static const u8 TX_SppDataServer2ClientCharVal[5] = {
	CHAR_PROP_WRITE | CHAR_PROP_NOTIFY,
	U16_LO(SPP_TX_TO_CLIENT_DP_H), U16_HI(SPP_TX_TO_CLIENT_DP_H),
	UART_TX_UUID
};

static const u8 RX_SppDataClient2ServerCharVal[5] = {
	CHAR_PROP_NOTIFY,
	U16_LO(SPP_RX_TO_SERVER_DP_H), U16_HI(SPP_RX_TO_SERVER_DP_H),
	UART_RX_UUID
};
	
static const u8 ATC_SppDataServer2ClientCharVal[5] = {
	CHAR_PROP_WRITE | CHAR_PROP_NOTIFY,
	U16_LO(SPP_ATCMD_TO_CLIENT_DP_H), U16_HI(SPP_ATCMD_TO_CLIENT_DP_H),
	UART_ATC_UUID
};


//// OTA attribute values
static const u8 my_OtaCharVal[19] = {
	CHAR_PROP_READ | CHAR_PROP_WRITE_WITHOUT_RSP,
	U16_LO(OTA_CMD_OUT_DP_H), U16_HI(OTA_CMD_OUT_DP_H),
	TELINK_SPP_DATA_OTA
};

//blt_soft_timer_add(LED_shanshuo,500*1000);

/**
 * @brief      write callback of Attribute of TelinkSppDataClient2ServerUUID
 * @param[in]  para - rf_packet_att_write_t
 * @return     0
 */
  
int module_onReceiveData(void *para)
{
	rf_packet_att_data_t *p = (rf_packet_att_data_t*)para;
	u8 len = p->l2capLen - 3;
	u8 datedate[32];
	static u8 zancun[16]= {0};// = {0}
	memcpy(datedate, &p->dat, len);
	app_led_RED_toggle();

		if(datedate[0] == 0XAA && datedate[1] == 0XEB){
			if(datedate[2] == 0X34 &&(app_key_red()!= 0)){
			  if(datedate[4] > 5){
				  datedate[4] = 255;datedate[5] = 201;
				  blc_gatt_pushHandleValueNotify (BLS_CONN_HANDLE, SPP_TX_TO_CLIENT_DP_H, datedate,  len);//SPP_TX_TO_CLIENT_DP_H
			  }
			  else{
				  switch (datedate[4]){
					case 1:
						work_mode = 0x01;
					  break;
					case 2:
						work_mode = 0x02;
						break;
					case 3:
						work_mode = 0x03;
						break;
					case 4:
						work_mode = 0x04;
						break;
					case 5:
						work_mode = 0x05;
						break;

					default:
						work_mode = 0x01;
						break;
				}

				flash_read_data(0XF100, 10, zancun);   //å¦‚æžœæ˜¯å°�æ•°
				flash_erase_sector(0XF000);
				sleep_ms(3);
				zancun[0] = work_mode;
				flash_page_program(0XF100, 10, zancun);    //æ­¤å¤„è¯»å‡ºæ�¥çš„æ•°æ�®é«˜å…«ä½�åœ¨å�Ž
				blc_gatt_pushHandleValueNotify (BLS_CONN_HANDLE, SPP_TX_TO_CLIENT_DP_H, datedate,  len);//SPP_TX_TO_CLIENT_DP_H
			 }
		 }
			else if(datedate[2] == 0X35){
				u8 send_to[7];
				flash_read_data(0XF100, 1, &work_mode);
				if(work_mode > 5){
					send_to[0] = 0xaa;
					send_to[1] = 0xeb;
					send_to[2] = 0x35;
					send_to[3] = 0x01;
					send_to[4] = 0xff;
					send_to[5] = 0xca;
					send_to[6] = 0x55;
					blc_gatt_pushHandleValueNotify (BLS_CONN_HANDLE, SPP_TX_TO_CLIENT_DP_H, send_to,  7);//SPP_TX_TO_CLIENT_DP_H
				}
				else{
					//u8 send_to[7];
					send_to[0] = 0xaa;
					send_to[1] = 0xeb;
					send_to[2] = 0x35;
					send_to[3] = 0x01;
					send_to[4] = work_mode;//ç”¨å�˜é‡�ä»£æ›¿;
					send_to[5] = send_to[4] + 203;
					send_to[6] = 0x55;
					blc_gatt_pushHandleValueNotify (BLS_CONN_HANDLE, SPP_TX_TO_CLIENT_DP_H, send_to,  7);//SPP_RX_TO_SERVER_DP_H
				}
			}
			else{
				datedate[4] = 255;
				datedate[5] = datedate[0] + datedate[1] + datedate[2 ]+ datedate[3] + datedate[4];
				blc_gatt_pushHandleValueNotify (BLS_CONN_HANDLE, SPP_TX_TO_CLIENT_DP_H, datedate,  len);//SPP_RX_TO_SERVER_DP_H
			}
		}
		else{
			datedate[4] = 255;
			datedate[5] = datedate[0] + datedate[1] + datedate[2 ]+ datedate[3] + datedate[4];
			blc_gatt_pushHandleValueNotify (BLS_CONN_HANDLE, SPP_TX_TO_CLIENT_DP_H, datedate,  len);//SPP_RX_TO_SERVER_DP_H
		}


	return 0;
}

int Write(void *para){
	rf_packet_att_data_t *p = (rf_packet_att_data_t*)para;
		u8 len = p->l2capLen - 3;
		u8 datedate[32];
		memcpy(datedate+4, &p->dat, len);
		for(int i = 0;i < len;i++){
				//APP_TRC("test[%d]%01x,\r\n",i,datedate[i]);
			}

		if(datedate[6] == 'T'&& datedate[7] == 'E'&& datedate[8] == 'S'&& datedate[9] == 'T'){
			bls_ll_setAdvEnable(BLC_ADV_DISABLE);  //adv enable
			test_mode = 1;
			tset_star = 1;//é–½å†©ç¹„æ¾§î‡€å¹’éŠ‰ï¸½æšªok;
			datedate[0] = len;
			datedate[1] = 0;
			datedate[2] = 0;
			datedate[3] = 0;
			uart_send_dma((unsigned char *)datedate);//é–ºä½ºå¢—å®“ä¾€å´£éŽ´ï¸¼æ‹·æµ£ç¨¿æ¯�é–ºä¾Šæ‹·(é–»â‚¬åŠ‹ç»¨î„„å´£éŽ´ï¸¼æ‹·æµ£ç‘°å¤�é–ºï¿½ç’ºå“„ç…‚é–»ã„¥å«¯éŽ½æˆ¦æ‚§å¨†æ„­æ®¶é–¹ç™¸æ‹·)
		}

		return 0;
}


static const attribute_t my_Attributes[] = {

	{ATT_END_H - 1, 0,0,0,0,0},	// total num of attribute


	// 0001 - 0007  gap
	{7,ATT_PERMISSIONS_READ,2,2,(u8*)(&my_primaryServiceUUID), 	(u8*)(&my_gapServiceUUID), 0},
	{0,ATT_PERMISSIONS_READ,2,sizeof(my_devNameCharVal),(u8*)(&my_characterUUID), (u8*)(my_devNameCharVal), 0},
	{0,ATT_PERMISSIONS_READ,2,sizeof(my_devName), (u8*)(&my_devNameUUID), (u8*)(my_devName), 0},
	{0,ATT_PERMISSIONS_READ,2,sizeof(my_appearanceCharVal),(u8*)(&my_characterUUID), (u8*)(my_appearanceCharVal), 0},
	{0,ATT_PERMISSIONS_READ,2,sizeof (my_appearance), (u8*)(&my_appearanceUIID), 	(u8*)(&my_appearance), 0},
	{0,ATT_PERMISSIONS_READ,2,sizeof(my_periConnParamCharVal),(u8*)(&my_characterUUID), (u8*)(my_periConnParamCharVal), 0},
	{0,ATT_PERMISSIONS_READ,2,sizeof (my_periConnParameters),(u8*)(&my_periConnParamUUID), 	(u8*)(&my_periConnParameters), 0},


	// 0008 - 000b gatt
	{4,ATT_PERMISSIONS_READ,2,2,(u8*)(&my_primaryServiceUUID), 	(u8*)(&my_gattServiceUUID), 0},
	{0,ATT_PERMISSIONS_READ,2,sizeof(my_serviceChangeCharVal),(u8*)(&my_characterUUID), 		(u8*)(my_serviceChangeCharVal), 0},
	{0,ATT_PERMISSIONS_READ,2,sizeof (serviceChangeVal), (u8*)(&serviceChangeUUID), 	(u8*)(&serviceChangeVal), 0},
	{0,ATT_PERMISSIONS_RDWR,2,sizeof (serviceChangeCCC),(u8*)(&clientCharacterCfgUUID), (u8*)(serviceChangeCCC), 0},

	// 000c - 000e  device Information Service
	{3,ATT_PERMISSIONS_READ,2,2,(u8*)(&my_primaryServiceUUID), 	(u8*)(&my_devServiceUUID), 0},
	{0,ATT_PERMISSIONS_READ,2,sizeof(my_PnCharVal),(u8*)(&my_characterUUID), (u8*)(my_PnCharVal), 0},
	{0,ATT_PERMISSIONS_READ,2,sizeof (my_PnPtrs),(u8*)(&my_PnPUUID), (u8*)(my_PnPtrs), 0},


	////////////////////////////////////// OTA /////////////////////////////////////////////////////
	// 000c - 0010 OTA
	{4,ATT_PERMISSIONS_READ, 2,16,(u8*)(&my_primaryServiceUUID),	(u8*)(&my_OtaServiceUUID), 0},
	{0,ATT_PERMISSIONS_READ, 2, sizeof(my_OtaCharVal),(u8*)(&my_characterUUID), (u8*)(my_OtaCharVal), 0},				//prop
	{0,ATT_PERMISSIONS_RDWR,16,sizeof(my_OtaData),(u8*)(&my_OtaUUID),	(&my_OtaData), &otaWrite, NULL},				//value
	{0,ATT_PERMISSIONS_READ, 2,sizeof (my_OtaName),(u8*)(&userdesc_UUID), (u8*)(my_OtaName), 0},
	

	// 0011 - 0018 SPP
	{8,ATT_PERMISSIONS_READ,2,16,(u8*)(&my_primaryServiceUUID), 	(u8*)(&tx_rx_ServiceUUID), 0},//0xFFE0
	{0,ATT_PERMISSIONS_READ,2,sizeof(TX_SppDataServer2ClientCharVal),(u8*)(&my_characterUUID), 		(u8*)(TX_SppDataServer2ClientCharVal), 0}, //prop,0X2803
	{0,ATT_PERMISSIONS_RDWR,2,sizeof(SppDataClient2ServerData),(u8*)(&Tx_SppServiceUUID), (u8*)(SppDataClient2ServerData), (att_readwrite_callback_t)&module_onReceiveData},	//0XFFE1
	{0,ATT_PERMISSIONS_RDWR,2,sizeof(SPPC_UART_TX),(u8*)&userdesc_UUID,(u8*)(&SPPC_UART_TX)},
	
	{0,ATT_PERMISSIONS_READ,2,sizeof(RX_SppDataClient2ServerCharVal),(u8*)(&my_characterUUID), (u8*)(RX_SppDataClient2ServerCharVal), 0},				//prop
	{0,ATT_PERMISSIONS_RDWR,2,sizeof(serviceChangeVal),(u8*)(&Rx_SppServiceUUID), (u8*)(&serviceChangeVal), (att_readwrite_callback_t)&module_onReceiveData},	//0XFFE1 value
	//{0,ATT_PERMISSIONS_READ,2,sizeof(serviceChangeCCC),(u8*)&clientCharacterCfgUUID,(u8*)(&serviceChangeCCC)},
	{0,ATT_PERMISSIONS_RDWR,2,sizeof(serviceChangeCCC),(u8*)(&clientCharacterCfgUUID), (u8*)(serviceChangeCCC), 0},
	{0,ATT_PERMISSIONS_RDWR,2,sizeof(SPPC_UART_RX),(u8*)&userdesc_UUID,(u8*)(&SPPC_UART_RX)},
	
	// 0019 - 001d SPP
	{4,ATT_PERMISSIONS_READ,2,16,(u8*)(&my_primaryServiceUUID), 	(u8*)(&ATC_SppServiceUUID), 0},//0xFFC0
	{0,ATT_PERMISSIONS_READ,2,sizeof(ATC_SppDataServer2ClientCharVal),(u8*)(&my_characterUUID),		(u8*)(ATC_SppDataServer2ClientCharVal), 0}, //prop,0X2803
	{0,ATT_PERMISSIONS_RDWR,2,sizeof(serviceChangeVal),(u8*)(&AT_SppServiceUUID), (u8*)(serviceChangeVal), (att_readwrite_callback_t)&Write},	//0XFFc1
	{0,ATT_PERMISSIONS_RDWR,2,sizeof(SPPC_ATCMD),(u8*)&userdesc_UUID,(u8*)(&SPPC_ATCMD)},
	//{0,ATT_PERMISSIONS_RDWR,2,sizeof (serviceChangeCCC),(u8*)(&clientCharacterCfgUUID), (u8*)(serviceChangeCCC), 0},
};


/**
 * @brief      Initialize the attribute table
 * @param[in]  none
 * @return     none
 */
void	my_gatt_init (void)
{
	bls_att_setAttributeTable ((u8 *)my_Attributes);
}
