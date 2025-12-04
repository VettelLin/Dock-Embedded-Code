/********************************************************************************************************
 * @file     app_buffer.h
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

#ifndef _APP_ADC_H_
#define _APP_ADC_H_

#define ADC1_INPUT_PCHN			B2P    //corresponding  ADC_InputPchTypeDef in adc.h
#define GPIO_ADC1         		ADC_GPIO_PB2

#define ADC2_INPUT_PCHN			B3P    //corresponding  ADC_InputPchTypeDef in adc.h
#define GPIO_ADC2         		ADC_GPIO_PB3

#define ADC3_INPUT_PCHN			B4P    //corresponding  ADC_InputPchTypeDef in adc.h
#define GPIO_ADC3         		ADC_GPIO_PB4

#define ADC4_INPUT_PCHN			B5P    //corresponding  ADC_InputPchTypeDef in adc.h
#define GPIO_ADC4         		ADC_GPIO_PB5

#define ADC5_INPUT_PCHN			B6P    //corresponding  ADC_InputPchTypeDef in adc.h
#define GPIO_ADC5         		ADC_GPIO_PB6


/**
 * @brief	ADC ≥ı ºªØ
 * refer to BLE SPEC "4.5.10 Data PDU length management" & "2.4.2.21 LL_LENGTH_REQ and LL_LENGTH_RSP"
 * usage limitation:
 * 1. should be in range of 27 ~ 251
 */
void user_adc_init(void);
float adc_velu_to_temp(void);
float log1(u16 argc);
u16 get_adc1_velu(void);
u16 get_adc2_velu(void);
u16 get_adc3_velu(void);
u16 get_adc4_velu(void);
u16 get_adc5_velu(void);

#endif /* _APP_adc_H_ */
