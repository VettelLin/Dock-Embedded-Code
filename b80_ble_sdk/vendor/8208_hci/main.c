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
//#include "vendor/common/calibration/calibration.h"
#include "common/compiler.h"
#include "app.h"
#include "app_config.h"
#include "app_adc.h"
#include "app_led_key.h"
#include "app_pwm.h"
//#include "drivers/driver.h"
#include "app_dma.h"
//extern void user_init();
extern u16 global_clock;
extern u8 G_Ct;
extern volatile float temp1;
extern u8 pwm_on_time;
extern u8 pwm_on_time1;
u16 time_con = 0;
u16 pwm_time_con = 0;
u16 pwm1_time_con = 0;
time_state_info_t time_on_off_star = off;
u8 g_led_switch = 0;
u8 r_led_switch = 0;
//time_state_info_t half_h_star = off;

/**
 * @brief   IRQ handler
 * @param   none.
 * @return  none.
 */
_attribute_ram_code_ void irq_handler(void)
{
	if(timer_get_interrupt_status(FLD_TMR_STA_TMR0))
	{
		timer_clear_interrupt_status(FLD_TMR_STA_TMR0); //clear irq status
		//APP_TRC("time_con = %d,global_clock = %d\r\n",time_con,global_clock);
		if(time_on_off_star == on){//如果秒开关打开=1
			time_con ++;
		}

		else{
			if(time_con != 0){
				time_con = 0;
			}
		}
		if(g_led_switch==1){
			app_led_green_toggle();
		}
		if(r_led_switch == 1){
			app_led_RED_toggle();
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
	}

if(pwm_get_interrupt_status(PWM_IRQ_PWM0_FRAME)){
				pwm_clear_interrupt_status(PWM_IRQ_PWM0_FRAME);
				//cnt++;
			}
if(dma_chn_irq_status_get() & FLD_DMA_CHN_UART_RX)//数据接收中断
	{
		//for(int i = 0;i < rec_buff[0]+4; i++){
		//    printf("rec_buff[%1d] %1x\r\n",i,rec_buff[i]);
		// }
		//read_success = 1;
		//数据处理函数(改为通知函数将数据上传)
		 dma_chn_irq_status_clr(FLD_DMA_CHN_UART_RX);

		rx_handle();

		//uart_dmairq_rx_cnt++;

	}
#if (GPIO_MODE == GPIO_IRQ )

	if((reg_irq_src & FLD_IRQ_GPIO_EN)==FLD_IRQ_GPIO_EN){
		reg_irq_src |= FLD_IRQ_GPIO_EN; // clear the relevant irq
			//gpio_irq_cnt++;
#if (GPIO_DEMO_MODE == GPIO_DEMO_KEY)
			//gpio_write(LED2, 1);
#elif (GPIO_DEMO_MODE == GPIO_DEMO_SQUARE_WAVE)
			gpio_toggle(LED2);
#endif
	}

#elif(GPIO_MODE == GPIO_IRQ_RSIC0)

	if((reg_irq_src & FLD_IRQ_GPIO_RISC0_EN)==FLD_IRQ_GPIO_RISC0_EN){
		reg_irq_src |= FLD_IRQ_GPIO_RISC0_EN; // clear the relevant irq
			gpio_irq_cnt++;
#if (GPIO_DEMO_MODE == GPIO_DEMO_KEY)
			gpio_write(LED3, 1);
#elif (GPIO_DEMO_MODE == GPIO_DEMO_SQUARE_WAVE)
			gpio_toggle(LED3);
#endif
	}

#elif(GPIO_MODE == GPIO_IRQ_RSIC1)

	if((reg_irq_src & FLD_IRQ_GPIO_RISC1_EN)==FLD_IRQ_GPIO_RISC1_EN){
		reg_irq_src |= FLD_IRQ_GPIO_RISC1_EN; // clear the relevant irq

			gpio_irq_cnt++;
#if (GPIO_DEMO_MODE == GPIO_DEMO_KEY)
			gpio_write(LED4, 1);
#elif (GPIO_DEMO_MODE == GPIO_DEMO_SQUARE_WAVE)
			gpio_toggle(LED4);
#endif
	}
#elif((GPIO_MODE == GPIO_SEL_IRQ_SRC)&&(MCU_CORE_B80))
	static unsigned char gpio_irqsrc;
#if (GPIO_DEMO_MODE == GPIO_DEMO_KEY)
	gpio_irqsrc = (reg_gpio_irq_from_pad & KEY1);
	if(gpio_irqsrc)
	{
		reg_gpio_irq_from_pad |= KEY1;
		gpio_irq_cnt++;
		gpio_write(LED1, 1);
	}
#elif (GPIO_DEMO_MODE == GPIO_DEMO_SQUARE_WAVE)
	gpio_irqsrc = (reg_gpio_irq_from_pad & IRQ_PIN);
	if(gpio_irqsrc)
	{
		reg_gpio_irq_from_pad |= IRQ_PIN;
		gpio_irq_cnt++;
		gpio_toggle(LED1);
	}
#endif
#endif
}



/**
 * @brief		This is main function
 * @param[in]	none
 * @return      none
 */
int main (void) {
	cpu_wakeup_init(EXTERNAL_XTAL_24M);
	wd_32k_stop();

	//Note: This function must be called, otherwise an abnormal situation may occur.
	//Called immediately after cpu_wakeup_init, set in other positions, some calibration values may not take effect.

	//user_read_otp_value_calib();

	clock_init(SYS_CLK_TYPE);

	gpio_init(0);

	user_init_normal();
	//运行自检程序,(如果正常亮绿灯继续往下,如果异常while(1)亮红灯,)
	g_led_switch = 0;
	r_led_switch = 0;
	app_led_RED_on();
	app_led_green_off();
	get_adc4_velu();
	slf_check();
	#if (MODULE_WATCHDOG_ENABLE)
		wd_set_interval_ms(WATCHDOG_INIT_TIMEOUT,CLOCK_SYS_CLOCK_1MS);
		wd_start();
	#endif

	while (1) {
		#if (MODULE_WATCHDOG_ENABLE)
			wd_clear(); //clear watch dog
		#endif
		main_loop ();

	}
	return 0;
}

