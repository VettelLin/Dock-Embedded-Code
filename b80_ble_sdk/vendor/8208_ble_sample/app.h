/********************************************************************************************************
 * @file     app.h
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

#ifndef _APP_H
#define _APP_H

// enable hall sensor
//#define ENABLE_HALL_SENSOR
//
//#ifdef ENABLE_HALL_SENSOR
//#define SOFTWARE_VERSION "HS_B1601H_R00_20220103"
//#define HARDWARE_VESRION "HS_B1601H_H00"
//#else
//#define SOFTWARE_VERSION "HS_B1601_R00_20220103"
//#define HARDWARE_VESRION "HS_B1601_H00"
//#endif
//typedef enum{
//	}
typedef enum {
	star_H2,
	star_H1_3,
	star_cooling,
	star_H4,
	star_H5,
	star_H1_2,
	star_H3_4,
	star_H5_2,
	star_H1_2_2,
	star_H3_4_2,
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
 * @brief		user initialization when MCU power on or wake_up from deepSleep mode
 * @param[in]	none
 * @return      none
 */

void user_init_normal(void);
void slf_check(void);
void slf_check_prewarm_phase(void);
void slf_check_continue_prewarm(void);
/**
 * @brief		user initialization when MCU wake_up from deepSleep_retention mode
 * @param[in]	none
 * @return      none
 */
void user_init_deepRetn(void);

int LED_shanshuo(void);
/**
 * @brief     BLE main loop
 * @param[in]  none.
 * @return     none.
 */
void main_loop (void);


#endif /* APP_H_ */
