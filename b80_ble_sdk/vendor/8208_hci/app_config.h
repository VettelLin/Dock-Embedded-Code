/********************************************************************************************************
 * @file     app_config.h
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

///////////////////////// Feature Configuration////////////////////////////////////////////////
/**
 *  @brief  Feature select in BLE Sample project
 */
#define FLASH_SIZE_OPTION							FLASH_SIZE_OPTION_512K //very important, user need confirm !!!非常重要，需要用户确认!!

/**
 *  @brief  UI Configuration
 */
#define UI_LED_ENABLE          	 					0

/* Power Management */
//#define BLE_APP_PM_ENABLE							1


//////////////////////////// MODULE PM GPIO	/////////////////////////////////
#define GPIO_WAKEUP_MODULE					GPIO_PA0  //mcu wakeup module
#define	PA0_FUNC							AS_GPIO
#define PA0_INPUT_ENABLE					1
#define	PA0_OUTPUT_ENABLE					0
#define	PA0_DATA_OUT						0
#define GPIO_WAKEUP_MODULE_HIGH				gpio_setup_up_down_resistor(GPIO_WAKEUP_MODULE, PM_PIN_PULLUP_10K);
#define GPIO_WAKEUP_MODULE_LOW				gpio_setup_up_down_resistor(GPIO_WAKEUP_MODULE, PM_PIN_PULLDOWN_100K);




/**
 *  @brief  DEBUG  Configuration
 */
#define DEBUG_GPIO_ENABLE							0
#define MODULE_WATCHDOG_ENABLE						1
#define WATCHDOG_INIT_TIMEOUT						1000  //Unit:ms
///////////////////////// System Clock  Configuration /////////////////////////////////////////
#define CLOCK_SYS_CLOCK_HZ      					48000000

#if (CLOCK_SYS_CLOCK_HZ == 16000000)
#define SYS_CLK_TYPE  							SYS_CLK_16M_Crystal
#elif (CLOCK_SYS_CLOCK_HZ == 24000000)
#define SYS_CLK_TYPE  							SYS_CLK_24M_Crystal
#elif(CLOCK_SYS_CLOCK_HZ == 32000000)
#define SYS_CLK_TYPE  							SYS_CLK_32M_Crystal
#elif(CLOCK_SYS_CLOCK_HZ == 48000000)
#define SYS_CLK_TYPE  							SYS_CLK_48M_Crystal
#else
#error "unsupported system clock !"
#endif

enum {
	CLOCK_SYS_CLOCK_1S = CLOCK_SYS_CLOCK_HZ,
	CLOCK_SYS_CLOCK_1MS = (CLOCK_SYS_CLOCK_1S / 1000),
	CLOCK_SYS_CLOCK_1US = (CLOCK_SYS_CLOCK_1S / 1000000),
};

/**
	 *  @brief  Definition gpio for led and key
	 */
#define	GPIO_RED  			GPIO_PD6
#define	GPIO_GREEN			GPIO_PB7
#define	GPIO_KEY				GPIO_PD4
#define	GPIO_ON_OFF  			GPIO_PA7
#define PD6_FUNC				AS_GPIO
#define PB7_FUNC				AS_GPIO
#define PD4_FUNC				AS_GPIO
#define PA7_FUNC				AS_GPIO

#define	PD6_OUTPUT_ENABLE		1
#define	PB7_OUTPUT_ENABLE		1
#define	PD4_OUTPUT_ENABLE		0
#define	PA7_OUTPUT_ENABLE		1

#define	PD6_INPUT_ENABLE		0
#define	PB7_INPUT_ENABLE		0
#define	PD4_INPUT_ENABLE		1
#define	PA7_INPUT_ENABLE		0

#define	PD6_DATA_OUT			0
#define	PB7_DATA_OUT			0
#define	PD4_DATA_OUT			0
#define	PA7_DATA_OUT			0
/**
	 *  @brief  Definition gpio for pwm
	 */
#define	PWM_OUT_1			GPIO_PD2
#define	PWM_OUT_2			GPIO_PD1
#define	PWM_OUT_3			GPIO_PD0
#define	PWM_OUT_4			GPIO_PC1
#define	PWM_OUT_5			GPIO_PC0

#define PC0_FUNC			PWM0
#define PC1_FUNC			PWM1
#define PD0_FUNC			PWM3
#define PD1_FUNC			PWM4
#define PD2_FUNC			PWM5










/////////////////////HCI UART variables///////////////////////////////////////



/**
 *  @brief  Definition for gpio debug
 */

/////////////////// set default   ////////////////

#include "../common/default_config.h"
