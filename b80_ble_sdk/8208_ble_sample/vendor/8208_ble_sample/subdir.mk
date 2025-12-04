################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../vendor/8208_ble_sample/app.c \
../vendor/8208_ble_sample/app_adc.c \
../vendor/8208_ble_sample/app_att.c \
../vendor/8208_ble_sample/app_buffer.c \
../vendor/8208_ble_sample/app_dma.c \
../vendor/8208_ble_sample/app_led_key.c \
../vendor/8208_ble_sample/app_pwm.c \
../vendor/8208_ble_sample/app_time.c \
../vendor/8208_ble_sample/main.c \
../vendor/8208_ble_sample/spp.c 

OBJS += \
./vendor/8208_ble_sample/app.o \
./vendor/8208_ble_sample/app_adc.o \
./vendor/8208_ble_sample/app_att.o \
./vendor/8208_ble_sample/app_buffer.o \
./vendor/8208_ble_sample/app_dma.o \
./vendor/8208_ble_sample/app_led_key.o \
./vendor/8208_ble_sample/app_pwm.o \
./vendor/8208_ble_sample/app_time.o \
./vendor/8208_ble_sample/main.o \
./vendor/8208_ble_sample/spp.o 


# Each subdirectory must supply rules for building sources it contributes
vendor/8208_ble_sample/%.o: ../vendor/8208_ble_sample/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: TC32 Compiler'
	tc32-elf-gcc -ffunction-sections -fdata-sections -I"C:\07-17-25 Version 3 of In-House Validation Workflow\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk" -I"C:\07-17-25 Version 3 of In-House Validation Workflow\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk\drivers" -I"C:\07-17-25 Version 3 of In-House Validation Workflow\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk\common" -I"C:\07-17-25 Version 3 of In-House Validation Workflow\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk\vendor\common" -D__PROJECT_B80_BLE_SAMPLE__=1 -DCHIP_TYPE=CHIP_TYPE_8208 -Wall -O2 -fpack-struct -fshort-enums -finline-small-functions -std=gnu99 -fshort-wchar -fms-extensions -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


