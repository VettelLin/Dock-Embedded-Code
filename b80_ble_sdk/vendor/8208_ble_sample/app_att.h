/********************************************************************************************************
 * @file     app_att.h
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

#ifndef APP_ATT_H_
#define APP_ATT_H_

#define UART_TX_UUID_SERVICE 0xFFE0
#define UART_TX_UUID 0xFFE1
#define UART_RX_UUID 0xFFE2
#define UART_ATC_UUID_SERVICE 0xFFC0
#define UART_ATC_UUID 0xFFC1

#define MAX_DEV_NAME_LEN			20

extern u8 test_mode;
extern u8 tset_star;
/* ATT Handle define ---------------------------------------------------------*/
typedef enum
{
	ATT_H_START = 0,


	//// Gap ////
	/**********************************************************************************************/
	GenericAccess_PS_H, 					//UUID: 2800, 	VALUE: uuid 1800
	GenericAccess_DeviceName_CD_H,			//UUID: 2803, 	VALUE:  			Prop: Read | Notify
	GenericAccess_DeviceName_DP_H,			//UUID: 2A00,   VALUE: device name
	GenericAccess_Appearance_CD_H,			//UUID: 2803, 	VALUE:  			Prop: Read
	GenericAccess_Appearance_DP_H,			//UUID: 2A01,	VALUE: appearance
	CONN_PARAM_CD_H,						//UUID: 2803, 	VALUE:  			Prop: Read
	CONN_PARAM_DP_H,						//UUID: 2A04,   VALUE: connParameter


	//// gatt ////
	/**********************************************************************************************/
	GenericAttribute_PS_H,					//UUID: 2800, 	VALUE: uuid 1801
	GenericAttribute_ServiceChanged_CD_H,	//UUID: 2803, 	VALUE:  			Prop: Indicate
	GenericAttribute_ServiceChanged_DP_H,   //UUID:	2A05,	VALUE: service change
	GenericAttribute_ServiceChanged_CCB_H,	//UUID: 2902,	VALUE: serviceChangeCCC


	//// device information ////
	/**********************************************************************************************/
	DeviceInformation_PS_H,					//UUID: 2800, 	VALUE: uuid 180A
	DeviceInformation_pnpID_CD_H,			//UUID: 2803, 	VALUE:  			Prop: Read
	DeviceInformation_pnpID_DP_H,			//UUID: 2A50,	VALUE: PnPtrs


	#if (BLE_OTA_SERVER_ENABLE)
	//// Ota ////
	/**********************************************************************************************/
	OTA_PS_H, 								//UUID: 2800, 	VALUE: telink ota service uuid
	OTA_CMD_OUT_CD_H,						//UUID: 2803, 	VALUE: 	Prop: read | write_without_rsp  é–»å¿•å�Ÿé�‹ç‚ºæ•“é�‚ã‚†å«¹:é–»çŠ²æµ„éŽ·ï¿½ | é—�å‘ŠåŠ–é�Ÿã‚‡ç²­æ¾¶æ„¬ç‚Šé–»æ„¬æ¨Šå¦²ï¿½
	OTA_CMD_OUT_DP_H,						//UUID: telink ota uuid,  VALUE: otaData
	OTA_CMD_OUT_DESC_H,						//UUID: 2901, 	
	#endif

	/**********************************************************************************************/
	SPP_PS_H, 							 //UUID: 2800, 	VALUE: telink spp service uuid

	//server to client
	SPP_TX_RX_CD_H,		     //UUID: 2803, 	VALUE:  			Prop: read | Notify
	SPP_TX_TO_CLIENT_DP_H,			 //UUID: telink spp s2c uuid,  VALUE: SppDataServer2ClientData,12
	SPP_TX_DESC_H,		 //UUID: 2901, 	VALUE: TelinkSPPS2CDescriptor

	//client to server
	SPP_TX_RX__CT_H,		     //UUID: 2803, 	VALUE:  			Prop: read | write_without_rsp
	SPP_RX_TO_SERVER_DP_H,			 //UUID: telink spp c2s uuid,  VALUE: SppDataClient2ServerData
	SPP_RX_DESC_H,			 //UUID: 2902, 	VALUE: SppDataServer2ClientDataCCC
	SPP_RX_CCB_H,		 //UUID: 2901, 	VALUE: TelinkSPPC2SDescriptor

	/**********************************************************************************************/
	SPP_Pt_H,							 //UUID: 2800,	VALUE: telink spp service uuid

	//server to client
	SPP_ATCMD_CD_H,						 //UUID: 2803,	VALUE:				Prop: read | Notify
	SPP_ATCMD_TO_CLIENT_DP_H,			 //UUID: telink spp s2c uuid,  VALUE: SppDataServer2ClientData,1a
	SPP_ATCMD_CCB_H,					 //UUID: 2901,	VALUE: TelinkSPPS2CDescriptor
	//SPP_ATCMD_DESC_H,					 //UUID: 2902,	VALUE: TelinkSPPS2CDescriptor

	ATT_END_H,

}ATT_HANDLE;

enum sonata_prf_cli_conf
{
    /// Stop notification/indication
    SONATA_PRF_CLI_STOP_NTFIND = 0x0000,
    /// Start notification
    SONATA_PRF_CLI_START_NTF,
    /// Start indication
    SONATA_PRF_CLI_START_IND,
};


/**
 * @brief   GATT initialization.é—�å‘Šå¸—ç»»å‚žï½žéŽ°æ�¿ç¤Œé–ºå¶‡æ•¸éªžãˆ¤æ‚¹è¤�é¡‘å‘´å´¹é�¢ç¨¿ç£¹é–¿ç‡‚æ‹·
 *          !!!Note: this function is used to register ATT table to BLE Stack.é–ºå¤†æ™œé�Ÿã‚‰æŸŒå©Šå �ç¤„é–¼æ�’å„²å¨ˆå •æŸ£éˆ§î„€å¦½æ¿žè‚©æ•¸æµœæ��å´ªé¡§æ­�é–»ç‚´ç¨�é�”å¶‰å¼«é��å“„ç¤ƒé��ç‚¶æ£„é�“ä¾­LEé—�å“„ç¨„éŽ·ï¿½
 * @param   none.
 * @return  none.
 */
void my_gatt_init (void);



#endif /* APP_ATT_H_ */
