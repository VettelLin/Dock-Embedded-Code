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
#pragma once

#ifndef _APP_PWM_H_
#define _APP_PWM_H_

typedef enum
{
	PWM_STATUS_ON,
    PWM_STATUS_OFF
} PWM_state_t;

typedef struct
{
	PWM_state_t PWM1;
	PWM_state_t PWM2;
	PWM_state_t PWM3;
	PWM_state_t PWM4;
	PWM_state_t PWM5;
} PWM_state_info_t;

void app_pwm_init(void);

//void user_pwm_init(void);
void app_pwm_h1_start(u8 duty);
void app_pwm_h1_stop(void);
void app_pwm_h3_start(u8 duty);
void app_pwm_h3_stop(void);
void app_pwm_h2_start(u8 duty);
void app_pwm_h2_stop(void);
void app_pwm_h4_start(u8 duty);
void app_pwm_h4_stop(void);
void app_pwm_h5_start(u8 duty);
void app_pwm_h5_stop(void);
void app_pwm_all_stop(void);

#endif/*_APP_PWM_H_ */
