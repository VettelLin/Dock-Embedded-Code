################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../drivers/adc.c \
../drivers/aes.c \
../drivers/analog.c \
../drivers/bsp.c \
../drivers/clock.c \
../drivers/emi.c \
../drivers/flash.c \
../drivers/gpio.c \
../drivers/i2c.c \
../drivers/ir_learn.c \
../drivers/keyscan.c \
../drivers/printf.c \
../drivers/qdec.c \
../drivers/s7816.c \
../drivers/spi.c \
../drivers/timer.c \
../drivers/uart.c \
../drivers/usbhw.c \
../drivers/watchdog.c 

OBJS += \
./drivers/adc.o \
./drivers/aes.o \
./drivers/analog.o \
./drivers/bsp.o \
./drivers/clock.o \
./drivers/emi.o \
./drivers/flash.o \
./drivers/gpio.o \
./drivers/i2c.o \
./drivers/ir_learn.o \
./drivers/keyscan.o \
./drivers/printf.o \
./drivers/qdec.o \
./drivers/s7816.o \
./drivers/spi.o \
./drivers/timer.o \
./drivers/uart.o \
./drivers/usbhw.o \
./drivers/watchdog.o 


# Each subdirectory must supply rules for building sources it contributes
drivers/%.o: ../drivers/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: TC32 Compiler'
	tc32-elf-gcc -ffunction-sections -fdata-sections -I"C:\07-17-25 Version 3 of In-House Validation Workflow\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk" -I"C:\07-17-25 Version 3 of In-House Validation Workflow\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk\drivers" -I"C:\07-17-25 Version 3 of In-House Validation Workflow\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk\common" -I"C:\07-17-25 Version 3 of In-House Validation Workflow\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk\vendor\common" -D__PROJECT_B80_BLE_SAMPLE__=1 -DCHIP_TYPE=CHIP_TYPE_8208 -Wall -O2 -fpack-struct -fshort-enums -finline-small-functions -std=gnu99 -fshort-wchar -fms-extensions -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


