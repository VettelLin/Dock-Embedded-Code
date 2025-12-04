################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../vendor/8208_hci/app.c \
../vendor/8208_hci/app_adc.c \
../vendor/8208_hci/app_dma.c \
../vendor/8208_hci/app_led_key.c \
../vendor/8208_hci/app_pwm.c \
../vendor/8208_hci/app_time.c \
../vendor/8208_hci/main.c 

OBJS += \
./vendor/8208_hci/app.o \
./vendor/8208_hci/app_adc.o \
./vendor/8208_hci/app_dma.o \
./vendor/8208_hci/app_led_key.o \
./vendor/8208_hci/app_pwm.o \
./vendor/8208_hci/app_time.o \
./vendor/8208_hci/main.o 


# Each subdirectory must supply rules for building sources it contributes
vendor/8208_hci/%.o: ../vendor/8208_hci/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: TC32 Compiler'
	tc32-elf-gcc -ffunction-sections -fdata-sections -I"C:\Updated Software V3.00 aiPOCT Dock Bluetooth PID\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk" -I"C:\Updated Software V3.00 aiPOCT Dock Bluetooth PID\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk\drivers" -I"C:\Updated Software V3.00 aiPOCT Dock Bluetooth PID\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk\common" -I"C:\Updated Software V3.00 aiPOCT Dock Bluetooth PID\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk\vendor\common" -D__PROJECT_B80_HCI__=1 -DCHIP_TYPE=CHIP_TYPE_8208 -Wall -O2 -fpack-struct -fshort-enums -finline-small-functions -std=gnu99 -fshort-wchar -fms-extensions -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


