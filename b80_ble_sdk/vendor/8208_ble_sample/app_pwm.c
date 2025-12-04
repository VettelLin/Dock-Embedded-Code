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
#include "app_pwm.h"
#include "pwm.h"
#include "gpio.h"
//#include "app_buffer.h"

PWM_state_info_t PWM_state;
void app_pwm_init()
{	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
	pwm_set_clk(CLOCK_SYS_CLOCK_HZ, 3200000);//时钟
	gpio_set_func(PWM_OUT_1, PD2_FUNC);
	gpio_set_func(PWM_OUT_2, PD1_FUNC);
	gpio_set_func(PWM_OUT_3, PD0_FUNC);
	gpio_set_func(PWM_OUT_4, PC1_FUNC);
	gpio_set_func(PWM_OUT_5, PC0_FUNC);

	pwm_set_mode(PWM0_ID, PWM_NORMAL_MODE);
	}

void app_pwm_h1_start(u8 duty)
{	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
	pwm_set_cycle_and_duty(PWM5_ID, 100, duty);//周期为时钟的个数，占空比为高电位的时钟个数
	pwm_start(PWM5_ID);			//pwm1
	PWM_state.PWM1 = PWM_STATUS_ON;			//pwm1
	//APP_TRC("PD2,STAR PWM\r\n");
}
void app_pwm_h3_start(u8 duty)
{	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
	PWM_state.PWM3 = PWM_STATUS_ON;
	pwm_set_cycle_and_duty(PWM3_ID, 100, duty);//周期为时钟的个数，占空比为高电位的时钟个数
	pwm_start(PWM3_ID);			//pwm1
	//APP_TRC("PD0 STAR PWM\r\n");
}
void app_pwm_h1_stop(){
	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
		pwm_stop(PWM5_ID);
		PWM_state.PWM1 = PWM_STATUS_OFF;
}

void app_pwm_h3_stop(){
	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
		PWM_state.PWM3 = PWM_STATUS_OFF;
		pwm_stop(PWM3_ID);
}
void app_pwm_h2_start(u8 duty)
{	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
	PWM_state.PWM2 = PWM_STATUS_ON;
	pwm_set_cycle_and_duty(PWM4_ID, 100, duty);//周期为时钟的个数，占空比为高电位的时钟个数
	pwm_start(PWM4_ID);			//pwm1

	//APP_TRC("PD1 STAR PWM\r\n");
}

void app_pwm_h2_stop(){
	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
		pwm_stop(PWM4_ID);
		PWM_state.PWM2 = PWM_STATUS_OFF;
}
void app_pwm_h4_start(u8 duty)
{	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
	PWM_state.PWM4 = PWM_STATUS_ON;
	pwm_set_cycle_and_duty(PWM1_ID, 100, duty);//周期为时钟的个数，占空比为高电位的时钟个数
	pwm_start(PWM1_ID);			//pwm1
	//APP_TRC("PC1 STAR PWM\r\n");
}

void app_pwm_h4_stop(){
	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
		pwm_stop(PWM1_ID);
		PWM_state.PWM4 = PWM_STATUS_OFF;
}

void app_pwm_h5_start(u8 duty)
{	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
	pwm_set_cycle_and_duty(PWM0_ID, 100,  duty);//周期为时钟的个数，占空比为高电位的时钟个数CMP
	pwm_start(PWM0_ID);			//pwm1
	PWM_state.PWM5 = PWM_STATUS_ON;
	//APP_TRC("PC0 STAR PWM\r\n");
}

void app_pwm_h5_stop(){
	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
		pwm_stop(PWM0_ID);
		PWM_state.PWM5 = PWM_STATUS_OFF;
}

void app_pwm_all_stop(){
	//APP_TRC("APPS:%s_\r\n", __FUNCTION__);
	app_pwm_h1_stop();
	app_pwm_h2_stop();
	app_pwm_h3_stop();
	app_pwm_h4_stop();
	app_pwm_h5_stop();
}

/////////////////////////////////////blc_register_hci_handler for spp////////////////////////////




