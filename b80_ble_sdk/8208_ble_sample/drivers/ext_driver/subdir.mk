################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../drivers/ext_driver/software_pa.c \
../drivers/ext_driver/software_uart.c 

OBJS += \
./drivers/ext_driver/software_pa.o \
./drivers/ext_driver/software_uart.o 


# Each subdirectory must supply rules for building sources it contributes
drivers/ext_driver/%.o: ../drivers/ext_driver/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: TC32 Compiler'
	tc32-elf-gcc -ffunction-sections -fdata-sections -I"C:\07-17-25 Version 3 of In-House Validation Workflow\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk" -I"C:\07-17-25 Version 3 of In-House Validation Workflow\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk\drivers" -I"C:\07-17-25 Version 3 of In-House Validation Workflow\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk\common" -I"C:\07-17-25 Version 3 of In-House Validation Workflow\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk\vendor\common" -D__PROJECT_B80_BLE_SAMPLE__=1 -DCHIP_TYPE=CHIP_TYPE_8208 -Wall -O2 -fpack-struct -fshort-enums -finline-small-functions -std=gnu99 -fshort-wchar -fms-extensions -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


