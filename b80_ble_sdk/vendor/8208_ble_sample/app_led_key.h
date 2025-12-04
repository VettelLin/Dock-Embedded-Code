/********************************************************************************************************
 * @file     app_led_key.h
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

#ifndef _APP_LED_KEY_H_
#define _APP_LED_KEY_H_

typedef enum
{
    LED_STATUS_ON,
    LED_STATUS_OFF
} led_state_t;

typedef struct
{
    led_state_t RED;
    led_state_t green;
    led_state_t ON_OFF;
} led_state_info_t;

extern led_state_info_t led_state;

//void app_led_BLUE_on(void);
//void app_led_BLUE_off(void);
//void app_led_BLUE_toggle(void);
void app_led_RED_on(void);
void app_led_RED_off(void);
void app_led_RED_toggle(void);
void app_led_green_on(void);
void app_led_green_off(void);
void app_led_green_toggle(void);
void app_led_init(void);
void app_led_all_off(void);
bool app_key_red(void);
void app_ON(void);
void app_OFF(void);
/**
 * @brief      this function is used to register the function for OTA start.
 * @param[in]  none
 * @return     none
 */
void app_enter_ota_mode(void);


/**
 * @brief       no matter whether the OTA result is successful or fail.
 *              code will run here to tell user the OTA result.
 * @param[in]   result    OTA result:success or fail(different reason)
 * @return      none
 */
void app_ota_result(int result);


#endif /*APP_LED_KEY_H_*/
