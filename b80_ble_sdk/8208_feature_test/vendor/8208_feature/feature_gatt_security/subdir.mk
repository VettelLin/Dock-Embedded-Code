################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../vendor/8208_feature/feature_gatt_security/app.c \
../vendor/8208_feature/feature_gatt_security/app_att.c \
../vendor/8208_feature/feature_gatt_security/app_buffer.c \
../vendor/8208_feature/feature_gatt_security/main.c 

OBJS += \
./vendor/8208_feature/feature_gatt_security/app.o \
./vendor/8208_feature/feature_gatt_security/app_att.o \
./vendor/8208_feature/feature_gatt_security/app_buffer.o \
./vendor/8208_feature/feature_gatt_security/main.o 


# Each subdirectory must supply rules for building sources it contributes
vendor/8208_feature/feature_gatt_security/%.o: ../vendor/8208_feature/feature_gatt_security/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: TC32 Compiler'
	tc32-elf-gcc -ffunction-sections -fdata-sections -I"C:\04-22-25 Zebra More Advanced Software Oval Heater\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk" -I"C:\04-22-25 Zebra More Advanced Software Oval Heater\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk\drivers" -I"C:\04-22-25 Zebra More Advanced Software Oval Heater\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk\common" -I"C:\04-22-25 Zebra More Advanced Software Oval Heater\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk\vendor\common" -D__PROJECT_B80_BLE_FEATURE__=1 -DCHIP_TYPE=CHIP_TYPE_8208 -Wall -O2 -fpack-struct -fshort-enums -finline-small-functions -std=gnu99 -fshort-wchar -fms-extensions -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


