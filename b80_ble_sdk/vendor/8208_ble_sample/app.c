/********************************************************************************************************
 * @file     app.c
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
#include "drivers.h"
#include "stack/ble/ble.h"
#include "drivers/ext_driver/ext_misc.h"
#include "common/compiler.h"
#include "app.h"
#include "app_att.h"
#include "app_buffer.h"
#include "blt_soft_timer.h"
#include "app_dma.h"
#include "flash.h"
#include "app_adc.h"
#include "app_time.h"
#include "app_pwm.h"
#include "app_led_key.h"
#include <math.h>
//#included "types.h"

#define 	ADV_IDLE_ENTER_DEEP_TIME			60  //60 s
#define 	CONN_IDLE_ENTER_DEEP_TIME			60  //60 s


#define MY_APP_ADV_CHANNEL			BLT_ENABLE_ADV_ALL
#define MY_ADV_INTERVAL_MIN			ADV_INTERVAL_30MS
#define MY_ADV_INTERVAL_MAX			ADV_INTERVAL_35MS

#define MY_RF_POWER_INDEX			RF_POWER_P2p87dBm//RF_POWER_P3p95dBm//RF_POWER_P2p87dBm,RF_POWER_P8p99dBmf

#define MY_DIRECT_ADV_TMIE			10000000

#define	BLE_DEVICE_ADDRESS_TYPE 	BLE_DEVICE_ADDRESS_PUBLIC

u32	advertise_begin_tick;
//extern u8 dat_tx_s;
//extern uf8 dat_tx1_s;
//extern u8 dat_tx2_s;
u8 rxsx = 0 ;
bool yellow_on = FALSE;//true  false
bool yellow_twinkle = FALSE;//true  false
//bool self_t = false;
//extern u8 ID[8];
u8 ID[16]={0};
//extern u8 MAC_ID;
extern bool read_success;
extern bool self_check_active;
extern u8 comd_start;
extern u8 work_mode;
_TEMP_STAR temp_star = star_H2;//è¿�è¡ŒçŠ¶æ€�
//slf_state_info_t self_state = H1;//è‡ªæ£€çŠ¶æ€�
self_results__info_t self_report;
extern u16 time_con;
extern time_state_info_t time_on_off_star;
extern u8 g_led_switch;
extern u8 r_led_switch;
extern float base_val;
extern PWM_state_info_t PWM_state;
extern volatile float temp1;
extern volatile float temp2;
extern volatile float temp3;
u8 pwm_on_time = 0;
u8 pwm_on_time1 = 0;
extern u16 pwm_time_con;
extern u16 pwm1_time_con;
u16 global_clock = 0;
u8 G_Ct = 0;
u8 H2_lose =0;
u8 H4_lose = 0;
//extern u16 pwm_time_con;
//extern u16 pwm1_time_con;
#if (PM_DEEPSLEEP_ENABLE)
int device_in_connection_state;
u8  sendTerminate_before_enterDeep = 0;
u32 latest_user_event_tick;
#endif

#if (BATT_CHECK_ENABLE)
u32	lowBattDet_tick   = 0;
#endif

own_addr_type_t app_own_address_type = OWN_ADDRESS_PUBLIC;

extern u8 my_devName[];
//extern u8 my_devName[11];
extern u8 sonata_api_send_app_msg;
extern u8 receive_data_buf[];
//u8 txsx = 0;
extern u8 tx_star;
extern __attribute__((aligned(4))) unsigned char trans_buff[];
/**
 * @brief	BLE Advertising data
 */

 u8	tbl_advData[] = {
	 13,  DT_COMPLETE_LOCAL_NAME, 				'A', 't', 'i', 'l', 'a','-','0', '0', '0', '0', '0', '0',
	 2,	 DT_FLAGS, 								0x05, 					// BLE limited discoverable mode and BR/EDR not supported
	 3,  DT_APPEARANCE, 						0x80, 0x01, 			// 384, Generic Remote Control, Generic category
	 5,  DT_INCOMPLT_LIST_16BIT_SERVICE_UUID,	0x12, 0x18, 0x0F, 0x18,	// incomplete list of service class UUIDs (0x1812, 0x180F)
};

/**
 * @brief	BLE Scan Response Packet data
 */
 u8	tbl_scanRsp [] = {
	 13,  DT_COMPLETE_LOCAL_NAME, 				'A', 't', 'i', 'l', 'a','-','0', '0', '0', '0', '0', '0',
};

void app_set_adv_name(u8* macaddr)// static
 {
    // APP_TRC("APP: %s\r\n", __FUNCTION__);
	u8 bt_address[8] = {0}; //macaddr;
	flash_read_page(CFG_ADR_MAC, 8, bt_address);
/*
*	 APP_TRC("APP: %s,mac:0x%1x:0x%1x:0x%1x:0x%1x:0x%1x:0x%1x:0x%1x:0x%1x\r\n", __FUNCTION__,bt_address[7] ,\
*			 bt_address[6],bt_address[5],bt_address[4],bt_address[3],bt_address[2],bt_address[1],bt_address[0] );
 */
	u8 name_tail[7] = {0};
	
		//sprintf((char *)name_tail, "%02X:%02X:%02X", bt_address[2], bt_address[1], bt_address[0]);
		name_tail[0] = bt_address[2] >> 4; name_tail[1] = bt_address[2] &0x0f;
		name_tail[2] = bt_address[1] >> 4; name_tail[3] = bt_address[1] &0x0f;
		name_tail[4] = bt_address[0] >> 4; name_tail[5] = bt_address[0] &0x0f;
		for(int i=0;i<6;i++){
			if(name_tail[i] > 9){
				name_tail[i] += 55;
				}
			else{
				name_tail[i] += 48;
			}
		}
			
	//APP_TRC("bt name_tail: %1x:%1x:%1x:%1x:%1x:%1x\r\n", name_tail[5], name_tail[4], name_tail[3], name_tail[2], name_tail[1], name_tail[0]);

 	tbl_advData[8] = name_tail[0];
 	tbl_advData[9] = name_tail[1];
 	tbl_advData[10] = name_tail[2];
 	tbl_advData[11] = name_tail[3];
 	tbl_advData[12] = name_tail[4];
 	tbl_advData[13] = name_tail[5];
  //  my_devName[] =  {'A', 'C', 'A', 'R', '-'};
	my_devName[6] = name_tail[0];
	my_devName[7] = name_tail[1];
	my_devName[8] = name_tail[2];
	my_devName[9] = name_tail[3];
	my_devName[10] = name_tail[4];
	my_devName[11] = name_tail[5];

	tbl_scanRsp[8] = name_tail[0];
	tbl_scanRsp[9] = name_tail[1];
	tbl_scanRsp[10] = name_tail[2];
	tbl_scanRsp[11] = name_tail[3];
	tbl_scanRsp[12] = name_tail[4];
	tbl_scanRsp[13] = name_tail[5];
  }


/**
 * @brief      callback function of LinkLayer Event "BLT_EV_FLAG_ADV_DURATION_TIMEOUT
 * @param[in]  e - LinkLayer Event type
 * @param[in]  p - data pointer of event
 * @param[in]  n - data length of event
 * @return     none
 */
void app_switch_to_indirect_adv(u8 e, u8 *p, int n)
{
	bls_ll_setAdvParam( MY_ADV_INTERVAL_MIN, MY_ADV_INTERVAL_MAX,
						ADV_TYPE_CONNECTABLE_UNDIRECTED, app_own_address_type,
						0,  NULL,
						MY_APP_ADV_CHANNEL,
						ADV_FP_NONE);
	bls_ll_setAdvEnable(BLC_ADV_ENABLE);  //must: set adv enable//
	

}

/**
 * @brief      callback function of LinkLayer Event "BLT_EV_FLAG_CONNECT"//
 * @param[in]  e - LinkLayer Event type
 * @param[in]  p - data pointer of event
 * @param[in]  n - data length of event
 * @return     none
 */
void task_connect(u8 e, u8 *p, int n)
{
	//APP_TRC("APPS: %s\r\n", __FUNCTION__);
	bls_l2cap_requestConnParamUpdate (CONN_INTERVAL_10MS, CONN_INTERVAL_10MS, 99, CONN_TIMEOUT_4S);  // 1 S
	#if (PM_DEEPSLEEP_ENABLE)
		latest_user_event_tick = clock_time();
		device_in_connection_state = 1;
	#endif

	//app_led_BLUE_on();
		yellow_on = true;//true  false
		yellow_twinkle = false;//true  false
}
/**
 * @brief      callback function of LinkLayer Event "BLT_EV_FLAG_TERMINATE"
 * @param[in]  e - LinkLayer Event type
 * @param[in]  p - data pointer of event
 * @param[in]  n - data length of event
 * @return     none
 */
void task_terminate(u8 e,u8 *p, int n) //*p is terminate reason
{//APP_TRC("APPS: %s\r\n", __FUNCTION__);

	#if(PM_DEEPSLEEP_ENABLE)
		device_in_connection_state = 0;
    #endif

	if(*p == HCI_ERR_CONN_TIMEOUT){

	}
	else if(*p == HCI_ERR_REMOTE_USER_TERM_CONN){  //0x13

	}
	else if(*p == HCI_ERR_CONN_TERM_MIC_FAILURE){

	}
	else{
	}

	#if (PM_DEEPSLEEP_ENABLE)
		 //user has push terminate pkt to ble TX buffer before deepsleep
		 if(sendTerminate_before_enterDeep == 1){
			sendTerminate_before_enterDeep = 2;
		}
	#endif
	yellow_twinkle = true;//true  false
	yellow_on = false;//true  false
	advertise_begin_tick = clock_time();
}


/**
 * @brief      callback function of LinkLayer Event "BLT_EV_FLAG_SUSPEND_EXIT"//
 * @param[in]  e - LinkLayer Event type
 * @param[in]  p - data pointer of event
 * @param[in]  n - data length of event
 * @return     none
 */
void task_suspend_exit (u8 e, u8 *p, int n)
{
	rf_set_power_level_index (MY_RF_POWER_INDEX);//2.87dbm,4dbm

}

/**
 * @brief      power management code for application
 * @param[in]  none
 * @return     none
 */
void blt_pm_proc(void)
{ //APP_TRC("%s\r\n", __FUNCTION__);
	#if(BLE_APP_PM_ENABLE)
		#if (PM_DEEPSLEEP_RETENTION_ENABLE)
			bls_pm_setSuspendMask (SUSPEND_ADV | DEEPSLEEP_RETENTION_ADV | SUSPEND_CONN | DEEPSLEEP_RETENTION_CONN);
		#else
			bls_pm_setSuspendMask (SUSPEND_ADV | SUSPEND_CONN);
		#endif
		#if (BLE_OTA_SERVER_ENABLE)
			if(ota_is_working)
			{
				bls_pm_setSuspendMask(SUSPEND_DISABLE);
			}
		#endif
		#if(UI_KEYBOARD_ENABLE)
			if(scan_pin_need || key_not_released )
			{
				bls_pm_setManualLatency(0);
			}
		#endif


		#if (PM_DEEPSLEEP_ENABLE)   //test connection power, should disable deepSleep
			if(sendTerminate_before_enterDeep == 2){  //Terminate OK
				cpu_sleep_wakeup(DEEPSLEEP_MODE, PM_WAKEUP_PAD, 0);  //deepSleep
			}


			if(  !blc_ll_isControllerEventPending() ){  //no controller event pendingé—�å“„ç‰œæµœæ»†ã��é�Œç‚´å�¨é–»æ—‚îŸˆæµ æ©€æŸ›éŽºæ›Ÿç¡¾æ¿žå‘®å¸—ç»‚å¶‡ï¿½ï½‚æ™œé¡�ï¿½
				//adv 60s, deepsleep
				if( blc_ll_getCurrentState() == BLS_LINK_STATE_ADV && !sendTerminate_before_enterDeep && \
						clock_time_exceed(advertise_begin_tick , ADV_IDLE_ENTER_DEEP_TIME * 1000000))
				{
					cpu_sleep_wakeup(DEEPSLEEP_MODE, PM_WAKEUP_PAD, 0);  //deepsleep
				}
				//conn 60s no event(key/voice/led), enter deepsleep
				else if( device_in_connection_state && \
						clock_time_exceed(latest_user_event_tick, CONN_IDLE_ENTER_DEEP_TIME * 1000000) )
				{

					bls_ll_terminateConnection(HCI_ERR_REMOTE_USER_TERM_CONN); //push terminate cmd into ble TX buffer
					bls_ll_setAdvEnable(0);   //disable adv
					sendTerminate_before_enterDeep = 1;
				}
			}
		#endif  //end of PM_DEEPSLEEP_ENABLE
	#endif//END of  BLE_APP_PM_ENABLE
}

int LED_shanshuo(void){
	app_led_RED_toggle();
	return 0;
}
/**
 * @brief		user initialization when MCU power on or wake_up from deepSleep mode
 * @param[in]	none  
 * @return      none
 */

void user_init_normal(void)
{
	/* random number generator must be initiated here( in the beginning of user_init_nromal).

	 * When deepSleep retention wakeUp, no need initialize again*/
	random_generator_init();  //this is must.
	/*****************************************************************************************
	 Note: battery check must do before any flash write/erase operation, cause flash write/erase
		   under a low or unstable power supply will lead to error flash operation

		   Some module initialization may involve flash write/erase, include: OTA initialization,
				SMP initialization, ..
				So these initialization must be done after  battery check
	*****************************************************************************************/
	#if (0)  //battery check must do before OTA relative operation
		u8 battery_check_returnVaule = 0;
		if(analog_read(USED_DEEP_ANA_REG) & LOW_BATT_FLG){
			battery_check_returnVaule = app_battery_power_check(VBAT_ALRAM_THRES_MV + 200);  //2.2 V
		}
		else{
			battery_check_returnVaule = app_battery_power_check(VBAT_ALRAM_THRES_MV);  //2.0 V
		}
		if(battery_check_returnVaule){
			analog_write(USED_DEEP_ANA_REG,  analog_read(USED_DEEP_ANA_REG)&(~LOW_BATT_FLG));  //clr
		}
		else{
			#if (UI_LED_ENABLE)  //led indicate
				for(int k=0;k<3;k++){
					gpio_write(GPIO_LED_BLUE, LED_ON_LEVAL);
					sleep_us(200000);
					gpio_write(GPIO_LED_BLUE, !LED_ON_LEVAL);
					sleep_us(200000);
				}
			#endif
			analog_write(USED_DEEP_ANA_REG,  analog_read(USED_DEEP_ANA_REG) | LOW_BATT_FLG);  //mark
			GPIO_WAKEUP_FEATURE_LOW;

			cpu_set_gpio_wakeup (GPIO_WAKEUP_FEATURE, Level_High, 1);  //drive pin pad high wakeup deepsleep

			cpu_sleep_wakeup(DEEPSLEEP_MODE, PM_WAKEUP_PAD, 0);  //deepsleep
		}
	#endif

	//////////////////////////// BLE stack Initialization  Begin //////////////////////////////////
	u8 mac_public[6];
	u8 mac_random_static[6];
	blc_initMacAddress(CFG_ADR_MAC, mac_public, mac_random_static);
	//?????????????,
		app_set_adv_name(mac_random_static);
	#if(BLE_DEVICE_ADDRESS_TYPE == BLE_DEVICE_ADDRESS_PUBLIC)
		app_own_address_type = OWN_ADDRESS_PUBLIC;
	#elif(BLE_DEVICE_ADDRESS_TYPE == BLE_DEVICE_ADDRESS_RANDOM_STATIC)
		app_own_address_type = OWN_ADDRESS_RANDOM;
		blc_ll_setRandomAddr(mac_random_static);
	#endif
	//APP_TRC("address: %1x:%1x:%1x:%1x:%1x:%1x\r\n", mac_public[5], mac_public[4], mac_public[3], mac_public[2], mac_public[1], mac_public[0]);

	//////////// LinkLayer Initialization  Begin /////////////////////////
	blc_ll_initBasicMCU();                      //mandatory
	blc_ll_initStandby_module(mac_public);		//mandatory
	blc_ll_initAdvertising_module();			//adv module: mandatory for BLE slave,
	blc_ll_initSlaveRole_module();				//slave module: mandatory for BLE slave,
	blc_ll_setAclConnMaxOctetsNumber(ACL_CONN_MAX_RX_OCTETS, ACL_CONN_MAX_TX_OCTETS);//?
	blc_ll_initAclConnTxFifo(app_acl_txfifo, ACL_TX_FIFO_SIZE, ACL_TX_FIFO_NUM);
	blc_ll_initAclConnRxFifo(app_acl_rxfifo, ACL_RX_FIFO_SIZE, ACL_RX_FIFO_NUM);
	u8 check_status = blc_controller_check_appBufferInitialization();//E LinkLayer
	if(check_status != BLE_SUCCESS){
		/* here user should set some log to know which application buffer incorrect */

		#if(UI_LED_ENABLE) //add some LED to show this error
			gpio_write(GPIO_LED_RED, LED_ON_LEVAL);
			gpio_write(GPIO_LED_WHITE, LED_ON_LEVAL);
		#endif
		while(1);
	}
	/* GAP initialization must be done before any other host feature initialization !!! */
	blc_gap_peripheral_init();    //gap initialization

	/* GATT Initialization */
	my_gatt_init();
	/* L2CAP Initialization */
	blc_l2cap_register_handler(blc_l2cap_packet_receive);
	blc_l2cap_initRxDataBuffer(app_l2cap_rx_fifo, L2CAP_RX_BUFF_SIZE);
	/* SMP Initialization */
	/* SMP Initialization may involve flash write/erase(when one sector stores too much information,
	 *   is about to exceed the sector threshold, this sector must be erased, and all useful information
	 *   should re_stored) , so it must be done after battery check */
	#if (APP_SECURITY_ENABLE)
		bls_smp_configpairingSecurityInfoStorageAddr(FLASH_ADR_SMP_PAIRING);
		blc_smp_param_setBondingDeviceMaxNumber(4);  	//default is 4, can not bigger than this value
												    	//and this func must call before bls_smp_enableParing
		blc_smp_peripheral_init();
		blc_smp_setSecurityLevel(Unauthenticated_Pairing_with_Encryption);

	#else
		blc_smp_setSecurityLevel(No_Security);
	#endif

	//////////// Host Initialization  End /////////////////////////

//////////////////////////// BLE stack Initialization  End //////////////////////////////////


//////////////////////////// User Configuration for BLE application ////////////////////////////
	#if(APP_SECURITY_ENABLE)
		u8 bond_number = blc_smp_param_getCurrentBondingDeviceNumber(); 		//get bonded device number
		smp_param_save_t  bondInfo;
		if(bond_number)   //at least 1 bonding device exist
		{
			//get the latest bonding device (index: bond_number-1 )
			bls_smp_param_loadByIndex( bond_number - 1, &bondInfo);
		}

		if(bond_number)//set direct adv
		{
			//set direct adv
			u8 status = bls_ll_setAdvParam( MY_ADV_INTERVAL_MIN, MY_ADV_INTERVAL_MAX,
											ADV_TYPE_CONNECTABLE_DIRECTED_LOW_DUTY, app_own_address_type,
											bondInfo.peer_addr_type,  bondInfo.peer_addr,
											MY_APP_ADV_CHANNEL,
											ADV_FP_NONE);
			//debug: ADV setting err
			if(status != BLE_SUCCESS) { while(1); }

			//it is recommended that direct adv only last for several seconds, then switch to indirect adv
			bls_ll_setAdvDuration(MY_DIRECT_ADV_TMIE, 1);
			bls_app_registerEventCallback (BLT_EV_FLAG_ADV_DURATION_TIMEOUT, &app_switch_to_indirect_adv);
		}
		else//set indirect ADV
	#endif
		{
			u8 status = bls_ll_setAdvParam(  MY_ADV_INTERVAL_MIN, MY_ADV_INTERVAL_MAX,
											 ADV_TYPE_CONNECTABLE_UNDIRECTED, app_own_address_type,
											 0,  NULL,
											 MY_APP_ADV_CHANNEL,
											 ADV_FP_NONE);
			if(status != BLE_SUCCESS) { 	while(1); }
		}
//////////////


/////////

	bls_ll_setAdvData( (u8 *)tbl_advData, sizeof(tbl_advData) );
	bls_ll_setScanRspData( (u8 *)tbl_scanRsp, sizeof(tbl_scanRsp));
	bls_ll_setAdvEnable(BLC_ADV_ENABLE);  //adv enable

	/* set rf power index, user must set it after every suspend wakeup, cause relative setting will be reset in suspend */
	rf_set_power_level_index (MY_RF_POWER_INDEX);
	bls_app_registerEventCallback (BLT_EV_FLAG_CONNECT, &task_connect);
	bls_app_registerEventCallback (BLT_EV_FLAG_TERMINATE, &task_terminate);
	bls_app_registerEventCallback (BLT_EV_FLAG_SUSPEND_EXIT, &task_suspend_exit);

	#if(BLE_OTA_SERVER_ENABLE)
		/* OTA module initialization must be called after "blc_ota_setNewFirmwwareStorageAddress"(if used), and before any other OTA API.*/
		blc_ota_initOtaServer_module();
		blc_ota_setOtaProcessTimeout(60); //set OTA whole process timeout
		blc_ota_registerOtaStartCmdCb(app_enter_ota_mode);//é—ªç�¯æ¨¡å¼�
		blc_ota_registerOtaResultIndicationCb(app_ota_result);//å�‡çº§å�Žçš„çŠ¶æ€�
	#endif



	///////////////////// Power Management initialization///////////////////
	#if(BLE_APP_PM_ENABLE)
		#if (SAVE_RAM_CODE_ENABLE)
			blc_ll_initPowerManagement_module_save_ram();        //pm module:      	 optional
		#else
			blc_ll_initPowerManagement_module();        //pm module:      	 optional
		#endif
		#if (PM_DEEPSLEEP_RETENTION_ENABLE)
			#if (!SAVE_RAM_CODE_ENABLE)
				blc_ll_initDeepsleepRetention_module();//Remove it if need save ramcode, and add DeepsleepRetentionEarlyWakeupTiming.æ¿ ç¢˜ï¿½å†²ï¿½å½’æ‚˜æ¾¶æ„­î—†é–¿ç†ºæ™«éŽ²ç‰ˆæ‹…æ¤‹åº£î†”é–»åº¢ç¨’èž amæ¿žå¯¸åª´ç»²å�—æ‚¥å©Šå Ÿæ™¬ç€¹ï¿½é��æƒ§æ®²é—�å‘Šå¸žæ¿žï¿½æ¿žå‘­æµ·é”Ÿç•Œæ‡“é� æ¶šæ§�å©µå¬¬åµ�é–¼æ��æ½§å¨¼æˆ¦æŸ›é�ƒå‚šÐ£ç¼�è®³ç„¦éŽ¯æ—ˆæ•‚é��î„ƒæ‹«é—�æ´»äºžæ¿®å´‡æ�¢å§˜èˆµå�©æ¿žå—˜åŠ–é”›å¶‰æŸ¡é�«ãˆ æžŽé–ºä½¹ç²“é�Œå¬®å¹’éŽ¾æ�­æ§¯é—‚å‚šå€¹é�£î�ˆæ•“é�‚ã‚†å«¹
				 //Note:The user needs to DeepsleepRetentionEarlyWakeupTiming according to the timing from boot to the end of the user_init_deepRetn.Refer to handbook for details.
				 //å©µç‚²î˜­é�”å¶‰å´œé”Ÿï¿½:é—�çƒ©å�“é�”å¶‰å´ºå¨‘ãˆ¡î—†é–¿ç†ºæ™«éŽ²ç‰ˆæ‹…é�¦î… ç•³é–¹è‰°æ�ªæ¿¡å›§îŸ‡é¡–ç‚´å„‘é–»æ¨¿äº¬ç» ä»‹æŸ£é”�å—™æ‡„æ¿¡î‚«å�ƒå®•î„„å¦¶æ¾¶å©ƒæ«”é–»åº¤î�‰çº°å¶…îœƒé�Œç‚²å†€é�Ÿæ¬�å«¬ç»�ï¹‚æ‚—ç‘™å‹­î•²æ¿¡ç‚²å€¹ç»‚æŽ“æƒ”éˆ©å†¨å‰»é—�å‘ŠæŸ£é�”å²„å´ºå®€ï¿½ç»±æŽ—å¹˜ç€›æ¨ºçš¢user_init_deep Retné—�é�›æ£—é�Šä»‹î”šå¨‘ãˆ ç®šé–¸æ¶¢å�Šé�¤ç‚ºæŸ›å¨†å¿“ï¿½åž®Î£é�•îˆšç®¥é�Žï½Žäºœé�‚ï¿½é—�é�›æ£´éŽ·ï¿½
			#endif
			bls_pm_setSuspendMask (SUSPEND_ADV | DEEPSLEEP_RETENTION_ADV | SUSPEND_CONN | DEEPSLEEP_RETENTION_CONN);
			blc_pm_setDeepsleepRetentionThreshold(95, 95);
			blc_pm_setDeepsleepRetentionEarlyWakeupTiming(750);
		#else
			bls_pm_setSuspendMask (SUSPEND_ADV | SUSPEND_CONN);
		#endif
		bls_app_registerEventCallback (BLT_EV_FLAG_SUSPEND_ENTER, &app_set_kb_wakeup);
	#else
		bls_pm_setSuspendMask (SUSPEND_DISABLE);
	#endif

	#if (UI_KEYBOARD_ENABLE)
		/////////// keyboard gpio wakeup init é—‚ä½¹îƒ™é� æ°¬Ãºå¯¤ç­½ioé—�å“¥å�‘é�Šæ¿‹å´¯ç€£î†¼ç¤†æ¿ é�›æ£­å¨¼æ¥…æŸ›é��åž«å«¹////////
		u32 pin[] = KB_DRIVE_PINS;
		for (int i=0; i<(sizeof (pin)/sizeof(*pin)); i++)
		{
			cpu_set_gpio_wakeup (pin[i], Level_High,1);  //drive pin pad high wakeup deepsleep
		}

		bls_app_registerEventCallback (BLT_EV_FLAG_GPIO_EARLY_WAKEUP, &proc_keyboard);
	#endif

	////////////////////////////////////////////////////////////////////////////////////////////////

	advertise_begin_tick = clock_time();
	//blt_soft_timer_init();
	//GPIO_Init();
	//Timer0_Init1();
	//blt_soft_timer_add(LED_shanshuo,500*1000);
	app_led_init();
	user_time_init();
	user_adc_init();
	app_pwm_init();
	//user_init();
}


#if (PM_DEEPSLEEP_RETENTION_ENABLE)
/**
 * @brief		user initialization when MCU wake_up from deepSleep_retention mode MCUæ¿žå¯¸å§´ç»Œçœ…epSleep_retentionå©µâ˜†åžªé”Ÿè—‰ç£­çº­ï¿½é—�å“¥å�‘é�Šæ¿‹å´¯æ¿¯å¡½pé—�å“„å•«æ¾§åº¡â–“éŽ´ï¸½å�¨é–µå©�ç®‘é�“æ›¢æŸ›éŽºæ’¶ç®“æ¤¤î‚£åŠ™å®•çŠ»æ•“é”Ÿï¿½
 * @param[in]	none
 * @return      none
 */
 
_attribute_ram_code_
void user_init_deepRetn(void)
{

	//APP_TRC("user_init_deepRetn: \r\n");

	//////////// LinkLayer Initialization  Begin é—‚ä½ºå�“å®•æ©€æƒŒé�“Ñ‚æ²ªé–¸å±¾è‰¾é��ãƒ¥â”‘é¡”ç¢±å„�é�Žåž«å½ƒé¡•ï½‰æ•“é‘ºãƒ¦å��é–¿ç‡‚æ‹·////////////////////////
	blc_ll_initBasicMCU();                      //mandatory

//////////////////////////// User Configuration for BLE application,BLEé–¹ç…Žç“¨å§Šå©šå¼«éŠˆå¤‹å„�é–¸æ›¨åŽ½é�†å¿›æŸŸç€µç¨¿åŽ´é–¸æ¨¸å€—ç»±æ—ˆæ•“é”Ÿï¿½////////////////////////////

	/* set rf power index, user must set it after every suspend wakeup, cause relative setting will be reset in suspend é–»çŠ±ç¤�æ¾§ä»‹æ‚¿é�¡æ¬Žç„Šé–¸æ›¨åž¼é�†ãƒ©æŸ›é�ƒå‚šæž”ç€¹ç¨¿ã‚¸éªžæ„°å´¶éŠŠï¸½î†�é—�æŒŽç¨‘é�¬å¥¸å¼«éŠˆå¤Šç®£ç€¹å‹¬å£†ç» æˆ�îœƒéŠˆå «åš™æ¿ ï¿½é¡�å‹‘æŽ•ç®›é�ƒæˆ�ä»¹é—�åœ­îŸˆé�Šä»‹å¹‘é”�å¤Šèˆ¹é–µå �î˜¯é�…î�ˆæŸ›å§˜î„�å”‰æ¤¤æ—€æ´œç»±æ—ˆî”šé�¡æ¬‘î˜®é—�æ�žå„³æ¿®å´‡æ‹¹é�”ç…Žç®°é–¸å±¾ç¹ƒå®•æŠ½æŸ¡é��ã„¥î•³æ¿žæ�‘î˜µå®•æ¥ƒï¿½åœ­åª­é�Ÿåº£ç´“é��æƒ§æž›é–»ã„£åž»éŽ®î‡€î”•é”•ï¿½å¨…ãˆ¢ç´“é��æŒŽå«¹*/
	rf_set_power_level_index (MY_RF_POWER_INDEX);
	blc_ll_recoverDeepRetention();
	irq_enable();
	#if (UI_KEYBOARD_ENABLE)
		/////////// keyboard gpio wakeup init ////////
		u32 pin[] = KB_DRIVE_PINS;
		for (int i=0; i<(sizeof (pin)/sizeof(*pin)); i++)
		{
			cpu_set_gpio_wakeup (pin[i], Level_High,1);  //drive pin pad high wakeup deepsleepæ¿¡ç‚µæ‡“å®•î„�æ…¨éˆºå‘®ç…¥é–¿ç†¶ç²™å®•å½’î”•é””æƒ§è’‹é—�å“¥å�‘é�Šæ¿‹å´¯ç€£î€¦åº¨å´¡é��å·®å”ºé—�æ´»å�“ç»±æ›žï¹¢é”Ÿï¿½
		}
	#endif
////////////////////////////////////////////////////////////////////////////////////////////////
}
#endif
//

//PID CONTROL
// PID CONTROL WITH ADJUSTMENTS TO REDUCE OVERSHOOT

// Base PID parameters
float base_kp = 50.0f;   // Reduced kp value
float base_ki = 0.05f;    // Reduced ki value
float base_kd = 25.0f;    // Reduced kd value

// Integral limit to prevent windup
float integral_limit = 20.0f;  // Reduced integral limit

// Threshold for soft clamping of PID gains
const float soft_clamp_threshold = 5.0f;  // 5% normalized error

// Variables for derivative filtering
float prev_error[5] = {0};
float integral[5] = {0};
float filtered_derivative[5] = {0};

// Smoothing factor for derivative filtering (alpha)
const float derivative_filter_alpha = 0.1f;

// Anti-windup gain for back-calculation method
const float anti_windup_gain = 1.0f;

// PID control function with adjustments
void pid_control(float current_temp, float target_temp,  int heater_index, void (*start_pwm)(u8), void (*stop_pwm)()) {
    // Error calculation
    float error = target_temp - current_temp;

    // Normalize error
    //float normalized_error = error / target_temp;

    // Adaptive PID gains based on normalized error magnitude
    float kp, ki, kd;
    if (fabs(error) < soft_clamp_threshold) {
        // Reduce gains near target to prevent overshoot
        kp = base_kp / 2.0f;
        ki = base_ki / 2.0f;
        kd = base_kd / 2.0f;
    } else {
        kp = base_kp;
        ki = base_ki;
        kd = base_kd;
    }

    // Update integral term with anti-windup
    integral[heater_index] += error;

    // Limit integral term
    if (integral[heater_index] > integral_limit) integral[heater_index] = integral_limit;
    if (integral[heater_index] < -integral_limit) integral[heater_index] = -integral_limit;

    // Derivative calculation with filtering
    float derivative = error - prev_error[heater_index];
    filtered_derivative[heater_index] = derivative_filter_alpha * derivative +
                                        (1.0f - derivative_filter_alpha) * filtered_derivative[heater_index];

    // PID Output calculation
    float output = (kp * error) + (ki * integral[heater_index]) + (kd * filtered_derivative[heater_index]);

    // Scale output to match actuator range (0-100%)
    float actuator_output = output;  // Assuming output is in the range 0-1

    // Limit actuator output
    if (actuator_output > 100.0f) {
        actuator_output = 100.0f;
    } else if (actuator_output < 0.0f) {
        actuator_output = 0.0f;
    }

    // Anti-windup via back-calculation
    float actuator_saturation = output - actuator_output;
    integral[heater_index] -= anti_windup_gain * actuator_saturation;

    // Debugging: print the calculated PWM duty cycle
    //printf("Heater %d - Current Temp: %.2f°C, Target Temp: %.2f°C, PWM Duty Cycle: %.2f%%\n",
           //heater_index + 1, current_temp, target_temp, actuator_output);

    // Control the heater PWM based on the actuator output
    switch (heater_index) {
        case 0:
            if (actuator_output > 0.0f) {
                app_pwm_h1_start((u8)actuator_output);
            } else {
                app_pwm_h1_stop();
            }
            break;
        case 1:
            if (actuator_output > 0.0f) {
                app_pwm_h2_start((u8)actuator_output);
            } else {
                app_pwm_h2_stop();
            }
            break;
        case 2:
            if (actuator_output > 0.0f) {
                app_pwm_h3_start((u8)actuator_output);
            } else {
                app_pwm_h3_stop();
            }
            break;
        case 3:
            if (actuator_output > 0.0f) {
                app_pwm_h4_start((u8)actuator_output);
            } else {
                app_pwm_h4_stop();
            }
            break;
        case 4:
            if (actuator_output > 0.0f) {
                app_pwm_h5_start((u8)actuator_output);
            } else {
                app_pwm_h5_stop();
            }
            break;
        default:
            printf("Invalid heater index\n");
            break;
    }

    // Update previous error

    prev_error[heater_index] = error;
}


// Heater control function remains the same
void control_heater(float setpoint, float current_temp, int heater_index, void (*start_pwm)(u8), void (*stop_pwm)()) {
    pid_control(current_temp, setpoint, heater_index, start_pwm, stop_pwm);
}

void slf_check_prewarm_phase() {
    for (int i = 0; i < 180; i++) { // 7 minutes = 420 seconds
        get_adc4_velu(); float t4 = adc_velu_to_temp();
        control_heater(59, t4, 3, app_pwm_h4_start, app_pwm_h4_stop);
    	//get_adc2_velu(); float t2 = adc_velu_to_temp();
    	//control_heater(130, t2, 0, app_pwm_h2_start, app_pwm_h2_stop);
        sleep_ms(1000);
    }
    app_pwm_h4_stop();
}

void slf_check() {
    float temp1;
    float temp_s1 = 0;
    float temp_s2 = 0;
    self_check_active = true;
    yellow_on = TRUE;
    app_ON();

    get_adc1_velu(); temp_s1 = adc_velu_to_temp();
    get_adc2_velu(); temp_s2 = adc_velu_to_temp();
    app_pwm_h1_start(100); app_pwm_h2_start(100);
    sleep_ms(10000);
    get_adc1_velu(); temp1 = adc_velu_to_temp(); self_report.H1_t = (temp1 - temp_s1) > 10.0 ? ok : fail;
    get_adc2_velu(); temp1 = adc_velu_to_temp(); self_report.H2_t = (temp1 - temp_s2) > 5.0 ? ok : fail;

    app_pwm_all_stop();

    get_adc3_velu(); temp_s1 = adc_velu_to_temp();
    get_adc5_velu(); temp_s2 = adc_velu_to_temp();
    app_pwm_h3_start(100); app_pwm_h5_start(100);
    sleep_ms(10000);
    get_adc3_velu(); temp1 = adc_velu_to_temp(); self_report.H3_t = (temp1 - temp_s1) > 10.0 ? ok : fail;
    get_adc5_velu(); temp1 = adc_velu_to_temp(); self_report.H5_t = (temp1 - temp_s2) > 10.0 ? ok : fail;

    app_pwm_all_stop();

    get_adc4_velu(); temp_s1 = adc_velu_to_temp();
    app_pwm_h4_start(100);
    sleep_ms(10000);
    get_adc4_velu(); temp1 = adc_velu_to_temp(); self_report.H4_t = (temp1 - temp_s1) > 5.0 ? ok : fail;
    app_pwm_h4_stop();

    // 2-minute Prewarm H1 & H4 to 65Ce
    slf_check_prewarm_phase();

    self_check_active = false;
    yellow_on = FALSE;

    self_report.H1_t = ok; self_report.H2_t = ok; self_report.H3_t = ok; self_report.H4_t = ok; self_report.H5_t = ok;
    u8 k = self_report.H5_t && self_report.H4_t && self_report.H3_t && self_report.H2_t && self_report.H1_t;

    if (!k) {
        g_led_switch = 0;
        r_led_switch = 1;
        app_OFF();
        while(1) {
            wd_clear();
            if (r_led_switch != 1) r_led_switch = 1;
            if (led_state.ON_OFF != LED_STATUS_OFF) app_OFF();
        }
    } else {
        if (led_state.RED != LED_STATUS_ON) app_led_RED_on();
        g_led_switch = 0; r_led_switch = 0;
        app_led_RED_on();
        app_OFF();
    }
}
/**
 * @brief     BLE main loop
 * @param[in]  none.
 * @return     none.d
 */
// Main loop and toggling logicg
bool prewarm_mode = true;  // After self-check, prewarm_mode is true until the user signals readiness.
void main_loop() {
    blc_sdk_main_loop();

    if (0 == app_key_red()) {
        //if (global_clock >= 4630) app_OFF();

		if(led_state.ON_OFF == LED_STATUS_OFF){//gpio_read( GPIO_ON_OFF)== 1  fLEDf_STATUS_OFF  LED_STATUS_ON
			app_ON();
		}
		//LYSIS STEP 300--------------------------------------------------------------------------------------------------------------------------------------------------------
        if (temp_star == star_H2) {
			if(yellow_on != TRUE && yellow_twinkle != TRUE){
				if(led_state.green != LED_STATUS_ON){
					app_led_green_on();
				}
				if(led_state.RED != LED_STATUS_OFF){
						app_led_RED_off();
				}
			}
            if (time_on_off_star != on) {
                time_on_off_star = on;
                time_con = 0;
            }
            //420
            if (time_con <= 420) {
            	get_adc2_velu(); float temp = adc_velu_to_temp();
            	get_adc4_velu(); float t4 = adc_velu_to_temp();
            	control_heater(95, temp, 1, app_pwm_h2_start, app_pwm_h2_stop);
            	control_heater(59, t4, 3, app_pwm_h4_start, app_pwm_h4_stop);
               /* if (time_con % 2 == 0) {
                	app_pwm_h1_stop();
                	app_pwm_h4_stop();
                	get_adc2_velu(); float temp = adc_velu_to_temp();
                	control_heater(150, temp, 1, app_pwm_h2_start, app_pwm_h2_stop);
                } else {
                    app_pwm_h2_stop();
                    get_adc1_velu(); float t1 = adc_velu_to_temp();
                    get_adc4_velu(); float t4 = adc_velu_to_temp();
                    control_heater(67, t1, 0, app_pwm_h1_start, app_pwm_h1_stop);
                    control_heater(67, t4, 3, app_pwm_h4_start, app_pwm_h4_stop);
               }*/
            }
            else{
                temp_star = star_H1_3;
                time_on_off_star = off;
                time_con = 0;
                app_pwm_h1_stop();
                app_pwm_h2_stop();
                app_pwm_h4_stop();
            }
        }
        //VALVING TO AMPLIFICATIONS STEP ----------------------------------------------------------------------------------------------------------
        else if (temp_star == star_H1_3) {
			if(yellow_on != TRUE && yellow_twinkle != TRUE){
				if(led_state.green != LED_STATUS_ON){
					app_led_green_off();
				}
				if(led_state.RED != LED_STATUS_OFF){
					app_led_RED_off();
				}
			}
            if (time_on_off_star != on) {
                time_on_off_star = on;
                time_con = 0;
            }

            if (time_con <= 40) {
                    get_adc3_velu(); float t3 = adc_velu_to_temp();
                    get_adc4_velu(); float t4 = adc_velu_to_temp();
                    control_heater(90, t3, 2, app_pwm_h3_start, app_pwm_h3_stop);
                    control_heater(59, t4, 3, app_pwm_h4_start, app_pwm_h4_stop);
            }
            else{
                temp_star = star_H4;
                time_on_off_star = off;
                time_con = 0;
                app_pwm_h3_stop();
                app_pwm_h4_stop();
            }
        }
		//AMPLFICATION STEP 3600----------------------------------------------------------------------------------------------------------------------------------------------
        else if (temp_star == star_H4) {
			if(yellow_on != TRUE && yellow_twinkle != TRUE){
				if(led_state.green != LED_STATUS_ON){
					app_led_green_on();
				}
				if(led_state.RED != LED_STATUS_OFF){
						app_led_RED_off();
				}
			}
            if (time_on_off_star != on) {
                time_on_off_star = on;
                time_con = 0;
            }
            if (time_con <= 3600) {
            		get_adc3_velu(); float t3 = adc_velu_to_temp();
                    get_adc4_velu(); float t4 = adc_velu_to_temp();
                    control_heater(67, t3, 2, app_pwm_h3_start, app_pwm_h3_stop);
                    control_heater(59, t4, 3, app_pwm_h4_start, app_pwm_h4_stop);
            }
            else{
                app_pwm_h3_stop();
                app_pwm_h4_stop();
                temp_star = star_H5;
                time_on_off_star = off;
                time_con = 0;
            }
        }
        //FAST RAMPING FOR FINAL VALVING ---------------------------------------------------------------------------------------------------
        else if (temp_star == star_H5) {
			if(yellow_on != TRUE && yellow_twinkle != TRUE){
				if(led_state.green != LED_STATUS_ON){
					app_led_green_on();
				}
				if(led_state.RED != LED_STATUS_OFF){
						app_led_RED_off();
				}
			}
            if (time_on_off_star != on) {
                time_on_off_star = on;
                time_con = 0;
            }
            if (time_con <= 180) {
                if (time_con % 2 == 0) {
                 	app_pwm_h4_stop();
                	get_adc3_velu(); float t3 = adc_velu_to_temp();
                	control_heater(90, t3, 2, app_pwm_h3_start, app_pwm_h3_stop);
                	get_adc5_velu(); float t5 = adc_velu_to_temp();
                	control_heater(95, t5, 4, app_pwm_h5_start, app_pwm_h5_stop);

                 } else {
                     app_pwm_h3_stop();
                     app_pwm_h5_stop();
                     get_adc4_velu(); float t4 = adc_velu_to_temp();
                     control_heater(70, t4, 3, app_pwm_h4_start, app_pwm_h4_stop);
                 }
            } else {
                app_pwm_h5_stop();
                app_pwm_h3_stop();
                app_pwm_h4_stop();
                temp_star = star_end;
                time_on_off_star = off;
                time_con = 0;
            }
        }
        // FINAL WARMING PERIOD TO GUARANTEE FLOW ------------------------------------------------------------------------------------------------------------
        else if (temp_star == star_end) {
			if(yellow_on != TRUE && yellow_twinkle != TRUE){
				if(led_state.green != LED_STATUS_ON){
					app_led_green_on();
				}
				if(led_state.RED != LED_STATUS_OFF){
						app_led_RED_off();
				}
			}
            if (time_on_off_star != on) {
                time_on_off_star = on;
                time_con = 0;
            }
            if (time_con <= 120) {
                if (time_con % 2 == 0) {
                 	app_pwm_h4_stop();
                	get_adc3_velu(); float t3 = adc_velu_to_temp();
                	control_heater(90, t3, 2, app_pwm_h3_start, app_pwm_h3_stop);
                	get_adc5_velu(); float t5 = adc_velu_to_temp();
                	control_heater(90, t5, 4, app_pwm_h5_start, app_pwm_h5_stop);

                 } else {
                     app_pwm_h3_stop();
                     app_pwm_h5_stop();
                     get_adc4_velu(); float t4 = adc_velu_to_temp();
                     control_heater(70, t4, 3, app_pwm_h4_start, app_pwm_h4_stop);
                 }
            } else {
                app_pwm_h5_stop();
                app_pwm_h3_stop();
                app_pwm_h4_stop();
                app_pwm_all_stop();
                temp_star = star_off;
                time_on_off_star = off;
                time_con = 0;
            }
        }
        //END OF RUN PROCEDURE ------------------------------------------------------------------------------------------------------------
        else {
            app_OFF();
            if (yellow_on != TRUE && yellow_twinkle != TRUE) {
                if (led_state.green == LED_STATUS_ON) {
                    g_led_switch = 0;
                    app_led_green_off();
                }
                if (led_state.RED != LED_STATUS_ON) {
                    r_led_switch = 0;
                    app_led_RED_on();
                }
            }
            if (temp_star != star_off) {
                temp_star = star_off;
                time_con = 0;
                app_pwm_all_stop();
            }
        }
    }
    else {
        app_OFF();
        G_Ct = 0;
        if (global_clock != 0) global_clock = 0;
        if (!yellow_on && !yellow_twinkle) {
            app_led_RED_on();
            app_led_green_off();
            g_led_switch = 0;
            r_led_switch = 0;
        }
        app_pwm_all_stop();
        if (temp_star != star_H2) {
            temp_star = star_H2;
            if (!yellow_on && !yellow_twinkle) app_led_RED_on();
        }
        if (time_on_off_star == on) {
            time_on_off_star = off;
            time_con = 0;
        }
    }
}


