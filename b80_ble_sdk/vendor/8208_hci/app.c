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
//#include "stack/ble/ble.h"
#include "app_dma.h"
#include "app.h"
#include "app_adc.h"
#include "app_time.h"
#include "app_pwm.h"
#include "app_led_key.h"

_TEMP_STAR temp_star = star_H2;//����״̬
//slf_state_info_t self_state = H1;//�Լ�״̬
self_results__info_t self_report;
extern u16 time_con;
extern time_state_info_t time_on_off_star;
extern u8 g_led_switch;
extern u8 r_led_switch;
extern float base_val;
extern PWM_state_info_t PWM_state;
extern volatile float temp1;
u8 pwm_on_time = 0;
u8 pwm_on_time1 = 0;
u16 global_clock = 0;
u8 G_Ct = 0;
extern u16 pwm_time_con;
extern u16 pwm1_time_con;
/**
 * @brief		user initialization when MCU power on or wake_up from deepSleep mode
 * @param[in]	none
 * @return      none
 */
void user_init_normal(void) {
	/* random number generator must be initiated here( in the beginning of user_init_nromal).
	 * When deepSleep retention wakeUp, no need initialize again */
	//adc_init();
	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
	app_led_init();
	user_time_init();
	user_adc_init();
	app_pwm_init();
	user_init();
	irq_enable();
}
/**
 * @brief     slf check
 * @param[in]  none.
 * @return     none.
 */
void slf_check(){
	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
	float temp1;
	u8 k;
	app_ON();
	//app_pwm_h1_start(60);
	//app_pwm_h2_start(60);
	//sleep_ms(500);
	static float temp_s1 = 0;
	static float temp_s2 = 0;
	get_adc1_velu();
	temp_s1 = adc_velu_to_temp();
	get_adc2_velu();
	temp_s2 = adc_velu_to_temp();
	app_pwm_h1_start(100);
	app_pwm_h2_start(100);
	sleep_ms(15000);

	get_adc1_velu();

	temp1 = adc_velu_to_temp();
	if((temp1 - temp_s1) > 10.0){
		self_report.H1_t = ok;
		//APP_TRC("self:H1__OK__\r\n");
	}
	else{
		self_report.H1_t = fail;
		//APP_TRC("self:H1__fail__\r\n");
	}
	get_adc2_velu();

	temp1 = adc_velu_to_temp();
	if((temp1 - temp_s2) > 10.0){
		self_report.H2_t = ok;
		//APP_TRC("self:H2__OK__\r\n");
	}
	else{
		self_report.H2_t = fail;
		//APP_TRC("self:H2__fail__\r\n");
	}
	app_pwm_all_stop();

	get_adc3_velu();
	temp_s1 = adc_velu_to_temp();
	get_adc5_velu();
	temp_s2 = adc_velu_to_temp();
	app_pwm_h3_start(100);
	app_pwm_h5_start(100);
	sleep_ms(18000);
	//sleep_ms(1000);
	get_adc3_velu();

	temp1 = adc_velu_to_temp();
	if((temp1 - temp_s1) > 10.0){
		self_report.H3_t = ok;
		//APP_TRC("self:H3__OK__\r\n");
	}
	else{
		self_report.H3_t = fail;
		//APP_TRC("self:H3__fail__\r\n");
	}
	get_adc5_velu();
	temp1 = adc_velu_to_temp();

	if((temp1 - temp_s2) > 10.0){
		self_report.H5_t = ok;
		//APP_TRC("self:H5__OK__\r\n");
	}
	else{
		self_report.H5_t = fail;
		//APP_TRC("self:H5__fail__\r\n");
	}
	app_pwm_all_stop();

	get_adc4_velu();
	temp_s1 = adc_velu_to_temp();
	app_pwm_h4_start(100);
	sleep_ms(15000);
	get_adc4_velu();

	temp1 = adc_velu_to_temp();
	if((temp1 - temp_s1) > 10.0){
		self_report.H4_t = ok;
		//APP_TRC("self:H4__OK__\r\n");
	}
	else{
		self_report.H4_t = fail;
		//APP_TRC("self:H4__fail__\r\n");
	}
	app_pwm_h4_stop();

	self_report.H1_t = ok;
	self_report.H2_t = ok;
	self_report.H3_t = ok;
	self_report.H4_t = ok;
	self_report.H5_t = ok;

	k = self_report.H5_t && self_report.H4_t && self_report.H3_t && self_report.H2_t && self_report.H1_t;
	if(!k){
		g_led_switch = 0;
		r_led_switch = 1; //����ʱ�����˸
		//APP_TRC("self:--fail__\r\n");
		//app_led_RED_off();
		 app_OFF();
		while(1){
			//APP_TRC("self:__ERROR__\r\n");
			if(r_led_switch != 1){//�жϺ�Ƶ��Ƿ���˸״̬
				r_led_switch = 1;
				//APP_TRC("self:__ERROR__\r\n");
			}
			if(led_state.ON_OFF != LED_STATUS_OFF){
				app_OFF();
			}
		}
	}
	else{
		if(led_state.RED != LED_STATUS_ON){
			app_led_RED_on();
		}
		g_led_switch = 0;
		r_led_switch = 0;
		app_led_RED_on();
		app_ON();
	}

}
float temph2;
float temph4;
extern u8 ID[8];
/**
 * @brief     BLE main loop
 * @param[in]  none.
 * @return     none.
 */
void main_loop() {
	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
		if(0 == app_key_red()){//�������Ϊ�͵�ƽ==0;
			if(global_clock >= 4380){//�ܵ�����ʱ��wΪ4620�롣������һ���ӽ���ر�״̬
				app_OFF();
				//temp_star = star_off;
			}
			//���°�ť��ʼ���Ժ��̵Ƴ�������Ʋ���;
			if(gpio_read( GPIO_ON_OFF)!=1){//�����Դ�򿪾Ͳ������д˶γ���
				app_ON();
				G_Ct = 1;
				 flash_read_data(0XD000, 4, ID);      //�˴���������H2\H4�¶��������ݸ߰�λ�ں�
				 u16 tt;float rr=10.0;
				 tt = ID[0]|(ID[1]<<8);
				 temph2 = (float)(tt/rr);//����H2���õ��¶�
				 tt =0;
				 tt = ID[2]|(ID[3]<<8);
				 temph4 = (float)(tt/rr);//����H4���õ��¶�
			}
			//app_ON();

			if(temp_star == star_H2){ //�¶ȼ���״̬Ϊ0
				//�����¶�2Ԥ���ȣ��¶ȴﵽ95��������ʱ���³��򣨴��¶�2 ��ʱ�����أ���
				if(led_state.green != LED_STATUS_ON){//�ж��̵��Ƿ���˸״̬
					app_led_green_on();
				}
				if(led_state.RED != LED_STATUS_OFF){//�ж��̵��Ƿ���˸״̬
						app_led_RED_off();
				}
				//APP_TRC("star_H2\r\n");

				if(time_on_off_star != on){//�򿪶�ʱ������
					time_on_off_star = on;
					time_con = 0;
				}

				if(time_con <= 600){//�¶�2 ��ʱ�����ش򿪲���ʱ��С��600 sec ; H2 on for 600 sec at 95��C (H1, H3, H4, and H5 all off)
					//���б��³�
					get_adc2_velu();
					temp1 = adc_velu_to_temp();
					if(time_con <= 110 && temp1 < (temph2+1.5)){
						app_pwm_h2_start(100);
						pwm_on_time = 0;
						pwm_time_con = 0;
					}
					else{
						//get_adc2_velu();
						//temp1 = adc_velu_to_temp();
						if(temp1 > temph2){//95.8->84;103.8->93.8;106.2->95;104;
							//h2_off
							app_pwm_h2_stop();
							if(pwm_on_time != 0){
								pwm_on_time = 0;
								pwm_time_con = 0;
							}
						}

						else{
							//h2_on
							app_pwm_h2_start(90);
							if(pwm_on_time != 1)
							{
								pwm_on_time = 1;
							}
							if(pwm_time_con > 35 ){//���ȳ�ʱ�¶ȴﲻ��Ҫ�� && temp1 < 80.0
								//APP_TRC("temp_H2  ERROR;con=%d,\r\n",pwm_time_con);
								app_OFF();
								app_pwm_h2_stop();
								pwm_time_con = 0;
								pwm_on_time = 0;
								r_led_switch = 1;
								g_led_switch = 0;
								app_led_green_off();
								//APP_TRC("temp_H2  ERROR;\r\n");
								while(1){
									wd_clear();
									if(r_led_switch != 1){//�ж��̵��Ƿ���˸״̬
										r_led_switch = 1;//r_led_switch

									}
								}
							}
						}
					}
				}
				else
				{
					//APP_TRC("star_H2\r\n");
					app_pwm_h2_stop();
					temp_star = star_H1_3;//������һ��״̬
					time_on_off_star = off;
					time_con = 0;
					pwm_time_con = 0;
				}
			}
			else if(temp_star == star_H1_3){ //�¶ȼ���״̬Ϊ1
				//�����¶�1��3Ԥ���ȣ��¶ȴﵽ70��������ʱ���³��򣨴��¶ȼ�ʱ�����أ���
				if(led_state.green != LED_STATUS_ON){//�ж��̵��Ƿ���˸״̬
					app_led_green_on();
				}
				if(led_state.RED != LED_STATUS_OFF){//�ж��̵��Ƿ���˸״̬
						app_led_RED_off();
				}

				if(time_on_off_star != on){//�򿪶�ʱ������
					time_on_off_star = on;
					time_con = 0;
				}
				if(time_con <= 60){//�¶� ��ʱ�����ش򿪲���ʱ��С�� H1 & H3 on for 30 sec at 70��C (H2, H4, and H5 all off)
					//���б��³���
					get_adc1_velu();
					temp1 = adc_velu_to_temp();
					if(temp1 < 74.1){
						app_pwm_h1_start(100);
						if(pwm_on_time1 != 1)
						{
							pwm_on_time1 = 1;
						}
						if(pwm1_time_con > 65){// && temp1 < 59.0
							app_OFF();
							//app_pwm_h1_stop();
							app_pwm_h1_stop();
							pwm1_time_con = 0;
							pwm_on_time1 = 0;
							r_led_switch = 1;
							g_led_switch = 0;
							app_led_green_off();
							//APP_TRC("temp_H1  ERROR;\r\n");
							while(1){
								wd_clear();
								if(r_led_switch != 1){//�ж��̵��Ƿ���˸״̬
									r_led_switch = 1;

								}
							}
						}

					}
					else{
						if(temp1 >= 75.2){
							//h2_off
							app_pwm_h1_stop();
							if(pwm_on_time1 != 0){
								pwm_on_time1 = 0;
								pwm1_time_con = 0;
							}
						}

						get_adc3_velu();
						temp1 = adc_velu_to_temp();
						if(temp1 <= 74.1){
							//APP_TRC("star_H1\r\n");
							app_pwm_h3_start(100);
							if(pwm_on_time != 1)
							{
								pwm_on_time = 1;
							}
							if(pwm_time_con > 65){// && temp1 < 59.0
								app_OFF();
								//app_pwm_h1_stop();
								app_pwm_h3_stop();
								pwm_time_con = 0;
								pwm_on_time = 0;
								r_led_switch = 1;
								g_led_switch = 0;
								app_led_green_off();
								//APP_TRC("temp_H1  ERROR;\r\n");
								while(1){
									wd_clear();
									if(r_led_switch != 1){//�ж��̵��Ƿ���˸״̬
										r_led_switch = 1;

									}
								}
							}
						}
						else{
						  if(temp1 >= 75.2){
							//APP_TRC("star_H3\r\n");
							app_pwm_h3_stop();
							if(pwm_on_time != 0){
								pwm_on_time = 0;
								pwm_time_con = 0;
							}
						}
					  }
					}
				}
				else{
					//�ر� H1 & H3
					//�¶ȼ���״̬Ϊ2
					app_pwm_h1_stop();
					app_pwm_h3_stop();
					temp_star = star_H4;//������һ��״̬
					time_on_off_star = off;
					time_con = 0;
					pwm_time_con = 0;
					pwm1_time_con = 0;
					pwm_on_time1 = 0;
//					pwm1_time_con = 0;
					pwm_on_time = 0;
//					pwm_time_con = 0;
				}
			}
			else if(temp_star == star_H4){ //�¶ȼ���״̬Ϊ2
				//�����¶�4Ԥ���ȣ��¶ȴﵽ60��������ʱ���³��򣨴��¶�2 ��ʱ�����أ���
				if(led_state.green != LED_STATUS_ON){//�ж��̵��Ƿ���˸״̬
					app_led_green_on();
				}
				if(led_state.RED != LED_STATUS_OFF){//�ж��̵��Ƿ���˸״̬
						app_led_RED_off();
				}
				//APP_TRC("star_H4\r\n");
				if(time_on_off_star != on){//�򿪶�ʱ������
					time_on_off_star = on;
					time_con = 0;
					get_adc4_velu();

				}
				if(time_con <= 1800){//�¶�2 ��ʱ�����ش򿪲���ʱ��С�� H4 on for 3600 sec at 63��C (H1, H2, H3, and H5 all off)
					//���б��³���
					get_adc4_velu();
					temp1 = adc_velu_to_temp();
					if(time_con <= 120 && temp1 < (temph4 - 1.4)){
						app_pwm_h4_start(100);
						pwm_on_time = 0;
						pwm_time_con = 0;
					}
					else if(time_con <= 350){
						get_adc4_velu();
						temp1 = adc_velu_to_temp();
						if(temp1 < temph4){
							app_pwm_h4_start(90);
							if(pwm_on_time != 1)
							{
								pwm_on_time = 1;
							}
							if(pwm_time_con > 65 ){//&& temp1 < 60.0
								app_OFF();
								app_pwm_h4_stop();
								//app_pwm_h1_stop();
								pwm_time_con = 0;
								pwm_on_time = 0;
								r_led_switch = 1;
								g_led_switch = 0;
								app_led_green_off();
								//APP_TRC("temp_H4  ERROR-350;\r\n");
								while(1){
									wd_clear();
									if(r_led_switch != 1){//�ж��̵��Ƿ���˸״̬
										r_led_switch = 1;

									}
								}
							}
						}
						else{//(temp1 >= 69.2)
							//h2_off
							app_pwm_h4_stop();
							if(pwm_on_time != 0){
								pwm_on_time = 0;
								pwm_time_con = 0;
							}
						}

					}

					else{
						get_adc4_velu();
						temp1 = adc_velu_to_temp();
						if(temp1 < (temph4 + 3.3)){
							app_pwm_h4_start(90);
							if(pwm_on_time != 1)
							{
								pwm_on_time = 1;
							}
							if(pwm_time_con > 65){// && temp1 < 60.0
								app_OFF();
								app_pwm_h4_stop();
								//app_pwm_h1_stop();
								pwm_time_con = 0;
								pwm_on_time = 0;
								r_led_switch = 1;
								g_led_switch = 0;
								app_led_green_off();
								//APP_TRC("temp_H4  ERROR2_350+;\r\n");
								while(1){
									wd_clear();
									if(r_led_switch != 1){//�ж��̵��Ƿ���˸״̬
										r_led_switch = 1;

									}
								}
							}
						}
						else{//(temp1 >= 69.2)
							//h2_off
							app_pwm_h4_stop();
							if(pwm_on_time != 0){
								pwm_on_time = 0;
								pwm_time_con = 0;
							}
						}

					}
				}
				else{
					//�ر�H4
					//�¶ȼ���״̬Ϊ3
					app_pwm_h4_stop();
					temp_star = star_H5;//������һ��״̬
					time_on_off_star = off;
					time_con = 0;
					pwm_on_time1 = 0;
					pwm1_time_con = 0;
					pwm_on_time = 0;
					pwm_time_con = 0;
				}
			}
			else if(temp_star == star_H5){// �¶ȼ���״̬Ϊ3
				//�����¶�3Ԥ���ȣ��¶ȴﵽ70��������ʱ���³��򣨴��¶�30�� ��ʱ�����أ���
				if(led_state.green != LED_STATUS_ON){//�ж��̵��Ƿ���˸״̬
					app_led_green_on();
				}
				if(led_state.RED != LED_STATUS_OFF){//�ж��̵��Ƿ���˸״̬
						app_led_RED_off();
				}
				//APP_TRC("star_H3_5\r\n");
				if(time_on_off_star != on){//�򿪶�ʱ������
					time_on_off_star = on;
					time_con = 0;
				}
				if(time_con <= 60){//�¶�2 ��ʱ�����ش򿪲���ʱ��С��80 H3 $ H5 on for 30 sec at 70��C (H1, H2, H4 all off)
					//���б��³���
					//APP_TRC("star_H5\r\n");
					get_adc5_velu();
					temp1 = adc_velu_to_temp();
					if(temp1 < 76.1 ){//&& temp1 < 76.1
						//app_pwm_h3_start(100);
						app_pwm_h5_start(100);
						pwm_on_time1 = 0;
						pwm1_time_con = 0;
						pwm_on_time = 0;
						pwm_time_con = 0;
					}
					else{

						if(temp1 >= 81.2){
							app_pwm_h5_stop();
							if(pwm_on_time != 0){
								pwm_on_time = 0;
								pwm_time_con = 0;
							}
						}

						if(temp1 <= 80.0){
							app_pwm_h5_start(100);
							if(pwm_on_time != 1)
							{
								pwm_on_time = 1;
							}
							if(pwm_time_con > 80 ){ //&& temp1 < 60.0
								app_OFF();
								app_pwm_h5_stop();
								pwm_time_con = 0;
								pwm_on_time = 0;
								r_led_switch = 1;
								g_led_switch = 0;
								app_led_green_off();
								//APP_TRC("temp_H5  ERROR;\r\n");
								while(1){
									wd_clear();
									if(r_led_switch != 1){//�ж��̵��Ƿ���˸״̬

										r_led_switch = 1;
									}
								}
							}
						}
					}
				}

				else{
					//�ر�H3
					//�¶ȼ���״̬Ϊ4
					app_pwm_h5_stop();
					temp_star = star_H3_4;//������һ��״̬
					time_on_off_star = off;
					time_con = 0;
					pwm1_time_con = 0;
					pwm_on_time1 = 0;
					pwm_time_con = 0;
					pwm_on_time = 0;
				}
			}
			else if(temp_star == star_H3_4){ //�¶ȼ���״̬Ϊ1
							//�����¶�1��3Ԥ���ȣ��¶ȴﵽ70��������ʱ���³��򣨴��¶ȼ�ʱ�����أ���
							if(led_state.green != LED_STATUS_ON){//�ж��̵��Ƿ���˸״̬
								app_led_green_on();
							}
							if(led_state.RED != LED_STATUS_OFF){//�ж��̵��Ƿ���˸״̬
									app_led_RED_off();
							}

							if(time_on_off_star != on){//�򿪶�ʱ������
								time_on_off_star = on;
								time_con = 0;
							}
							if(time_con <= 60){//�¶� ��ʱ�����ش򿪲���ʱ��С�� H1 & H3 on for 30 sec at 70��C (H2, H4, and H5 all off)
								//���б��³���
								get_adc3_velu();
								temp1 = adc_velu_to_temp();
								if(temp1 < 74.1){
									app_pwm_h3_start(100);
									if(pwm_on_time1 != 1)
									{
										pwm_on_time1 = 1;
									}
									if(pwm1_time_con > 80){// && temp1 < 59.0
										app_OFF();
										//app_pwm_h1_stop();
										app_pwm_h3_stop();
										pwm1_time_con = 0;
										pwm_on_time1 = 0;
										r_led_switch = 1;
										g_led_switch = 0;
										app_led_green_off();
										//APP_TRC("temp_H1  ERROR;\r\n");
										while(1){
											wd_clear();
											if(r_led_switch != 1){//�ж��̵��Ƿ���˸״̬
												r_led_switch = 1;

											}
										}
									}

								}
								else{
									if(temp1 >= 75.2){
										//h2_off
										app_pwm_h3_stop();
										if(pwm_on_time1 != 0){
											pwm_on_time1 = 0;
											pwm1_time_con = 0;
										}
									}

									get_adc4_velu();
									temp1 = adc_velu_to_temp();
									if(temp1 <= 74.1){
										//APP_TRC("star_H1\r\n");
										app_pwm_h4_start(100);
										if(pwm_on_time != 1)
										{
											pwm_on_time = 1;
										}
										if(pwm_time_con > 80){// && temp1 < 59.0
											app_OFF();
											//app_pwm_h1_stop();
											app_pwm_h4_stop();
											pwm_time_con = 0;
											pwm_on_time = 0;
											r_led_switch = 1;
											g_led_switch = 0;
											app_led_green_off();
											//APP_TRC("temp_H1  ERROR;\r\n");
											while(1){
												wd_clear();
												if(r_led_switch != 1){//�ж��̵��Ƿ���˸״̬
													r_led_switch = 1;

												}
											}
										}
									}
									else{
									  if(temp1 >= 75.2){
										//APP_TRC("star_H3\r\n");
										app_pwm_h4_stop();
										if(pwm_on_time != 0){
											pwm_on_time = 0;
											pwm_time_con = 0;
										}
									}
								  }
								}
							}
							else{
								//�ر� H1 & H3
								//�¶ȼ���״̬Ϊ2
								app_pwm_h3_stop();
								app_pwm_h4_stop();
								temp_star = star_H4_5;//������һ��״̬
								time_on_off_star = off;
								time_con = 0;
								pwm_time_con = 0;
								pwm1_time_con = 0;
								pwm_on_time1 = 0;
			//					pwm1_time_con = 0;
								pwm_on_time = 0;
			//					pwm_time_con = 0;
							}
						}
			else if(temp_star == star_H4_5){ //�¶ȼ���״̬Ϊ1fgh
										//�����¶�1��3Ԥ���ȣ��¶ȴﵽ70��������ʱ���³��򣨴��¶ȼ�ʱ�����أ���
										if(led_state.green != LED_STATUS_ON){//�ж��̵��Ƿ���˸״̬
											app_led_green_on();
										}
										if(led_state.RED != LED_STATUS_OFF){//�ж��̵��Ƿ���˸״̬
												app_led_RED_off();
										}

										if(time_on_off_star != on){//�򿪶�ʱ������
											time_on_off_star = on;
											time_con = 0;
										}
										if(time_con <= 60){//�¶� ��ʱ�����ش򿪲���ʱ��С�� H1 & H3 on for 30 sec at 70��C (H2, H4, and H5 all off)
											//���б��³���
											get_adc4_velu();
											temp1 = adc_velu_to_temp();
											if(temp1 < 74.1){
												app_pwm_h4_start(100);
												if(pwm_on_time1 != 1)
												{
													pwm_on_time1 = 1;
												}
												if(pwm1_time_con > 80){// && temp1 < 59.0
													app_OFF();
													//app_pwm_h1_stop();
													app_pwm_h4_stop();
													pwm1_time_con = 0;
													pwm_on_time1 = 0;
													r_led_switch = 1;
													g_led_switch = 0;
													app_led_green_off();
													//APP_TRC("temp_H1  ERROR;\r\n");
													while(1){
														wd_clear();
														if(r_led_switch != 1){//�ж��̵��Ƿ���˸״̬
															r_led_switch = 1;

														}
													}
												}

											}
											else{
												if(temp1 >= 75.2){
													//h2_off
													app_pwm_h4_stop();
													if(pwm_on_time1 != 0){
														pwm_on_time1 = 0;
														pwm1_time_con = 0;
													}
												}

												get_adc5_velu();
												temp1 = adc_velu_to_temp();
												if(temp1 <= 74.1){
													//APP_TRC("star_H1\r\n");
													app_pwm_h5_start(100);
													if(pwm_on_time != 1)
													{
														pwm_on_time = 1;
													}
													if(pwm_time_con > 80){// && temp1 < 59.0
														app_OFF();
														//app_pwm_h1_stop();
														app_pwm_h5_stop();
														pwm_time_con = 0;
														pwm_on_time = 0;
														r_led_switch = 1;
														g_led_switch = 0;
														app_led_green_off();
														//APP_TRC("temp_H1  ERROR;\r\n");
														while(1){
															wd_clear();
															if(r_led_switch != 1){//�ж��̵��Ƿ���˸״̬
																r_led_switch = 1;

															}
														}
													}
												}
												else{
												  if(temp1 >= 75.2){
													//APP_TRC("star_H3\r\n");
													app_pwm_h5_stop();
													if(pwm_on_time != 0){
														pwm_on_time = 0;
														pwm_time_con = 0;
													}
												}
											  }
											}
										}
										else{
											//�ر� H1 & H3
											//�¶ȼ���״̬Ϊ2
											app_pwm_h4_stop();
											app_pwm_h5_stop();
											temp_star = star_end;//������һ��״̬
											time_on_off_star = off;
											time_con = 0;
											pwm_time_con = 0;
											pwm1_time_con = 0;
											pwm_on_time1 = 0;
						//					pwm1_time_con = 0;
											pwm_on_time = 0;
						//					pwm_time_con = 0;
										}
									}
			else if(temp_star == star_end){ //�¶ȼ���״̬Ϊ4
				if(g_led_switch != 1){//�ж��̵��Ƿ���˸״̬
					g_led_switch = 1;
					app_OFF();
					app_pwm_all_stop();
				}

				//�ر����м�����
				//APP_TRC("star_end\r\n");
				if(time_on_off_star == off){
					time_on_off_star = on;
					time_con = 0;
				}

				if(time_con <= 180){//�ȴ�300��
					if(time_on_off_star == off){
						time_on_off_star = on;

					}
					//APP_TRC("star_end\r\n");
				}
				else{
					temp_star = star_off;//������һ��״̬
					//�ȴ�����Ӻ�ر���ɫ led�ơ�
					g_led_switch= 0;
					app_led_green_off();
					app_led_RED_on();
					time_con = 0;
					pwm1_time_con = 0;
					pwm_on_time1 = 0;
					pwm_time_con = 0;
					pwm_on_time = 0;
				}
			}
			else{
				//APP_TRC("star_off\r\n");
				//g_led_switch= 0;
				app_OFF();
				if(led_state.green == LED_STATUS_ON){
					g_led_switch= 0;
					app_led_green_off();

				}
				if(led_state.RED != LED_STATUS_ON){
					r_led_switch= 0;
					app_led_RED_on();
				}
				if(temp_star != star_off){
					temp_star = star_off;//�ȴ����Լ�״̬
					time_con = 0;
					app_pwm_all_stop();

				}

			}
	}

		else{//����Ϊ�ߵ�ƽ����ʱ�����㣬�رռ�ʱ���أ�
			//APP_TRC("dai ji\r\n");
		//�رռ��������ر��̵���˸״̬�������̵� ���رռ�ʱ�����أ���ʱ�����㣻�¶ȼ���״̬Ϊ0
			app_OFF();
			G_Ct = 0;
			app_led_RED_on();
			app_led_green_off();
			app_pwm_all_stop();
			if(temp_star != star_H2){//�ָ�״̬
				temp_star = star_H2;//�ȴ����Լ�״̬yrtf
				app_led_RED_on();
			}
			//temp_star = star_H2;//�ָ�״̬
			if(led_state.RED != LED_STATUS_ON){
				r_led_switch= 0;
				app_led_RED_on();
				app_led_green_off();
			}
			if(led_state.green == LED_STATUS_ON){
				g_led_switch=0;
				app_led_RED_on();
				app_led_green_off();
			}
			//�����̵�
			//if(led_state.green != LED_STATUS_ON){
			//	app_led_green_on();
			//}
			if(time_on_off_star == on){//�򿪶�ʱ������
				time_on_off_star = off;
				time_con = 0;
			}
			time_con = 0;
		}
	}
