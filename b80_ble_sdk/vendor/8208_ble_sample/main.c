/********************************************************************************************************
 * @file     main.c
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
#include "app.h"
#include "app_att.h"
#include "app_buffer.h"
#include "common/compiler.h"
#include "flash.h"
#include "app_adc.h"
#include "app_led_key.h"
#include "app_pwm.h"
#include "app_dma.h"

/**
 * @brief   IRQ handlerå©µç‚´åž¶éŽ¼â•…å´¢æµ å¬ªè“Ÿé–¸ãƒ®å‰™ç»€å‚žæŸ•æ¾¶å �åŠšç¼‚å¶�æ‹·
 * @param   none.
 * @return  none.
 */
extern unsigned char uart_dmairq_rx_cnt;
extern unsigned char uart_dmairq_tx_cnt;
extern unsigned char uart_dma_send_flag;

u8 read_success;
u8 time_conm = 0;
u8 work_mode = 0;
u8 ver_sf = 01;
extern u16 global_clock;
extern u8 G_Ct;
extern volatile float temp1;
extern volatile float temp2;
extern volatile float temp3;
extern u8 pwm_on_time;
extern u8 pwm_on_time1;
extern bool yellow_on;//true  false
extern bool yellow_twinkle;//true  false
bool yellow_statr = false;//true  false
bool self_check_active = false;
u16 time_con = 0;
u16 pwm_time_con = 0;
u16 pwm1_time_con = 0;
time_state_info_t time_on_off_star = off;
u8 g_led_switch = 0;
u8 r_led_switch = 0;
extern unsigned char rec_buff[];

_attribute_ram_code_ void irq_handler(void)
{
	blc_sdk_irq_handler();
	/************ test1 irq ***************/
if(reg_irq_src & FLD_IRQ_GPIO_EN)
{
	reg_irq_src = FLD_IRQ_GPIO_EN;                         // clear irq_gpio irq flag
	//printf ("test1 irq !\n");
}
if(timer_get_interrupt_status(FLD_TMR_STA_TMR0))
	{	
		timer_clear_interrupt_status(FLD_TMR_STA_TMR0); //clear irq status
//		APP_TRC("FLD_TMR_STA_TMR0\r\n");
		if(time_on_off_star == on){//å¦‚æžœç§’å¼€å…³æ‰“å¼€=1
			time_con ++;
		}
		else{
			if(time_con != 0){
				time_con = 0;
			}
		}
		if (self_check_active) {
		        // Force yellow LED during self-check
		        app_led_green_on();
		        app_led_RED_on();
		    }

		if(yellow_on != TRUE && yellow_twinkle != TRUE){
			if(g_led_switch==1){
				app_led_green_toggle();
			}
			if(r_led_switch == 1){
				app_led_RED_toggle();
				//APP_TRC("r_led_switch == 1\r\n");
			}
		}
		if(pwm_on_time == 1){
			pwm_time_con++;
		}
		else{
			pwm_time_con = 0;
		}
		if(pwm_on_time1 == 1){
			pwm1_time_con++;
		}
		else{
			pwm1_time_con = 0;
		}
		if(G_Ct == 1){
			global_clock++;
		}
		else{
			global_clock = 0;
		}
		if(yellow_on == TRUE || yellow_twinkle == TRUE){
			static u8 yellow_cont = 0;

			if(yellow_on == TRUE){
				//æ‰“å¼€é»„ç�¯
				if(led_state.green != LED_STATUS_ON || led_state.RED != LED_STATUS_ON){
					app_led_RED_on();
					app_led_green_on();
				}
				if(yellow_cont > 5){
					yellow_on = FALSE;//true
					yellow_cont = 0;
				}
			}
			else if(yellow_twinkle == TRUE){
				//é—ªé»„ç�¯

				if(yellow_cont%2 == 0 ){//|| led_state.RED == LED_STATUS_ON
					yellow_statr = TRUE;
				}
				else {//if(led_state.green == LED_STATUS_OFF || led_state.RED == LED_STATUS_OFF)
					yellow_statr = FALSE;
				}
				if(yellow_cont > 5){
					yellow_twinkle = FALSE;
					yellow_cont = 0;
				}
			}
			yellow_cont++;
		}
	}

if(timer_get_interrupt_status(FLD_TMR_STA_TMR1))
	{	
		timer_clear_interrupt_status(FLD_TMR_STA_TMR1); //clear irq status
		//printf ("irq1 TMR1!\n");
		//tx_func();
	}

/************* test2 irg risc0 *************/
if(reg_irq_src & FLD_IRQ_GPIO_RISC0_EN)
{
	reg_irq_src = FLD_IRQ_GPIO_RISC0_EN;
	//printf ("test2 irq risce0 !In");            			   // clear irq_gpio irq flag
}	
/************* test3 irg riscl *************/
if(reg_irq_src & FLD_IRQ_GPIO_RISC1_EN)
{	reg_irq_src = FLD_IRQ_GPIO_RISC1_EN;
	//printf ("test3 irq risc1!\n");                 		   // clear irq_gpio irq  flag
}

if(reg_uart_status1 & FLD_UART_TX_DONE)//é—�è½°èƒ¶æ¾§æ¥€ç•µæ¸šï¿½å®•ï½‰å¹‹é””å…¼å«¹å¨´ï½‡æŸ‰é�˜î„„æŸ¡é�Œï¸½å«¹
	{
		//uart_dmairq_tx_cnt++;
		//uart_dma_send_flag = 1;
		//uart_clr_tx_done();
	}

if(dma_chn_irq_status_get() & FLD_DMA_CHN_UART_RX)//é—�è½°èƒ¶æ¾§æ¥€ç•µæ¸šï¿½éªžæŽ—å¦·é””èŠ¥æ¯†æ¿žæˆžæ�©é�˜ä»‹å¼»é”Ÿï¿½
	{
		//dma_chn_irq_status_clr(FLD_DMA_CHN_UART_RX);
		//read_success = 1;
		//uart_dmairq_rx_cnt++;
	}
}

/**
 * @brief		This is main function
 * @param[in]	none
 * @return      none
 */
#if (PM_DEEPSLEEP_RETENTION_ENABLE)
_attribute_ram_code_sec_noinline_
#endif
int main(void)
{
	#if (BLE_APP_PM_ENABLE)
		#if (SAVE_RAM_CODE_ENABLE)
			blc_pm_select_internal_32k_crystal_save_ram();
		#else
			blc_pm_select_internal_32k_crystal();
		#endif
	#endif
	#if (BLE_OTA_SERVER_ENABLE && (FLASH_SIZE_OPTION == FLASH_SIZE_OPTION_128K))
		blc_ota_setFirmwareSizeAndBootAddress(56, MULTI_BOOT_ADDR_0x10000);
	#endif
	cpu_wakeup_init(EXTERNAL_XTAL_24M);
	int deepRetWakeUp = pm_is_MCU_deepRetentionWakeup();  //MCU deep retention wakeUp
	rf_ble_1m_param_init();
	clock_init(SYS_CLK_TYPE);
	gpio_init( !deepRetWakeUp );  //analog resistance will keep available in deepSleep mode, so no need initialize again
	/* load customized freq_offset CAP value and TP value. î�¶*/
	blc_app_loadCustomizedParameters();
	user_init_normal();
	g_led_switch = 0;
	r_led_switch = 0;
	//app_led_RED_on();

	get_adc4_velu();
	irq_enable();

	app_led_RED_on();
	app_led_green_off();

	slf_check();

	#if (MODULE_WATCHDOG_ENABLE)
		wd_set_interval_ms(WATCHDOG_INIT_TIMEOUT,CLOCK_SYS_CLOCK_1MS);
		wd_start();
	#endif
    //irq_enable();
   // flash_read_data(0XF100, 1, &work_mode);
		app_OFF();
		//APP_TRC("1GPIO_ON_OFF) = %d,\r\n",gpio_read( GPIO_ON_OFF));
	while (1) {
		#if (MODULE_WATCHDOG_ENABLE)
			wd_clear(); //clear watch dog
		#endif
		if(yellow_twinkle == TRUE){
			if(yellow_statr == FALSE){//|| led_state.RED == LED_STATUS_ON
				app_led_green_off();
				app_led_RED_off();
			}
			else {//if(led_state.green == LED_STATUS_OFF || led_state.RED == LED_STATUS_OFF)
				app_led_green_on();
				app_led_RED_on();
			}
		}
		main_loop();
	}
}

