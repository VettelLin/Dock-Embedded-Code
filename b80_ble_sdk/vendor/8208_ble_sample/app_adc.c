/********************************************************************************************************
 * @file     app_buffer.c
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
#include "app_adc.h"
//#include "math.h"
#include "drivers/printf.h"
//#include "app_buffer.h"
//#include "drivers/printf.h"
//#include "stdio.h"
//#include "stdlib.h"

float base_val = 0.0;
volatile u32 base1_val;
/*volatile u32 base2_val;
volatile u32 base3_val;
volatile u32 base4_val;
volatile u32 base5_val;*/

volatile float temp1;
volatile float temp2;
volatile float temp3;
/*volatile u8 temp2;
volatile u8 temp3;
volatile u8 temp4;
volatile u8 temp5;*/

void user_adc_init(void){
	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
	adc_init();
}
/**
 * @brief	ADC5 初始化
 * @param[in]  none.
 * @return     none.
 */
void user_adc5_init()
{	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
	adc_power_on_sar_adc(0);
	adc_base_init(GPIO_ADC1);
	adc_set_ain_pre_scaler(ADC_PRESCALER_1);//ADC pre_scaling default value is ADC_PRESCALER_1F8, it can change after adc_base_init().
	analog_write (anareg_adc_res_m, RES14 | FLD_ADC_EN_DIFF_CHN_M);//14位分辨率.
	adc_set_ain_chn_misc(ADC1_INPUT_PCHN, GND);//设置ADC差分模式
	adc_power_on_sar_adc(1);		//设置好ADC参数后，打开ADC电源控制位
}

/**
 * @brief	ADC4 初始化
 * @param[in]  none.
 * @return     none.
 */
void user_adc4_init()
{	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);

	adc_power_on_sar_adc(0);
	adc_base_init(GPIO_ADC2);//
	adc_set_ain_pre_scaler(ADC_PRESCALER_1);//ADC pre_scaling默认值为ADC_PRESCALER_1F8，可在adc_base_init()后更改。
	analog_write (anareg_adc_res_m, RES14 | FLD_ADC_EN_DIFF_CHN_M);//14位分辨率.
	adc_set_ain_chn_misc(ADC2_INPUT_PCHN, GND);//设置ADC差分模式
	adc_power_on_sar_adc(1);		//设置好ADC参数后，打开ADC电源控制位

}

/**
 * @brief	ADC2 初始化
 * @param[in]  none.
 * @return     none.
 */
void user_adc3_init()
{	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
	adc_power_on_sar_adc(0);
	adc_base_init(GPIO_ADC3);
	adc_set_ain_pre_scaler(ADC_PRESCALER_1);//ADC pre_scaling默认值为ADC_PRESCALER_1F8，可在adc_base_init()后更改。
	analog_write (anareg_adc_res_m, RES14 | FLD_ADC_EN_DIFF_CHN_M);//14位分辨率.
	adc_set_ain_chn_misc(ADC3_INPUT_PCHN, GND);//设置ADC差分模式
	adc_power_on_sar_adc(1);		//设置好ADC参数后，打开ADC电源控制位
}

/**
 * @brief	ADC2 初始化
 * @param[in]  none.
 * @return     none.
 */
void user_adc2_init()
{	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
	adc_power_on_sar_adc(0);
	adc_base_init(GPIO_ADC4);
	adc_set_ain_pre_scaler(ADC_PRESCALER_1);//ADC pre_scaling默认值为ADC_PRESCALER_1F8，可在adc_base_init()后更改。
	analog_write (anareg_adc_res_m, RES14 | FLD_ADC_EN_DIFF_CHN_M);//14位分辨率.
	adc_set_ain_chn_misc(ADC4_INPUT_PCHN, GND);//设置ADC差分模式
	adc_power_on_sar_adc(1);		//设置好ADC参数后，打开ADC电源控制位
}

/**
 * @brief	ADC2 初始化
 * @param[in]  none.
 * @return     none.
 */
void user_adc1_init()
{	//APP_TRC("APPS:__%s__\r\n", __FUNCTION__);
	adc_power_on_sar_adc(0);
	adc_base_init(GPIO_ADC5);
	adc_set_ain_pre_scaler(ADC_PRESCALER_1);//ADC pre_scaling默认值为ADC_PRESCALER_1F8，可在adc_base_init()后更改。
	analog_write (anareg_adc_res_m, RES14 | FLD_ADC_EN_DIFF_CHN_M);//14位分辨率.
	adc_set_ain_chn_misc(ADC5_INPUT_PCHN, GND);//设置ADC差分模式
	adc_power_on_sar_adc(1);		//设置好ADC参数后，打开ADC电源控制位
}


/**
 * @brief	获取ADC1的电压值
 * @param[in]  none.
 * @return     none.
 */
u16 get_adc1_velu(void){
	 //APP_TRC("%s: \r\n", __FUNCTION__);
	 user_adc1_init();
	base1_val = adc_sample_and_get_result();
	//printf("base1_val=%d\r\n",base1_val);
	base_val = (float)base1_val/1000;
	//printf("base_val=%f\r\n",base_val);
	return base1_val;
}

/**
 * @brief	获取ADC2的电压值
 * @param[in]  none.
 * @return     none.
 */
u16 get_adc2_velu(void){
	// APP_TRC("%s: \r\n", __FUNCTION__);
	 user_adc2_init();
	base1_val = adc_sample_and_get_result();
	//printf("base1_val=%d\r\n",base1_val);
	base_val = (float)base1_val/1000;
	//printf("base_val=%f\r\n",base_val);
	return base1_val;
}
/**
 * @brief	获取ADC3的电压值
 * @param[in]  none.
 * @return     none.
 */
u16 get_adc3_velu(void){
	 //APP_TRC("%s: \r\n", __FUNCTION__);
	 user_adc3_init();
	base1_val = adc_sample_and_get_result();
	//printf("base1_val=%d\r\n",base1_val);
	base_val = (float)base1_val/1000;
	//printf("base_val=%f\r\n",base_val);
	return base1_val;
}

/**
 * @brief	获取ADC4的电压值
 * @param[in]  none.
 * @return     none.
 */
u16 get_adc4_velu(void){
	 //APP_TRC("%s: \r\n", __FUNCTION__);
	 user_adc4_init();
	 //sleep_ms(4);
	base1_val = adc_sample_and_get_result();
	//printf("base1_val=%d\r\n",base1_val);
	base_val = (float)base1_val/1000;
	//printf("base_val=%f\r\n",base_val);
	return base1_val;
}

/**
 * @brief	获取ADC5的电压值
 * @param[in]  none.
 * @return     none.
 */
u16 get_adc5_velu(void){
	// APP_TRC("%s: \r\n", __FUNCTION__);
	 user_adc5_init();
	 base1_val = adc_sample_and_get_result();
	 //printf("base1_val=%d\r\n",base1_val);
	 base_val = (float)base1_val/1000;
	 //printf("base_val=%f\r\n",base_val);
	 return base1_val;
}


float MYLOG(float a)
{
    int N = 1000;//我们取了前15+1项来估算
    int k, nk;
    float x, xx, y;
    x = (a - 1) / (a + 1);
    xx = x * x;
    nk = 2 * N + 1;
    y = 1.0 / nk;
    for (k = N; k > 0; k--)
    {
        nk = nk - 2;
        y = 1.0 / nk + xx * y;

    }
    return 2.0 * x * y;

}


/**
 * @brief	ADC的电压转换为温度
 * @param[in]  电压.
 * @return     温度.
 */
float adc_velu_to_temp(void){

	 //APP_TRC("%s: \r\n", __FUNCTION__);

	 float Rt ;//Rt是热敏电阻在所求温度下的标称阻值 :
	//电压对应电阻，电阻对应温度，

	 Rt = (base_val * 20000)/(3.3-base_val);
	 //APP_TRC("Rt = %f \r\n", Rt);
	 float Rp=10000.0; //10K
	 float T2 =298.15; //T2=(273.15+25Rt 是热敏电阳在T1温度下的阴值:
	 float Bx = 3380.0;//Old B values is B = 3435.0.
	 float Ka = 273.15;
	 //float RX ;
	 float temp;

	temp = 1 / ((1 / Bx) * MYLOG(Rt/Rp) +( 1 / T2));//1/(((MYLOG(Rt/Rp))/Bx) + (1/T2));
	//APP_TRC("temp = %f \r\n", temp);
	temp = (temp - Ka + 0.5);
	temp1 = temp;
	temp2 = temp;
	temp3 = temp;
	//APP_TRC("temp = %f \r\n", temp);
	return temp;
}

