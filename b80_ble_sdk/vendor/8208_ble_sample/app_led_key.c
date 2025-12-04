/********************************************************************************************************
 * @file     app_led_key.c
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


#include "drivers.h"
#include "app_config.h"
#include "app_led_key.h"

#include "gpio.h"
//#include "app_config.h"
//#include "drivers/printf.h"

// pin mux define
led_state_info_t led_state;
void app_led_init(void){
	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
	gpio_set_func(GPIO_RED,AS_GPIO);
	gpio_set_output_en(GPIO_RED, 1); 		//enable output
	gpio_set_input_en(GPIO_RED,0);			//disable input
	gpio_write(GPIO_RED, 0);              	//LED Off
	gpio_set_func(GPIO_GREEN,AS_GPIO);
	gpio_set_output_en(GPIO_GREEN, 1); 		//enable output
	gpio_set_input_en(GPIO_GREEN,0);			//disable input
	gpio_write(GPIO_GREEN, 0);              	//LED Off
	gpio_set_func(GPIO_KEY,AS_GPIO);
	gpio_set_output_en(GPIO_KEY, 0);
	gpio_set_input_en(GPIO_KEY,1);
	gpio_set_func(GPIO_ON_OFF,AS_GPIO);
	gpio_set_output_en(GPIO_ON_OFF, 1); 		//enable output
	gpio_set_input_en(GPIO_ON_OFF,0);			//disable input
	gpio_write(GPIO_ON_OFF, 0);
	//enable output
	//gpio_write(LED3, 0);              	//LED Off
	gpio_setup_up_down_resistor(GPIO_KEY, PM_PIN_PULLUP_10K);
}
// led d3
void app_led_RED_on(void)
{	led_state.RED = LED_STATUS_ON;
	gpio_write(GPIO_RED,1);
	//APP_TRC("led:%s:\r\n", __FUNCTION__);
}

void app_led_RED_off(void)
{  led_state.RED = LED_STATUS_OFF;
   gpio_write(GPIO_RED,0);
 // APP_TRC("led:%s:\r\n", __FUNCTION__);
}

void app_led_RED_toggle(void)
{//APP_TRC("APPS:%s:\r\n ", __FUNCTION__);
    if (led_state.RED == LED_STATUS_ON)
    {

    	app_led_RED_off();
    }
    else
    {
    	//APP_TRC("%s:------d3--1--- ", __FUNCTION__);
    	 app_led_RED_on();
    }
}

// ON_OFF
void app_ON(void)
{
   led_state.ON_OFF = LED_STATUS_ON;
   gpio_write(GPIO_ON_OFF,0);
}

void app_OFF(void)
{
    led_state.ON_OFF = LED_STATUS_OFF;
    gpio_write(GPIO_ON_OFF,1);
}


// led green
void app_led_green_on(void)
{	//APP_TRC("led:%s:\r\n", __FUNCTION__);
    led_state.green = LED_STATUS_ON;
    gpio_write(GPIO_GREEN,1);
}

void app_led_green_off(void)
{//APP_TRC("led:%s:\r\n", __FUNCTION__);
    led_state.green = LED_STATUS_OFF;
    gpio_write(GPIO_GREEN,0);
}

void app_led_green_toggle(void)
{//APP_TRC("led:%s:\r\n", __FUNCTION__);
    if (led_state.green == LED_STATUS_ON)
    {
    	app_led_green_off();
    }
    else
    {
    	app_led_green_on();
    }
}



void app_led_all_off(void)
{//APP_TRC("led:%s:", __FUNCTION__);
    // turn off led d3
    gpio_write(GPIO_GREEN,0);
    // turn off led d4
    gpio_write(GPIO_RED,0);

}
bool app_key_red(void){
	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
	bool i;
	i = gpio_read( GPIO_KEY);
	//APP_TRC("key = %2d\r\n", i);
	return i;
}
/*----------------------------------------------------------------------------*/
/*------------- OTA  Function                                 ----------------*/
/*----------------------------------------------------------------------------*/
#if (BLE_OTA_SERVER_ENABLE)

int 	ota_is_working = 0;

/**
 * @brief      this function is used to register the function for OTA start.
 * @param[in]  none
 * @return     none
 */
void app_enter_ota_mode(void)
{
	#if(UI_LED_ENABLE)
	gpio_write(GPIO_LED_BLUE, 1);
	gpio_write(GPIO_LED_GREEN, 1);
	#endif
	ota_is_working = 1;
}


/**
 * @brief       no matter whether the OTA result is successful or fail.
 *              code will run here to tell user the OTA result.
 * @param[in]   result    OTA result:success or fail(different reason)
 * @return      none
 */
void app_ota_result(int result)
{
	#if (0)  //this is only for debug, should disable in mass production code
		if(result == OTA_SUCCESS){  //OTA success
			gpio_write(GPIO_LED_BLUE, 0);
			sleep_us(1000000);  //led off for 1 second
			gpio_write(GPIO_LED_BLUE, 1);
			sleep_us(1000000);  //led on for 1 second
		}
		else{  //OTA fail

		#if 0 //this is only for debug, can not use this in application code
			irq_disable();

			while(1)
			{
				gpio_toggle(GPIO_LED_BLUE);
				sleep_us(1000000);  //led on for 1 second
			}
		#endif

		}
	#endif
}


#endif
