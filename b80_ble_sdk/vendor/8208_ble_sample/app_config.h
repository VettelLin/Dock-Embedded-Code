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


///////////////////////// Feature Configuration閸旂喕鍏橀柊宥囩枂////////////////////////////////////////////////
/**
 *  @brief  Feature select in BLE Sample project
 */
#define FLASH_SIZE_OPTION							FLASH_SIZE_OPTION_128K //very important, user need confirm !!!
#define APP_SECURITY_ENABLE      					0
#define	BLE_OTA_SERVER_ENABLE						1
#define TEST_CONN_CURRENT_ENABLE					1		//test connection current, disable UI to have a pure power
#define SAVE_RAM_CODE_ENABLE						0		//Enable it if need save RAM code.
#define ACAR_ENABLE									0		//Note: When this is enabled, the average power consumption increases.If user use deepsleep retention, user need to add DeepsleepRetentionEarlyWakeupTiming.
															//
/* firmware signature check //鍥轰欢妫�鏌ョ鍚�*/
#define FIRMWARES_SIGNATURE_ENABLE     		 		0

/* Power Management */
#define BLE_APP_PM_ENABLE							0
#define PM_DEEPSLEEP_ENABLE            				0 		//test connection power, should disable deepSleep
#define PM_DEEPSLEEP_RETENTION_ENABLE               0

// enable hall sensor
//#define ENABLE_HALL_SENSOR
#define DEBUG


/**
 *  @brief  UI Configuration
 */
#if (TEST_CONN_CURRENT_ENABLE)
	#define UI_LED_ENABLE          	 				0
	#define	UI_KEYBOARD_ENABLE						0
#else
	#define UI_LED_ENABLE          	 				1
	#define	UI_KEYBOARD_ENABLE						1
#endif

#define BATT_CHECK_ENABLE       					0   //enable or disable battery voltage detection

/**
 *  @brief  DEBUG  Configuration
 */
#define DEBUG_GPIO_ENABLE							0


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

enum{
	CLOCK_SYS_CLOCK_1S = CLOCK_SYS_CLOCK_HZ,
	CLOCK_SYS_CLOCK_1MS = (CLOCK_SYS_CLOCK_1S / 1000),
	CLOCK_SYS_CLOCK_1US = (CLOCK_SYS_CLOCK_1S / 1000000),
};


/**
 *  @brief  watchdog enable and timeout setting
 */
#define MODULE_WATCHDOG_ENABLE						1
#define WATCHDOG_INIT_TIMEOUT						1000  //Unit:ms


/**
 *  @brief  software uart enable and setting
 */
//#define 	SOFT_UART_BAUD_RATE                     9600
//#define 	SOFT_UART_TX_IO                   		GPIO_PC0
//#define 	SOFT_UART_RX_IO                   		GPIO_PC1


#if (UI_KEYBOARD_ENABLE)   // if test pure power, kyeScan GPIO setting all disabled
	//---------------  KeyMatrix PA0/PD4/PF0/PF1 -----------------------------
	#define	MATRIX_ROW_PULL					PM_PIN_PULLDOWN_100K
	#define	MATRIX_COL_PULL					PM_PIN_PULLUP_10K

	#define	KB_LINE_HIGH_VALID				0   //dirve pin output 0 when keyscan, scanpin read 0 is valid

	#define			CR_VOL_UP				0xf0
	#define			CR_VOL_DN				0xf1

	/**
	 *  @brief  Normal keyboard map
	 */
	#define		KB_MAP_NORMAL	{	{CR_VOL_UP,		VK_1},	 \
									{CR_VOL_DN,		VK_2}, }

	//////////////////// KEY CONFIG (EVK board) ///////////////////////////
	#define  KB_DRIVE_PINS  {GPIO_PF0, GPIO_PF1}
	#define  KB_SCAN_PINS   {GPIO_PA0, GPIO_PD4}

	//drive pin as gpio
	#define	PF0_FUNC				AS_GPIO
	#define	PF1_FUNC				AS_GPIO

	//drive pin need 100K pulldown
	#define	PULL_WAKEUP_SRC_PF0		MATRIX_ROW_PULL
	#define	PULL_WAKEUP_SRC_PF1		MATRIX_ROW_PULL

	//drive pin open input to read gpio wakeup level
	#define PF0_INPUT_ENABLE		1
	#define PF1_INPUT_ENABLE		1

	//scan pin as gpio
	#define	PA0_FUNC				AS_GPIO
	#define	PD4_FUNC				AS_GPIO

	//scan  pin need 10K pullup
	#define	PULL_WAKEUP_SRC_PA0		MATRIX_COL_PULL
	#define	PULL_WAKEUP_SRC_PD4		MATRIX_COL_PULL

	//scan pin open input to read gpio level
	#define PA0_INPUT_ENABLE		1
	#define PD4_INPUT_ENABLE		1

	#define		KB_MAP_NUM		KB_MAP_NORMAL
	#define		KB_MAP_FN			KB_MAP_NORMAL
#endif


#if(UI_LED_ENABLE)
	/**
	 *  @brief  Definition gpio for led
	 */
	#define	GPIO_LED_BLUE  	GPIO_PA4
	#define	GPIO_LED_GREEN	GPIO_PA5
	#define	GPIO_LED_WHITE	GPIO_PA6
	#define	GPIO_LED_RED		GPIO_PA7
	#define LED_ON_LEVAL 			1 		//gpio output high voltage to turn on led

	#define PA4_FUNC				AS_GPIO
	#define PA5_FUNC				AS_GPIO
	#define PA6_FUNC				AS_GPIO
	#define PA7_FUNC				AS_GPIO

	#define	PA4_OUTPUT_ENABLE		1
	#define	PA5_OUTPUT_ENABLE		1
	#define PA6_OUTPUT_ENABLE		1
	#define	PA7_OUTPUT_ENABLE		1
#endif

#if(ACAR_ENABLE)
	/**
	 *  @brief  Definition gpio for led
	 */
	
	#define	GPIO_CH_TX		GPIO_PB5		//TXD
	#define	GPIO_CH_RX		GPIO_PA7		//RXD

	
	#define PB5_FUNC 				AS_GPIO
	#define PA7_FUNC 				AS_GPIO

	
	#define PB5_OUTPUT_ENABLE		1
	#define	PA7_OUTPUT_ENABLE		0
	
	#define PB5_INPUT_ENABLE		0
	#define	PA7_INPUT_ENABLE		1
	
	
	#define PB5_DATA_OUT			1   //閸掓繂顫愰崠鏍翻閸戯拷
	
	
	#define	GPIO_RED               	GPIO_PD2	//ON/OFF	
	#define	GPIO_BLUE               GPIO_PB7    //閽冩繄澧悘锟�
	

	#define PD2_FUNC 				AS_GPIO
	#define PB7_FUNC 				AS_GPIO
	
	#define	PD2_OUTPUT_ENABLE		1
	#define	PB7_OUTPUT_ENABLE		1
		
	#define	PD2_INPUT_ENABLE		0
	#define	PD1_INPUT_ENABLE		0
		
	#define	PD2_DATA_OUT			1
	#define	PD1_DATA_OUT			0
	
	
#endif
//#define GPIO_IRQ				1
//#define GPIO_MODE 				GPIO_IRQ
//#define SET_GROUP        		IRQ_PIN>>8
//#define SET_GROUP_GPIO    		GPIO_CH_RX

/**
 *  @brief  Battery_check Configuration
 */
#if (BATT_CHECK_ENABLE)
	#define ADC_INPUT_PCHN					B3P    //corresponding  ADC_InputPchTypeDef in adc.h
	//ADC_GPIO_PB3
	#define GPIO_VBAT_DETECT         		GPIO_PB3
	//#define	PB3_FUNC
	#define VBAT_ALRAM_THRES_MV				2000   // 2000 mV low battery alarm

	/////////////////// DEEP SAVE FLG //////////////////////////////////
	#define USED_DEEP_ANA_REG                   DEEP_ANA_REG0 //u8,can save 8 bit info when deep
	#define	LOW_BATT_FLG					    BIT(0)

	//////////////////////////// FEATURE PM GPIO	(EVK board) /////////////////////////////////
	#define GPIO_WAKEUP_FEATURE					GPIO_PD0   //mcu wakeup module
	#define	PD0_FUNC							AS_GPIO
	#define PD0_INPUT_ENABLE					1
	#define	PD0_OUTPUT_ENABLE					0
	#define	PD0_DATA_OUT						0
	#define GPIO_WAKEUP_FEATURE_HIGH			gpio_setup_up_down_resistor(GPIO_WAKEUP_FEATURE, PM_PIN_PULLUP_10K);
	#define GPIO_WAKEUP_FEATURE_LOW				gpio_setup_up_down_resistor(GPIO_WAKEUP_FEATURE, PM_PIN_PULLDOWN_100K);
#endif
	/*/////////////////////////////GPIO_IRQ//////////////////////////////////////////////////////
#if (GPIO_MODE == GPIO_IRQ )
	gpio_setup_up_down_resistor(KEY1, PM_PIN_PULLUP_10K);
	****GPIO_IRQ POL_FALLING   Press SW2 to connect KEY1 and KEY3 to trigger an interrupt. **
	gpio_set_interrupt(KEY1, POL_FALLING);	//When SW2 is pressed, the falling edge triggers the interrupt.
	irq_enable();
#endif
	*/
/////////////////////HCI UART variables///////////////////////////////////////
/*----------------------------------------------*
 *	SPP TX FIFO  = 2 Bytes LEN + n Bytes Data.	*
 *												*
 *	T_txdata_buf = 4 Bytes LEN + n Bytes Data.	*
 *												*
 *	SPP_TXFIFO_SIZE = 2 + n.					*
 *												*
 *	UART_DATA_LEN = n.							*
 *												*
 *	UART_DATA_LEN = SPP_TXFIFO_SIZE - 2.		*
 * ---------------------------------------------*/
#define SPP_RXFIFO_SIZE		64
#define SPP_RXFIFO_NUM		2

#define SPP_TXFIFO_SIZE		64
#define SPP_TXFIFO_NUM		8

#define UART_DATA_LEN    64      // data max 252
typedef struct{
    unsigned int len;        // data max 252
    unsigned char data[UART_DATA_LEN];
}uart_data_t;

//#define UART_TX_PIN 		  GPIO_PB4
//#define UART_RX_PIN 		  GPIO_PB5
//#define UART_BAUD_RATE  115200
/**
 *  @brief  Definition for gpio debug
 */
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
#define PD7_FUNC				AS_GPIO//GPIO_PD7
#define	PD6_OUTPUT_ENABLE		1
#define	PB7_OUTPUT_ENABLE		1
#define	PD4_OUTPUT_ENABLE		0
#define	PA7_OUTPUT_ENABLE		1
#define	PD7_OUTPUT_ENABLE		0

#define	PD6_INPUT_ENABLE		0
#define	PB7_INPUT_ENABLE		0
#define	PD4_INPUT_ENABLE		1
#define	PA7_INPUT_ENABLE		0
#define	PD7_INPUT_ENABLE		1

#define	PD6_DATA_OUT			0
#define	PB7_DATA_OUT			0
#define	PD4_DATA_OUT			0
#define	PA7_DATA_OUT			0
#define	PD7_DATA_OUT			0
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

#if(DEBUG_GPIO_ENABLE)
	#define PD0_FUNC				AS_GPIO //debug gpio chn1 : PD0
	#define PB1_FUNC				AS_GPIO //debug gpio chn2 : PB1
	#define PB2_FUNC				AS_GPIO //debug gpio chn3 : PB2
	#define PB3_FUNC                AS_GPIO //debug gpio chn4 : PB3
	#define PB4_FUNC				AS_GPIO //debug gpio chn5 : PB4
	#define PB5_FUNC				AS_GPIO //debug gpio chn6 : PB5
	#define PB6_FUNC				AS_GPIO //debug gpio chn7 : PB6
	#define PB7_FUNC				AS_GPIO //debug gpio chn0 : PB7

	#define PC0_FUNC				AS_GPIO //debug gpio chn8 : PC0
	#define PC1_FUNC                AS_GPIO //debug gpio chn9 : PC1
	#define PD2_FUNC				AS_GPIO //debug gpio chn10: PD2
	#define PD3_FUNC                AS_GPIO //debug gpio chn11: PD3
	#define PC4_FUNC				AS_GPIO //debug gpio chn12: PC4
	#define PC5_FUNC                AS_GPIO //debug gpio chn13: PC5
	#define PC6_FUNC				AS_GPIO //debug gpio chn14: PC6
	#define PC7_FUNC                AS_GPIO //debug gpio chn15: PC7

	#define GPIO_CHN0				GPIO_PD0
	#define GPIO_CHN1				GPIO_PB1
	#define GPIO_CHN2				GPIO_PB2
	#define GPIO_CHN3				GPIO_PB3
	#define GPIO_CHN4				GPIO_PB4
	#define GPIO_CHN5				GPIO_PB5
	#define GPIO_CHN6				GPIO_PB6
	#define GPIO_CHN7				GPIO_PB7

	#define GPIO_CHN8 				GPIO_PC0
	#define GPIO_CHN9 				GPIO_PC1
	#define GPIO_CHN10				GPIO_PD2
	#define GPIO_CHN11				GPIO_PD3
	#define GPIO_CHN12				GPIO_PC4
	#define GPIO_CHN13				GPIO_PC5
	#define GPIO_CHN14				GPIO_PC6
	#define GPIO_CHN15				GPIO_PC7

	#define PD0_OUTPUT_ENABLE					1
	#define PB1_OUTPUT_ENABLE					1
	#define PB2_OUTPUT_ENABLE					1
	#define PB3_OUTPUT_ENABLE					1
	#define PB4_OUTPUT_ENABLE					1
	#define PB5_OUTPUT_ENABLE					1
	#define PB6_OUTPUT_ENABLE					1
	#define PB7_OUTPUT_ENABLE					1

	#define PC0_OUTPUT_ENABLE					1
	#define PC1_OUTPUT_ENABLE					1
	#define PD2_OUTPUT_ENABLE					1
	#define PD3_OUTPUT_ENABLE					1
	#define PC4_OUTPUT_ENABLE					1
	#define PC5_OUTPUT_ENABLE					1
	#define PC6_OUTPUT_ENABLE					1
	#define PC7_OUTPUT_ENABLE					1
#endif  //end of DEBUG_GPIO_ENABLE








/////////////////// set default   姒涙顓荤拋鍓х枂////////////////

#include "../common/default_config.h"
