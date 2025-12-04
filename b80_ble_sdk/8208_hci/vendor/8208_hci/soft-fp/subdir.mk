################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../vendor/8208_hci/soft-fp/adddf3.c \
../vendor/8208_hci/soft-fp/addsf3.c \
../vendor/8208_hci/soft-fp/clzsi2.c \
../vendor/8208_hci/soft-fp/divdf3.c \
../vendor/8208_hci/soft-fp/divsf3.c \
../vendor/8208_hci/soft-fp/eqdf2.c \
../vendor/8208_hci/soft-fp/eqsf2.c \
../vendor/8208_hci/soft-fp/extendsfdf2.c \
../vendor/8208_hci/soft-fp/fixdfdi.c \
../vendor/8208_hci/soft-fp/fixdfsi.c \
../vendor/8208_hci/soft-fp/fixsfdi.c \
../vendor/8208_hci/soft-fp/fixsfsi.c \
../vendor/8208_hci/soft-fp/fixtfdi.c \
../vendor/8208_hci/soft-fp/fixtfsi.c \
../vendor/8208_hci/soft-fp/fixunsdfdi.c \
../vendor/8208_hci/soft-fp/fixunsdfsi.c \
../vendor/8208_hci/soft-fp/fixunssfdi.c \
../vendor/8208_hci/soft-fp/fixunssfsi.c \
../vendor/8208_hci/soft-fp/fixunstfdi.c \
../vendor/8208_hci/soft-fp/fixunstfsi.c \
../vendor/8208_hci/soft-fp/floatdidf.c \
../vendor/8208_hci/soft-fp/floatdisf.c \
../vendor/8208_hci/soft-fp/floatsidf.c \
../vendor/8208_hci/soft-fp/floatsisf.c \
../vendor/8208_hci/soft-fp/floatundidf.c \
../vendor/8208_hci/soft-fp/floatundisf.c \
../vendor/8208_hci/soft-fp/floatunsidf.c \
../vendor/8208_hci/soft-fp/floatunsisf.c \
../vendor/8208_hci/soft-fp/gedf2.c \
../vendor/8208_hci/soft-fp/gesf2.c \
../vendor/8208_hci/soft-fp/ledf2.c \
../vendor/8208_hci/soft-fp/lesf2.c \
../vendor/8208_hci/soft-fp/muldf3.c \
../vendor/8208_hci/soft-fp/mulsf3.c \
../vendor/8208_hci/soft-fp/negdf2.c \
../vendor/8208_hci/soft-fp/negsf2.c \
../vendor/8208_hci/soft-fp/sqrtdf2.c \
../vendor/8208_hci/soft-fp/sqrtsf2.c \
../vendor/8208_hci/soft-fp/subdf3.c \
../vendor/8208_hci/soft-fp/subsf3.c \
../vendor/8208_hci/soft-fp/truncdfsf2.c \
../vendor/8208_hci/soft-fp/trunctfdf2.c \
../vendor/8208_hci/soft-fp/trunctfsf2.c \
../vendor/8208_hci/soft-fp/unorddf2.c \
../vendor/8208_hci/soft-fp/unordsf2.c 

OBJS += \
./vendor/8208_hci/soft-fp/adddf3.o \
./vendor/8208_hci/soft-fp/addsf3.o \
./vendor/8208_hci/soft-fp/clzsi2.o \
./vendor/8208_hci/soft-fp/divdf3.o \
./vendor/8208_hci/soft-fp/divsf3.o \
./vendor/8208_hci/soft-fp/eqdf2.o \
./vendor/8208_hci/soft-fp/eqsf2.o \
./vendor/8208_hci/soft-fp/extendsfdf2.o \
./vendor/8208_hci/soft-fp/fixdfdi.o \
./vendor/8208_hci/soft-fp/fixdfsi.o \
./vendor/8208_hci/soft-fp/fixsfdi.o \
./vendor/8208_hci/soft-fp/fixsfsi.o \
./vendor/8208_hci/soft-fp/fixtfdi.o \
./vendor/8208_hci/soft-fp/fixtfsi.o \
./vendor/8208_hci/soft-fp/fixunsdfdi.o \
./vendor/8208_hci/soft-fp/fixunsdfsi.o \
./vendor/8208_hci/soft-fp/fixunssfdi.o \
./vendor/8208_hci/soft-fp/fixunssfsi.o \
./vendor/8208_hci/soft-fp/fixunstfdi.o \
./vendor/8208_hci/soft-fp/fixunstfsi.o \
./vendor/8208_hci/soft-fp/floatdidf.o \
./vendor/8208_hci/soft-fp/floatdisf.o \
./vendor/8208_hci/soft-fp/floatsidf.o \
./vendor/8208_hci/soft-fp/floatsisf.o \
./vendor/8208_hci/soft-fp/floatundidf.o \
./vendor/8208_hci/soft-fp/floatundisf.o \
./vendor/8208_hci/soft-fp/floatunsidf.o \
./vendor/8208_hci/soft-fp/floatunsisf.o \
./vendor/8208_hci/soft-fp/gedf2.o \
./vendor/8208_hci/soft-fp/gesf2.o \
./vendor/8208_hci/soft-fp/ledf2.o \
./vendor/8208_hci/soft-fp/lesf2.o \
./vendor/8208_hci/soft-fp/muldf3.o \
./vendor/8208_hci/soft-fp/mulsf3.o \
./vendor/8208_hci/soft-fp/negdf2.o \
./vendor/8208_hci/soft-fp/negsf2.o \
./vendor/8208_hci/soft-fp/sqrtdf2.o \
./vendor/8208_hci/soft-fp/sqrtsf2.o \
./vendor/8208_hci/soft-fp/subdf3.o \
./vendor/8208_hci/soft-fp/subsf3.o \
./vendor/8208_hci/soft-fp/truncdfsf2.o \
./vendor/8208_hci/soft-fp/trunctfdf2.o \
./vendor/8208_hci/soft-fp/trunctfsf2.o \
./vendor/8208_hci/soft-fp/unorddf2.o \
./vendor/8208_hci/soft-fp/unordsf2.o 


# Each subdirectory must supply rules for building sources it contributes
vendor/8208_hci/soft-fp/%.o: ../vendor/8208_hci/soft-fp/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: TC32 Compiler'
	tc32-elf-gcc -ffunction-sections -fdata-sections -I"C:\Updated Software V3.00 aiPOCT Dock Bluetooth PID\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk" -I"C:\Updated Software V3.00 aiPOCT Dock Bluetooth PID\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk\drivers" -I"C:\Updated Software V3.00 aiPOCT Dock Bluetooth PID\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk\common" -I"C:\Updated Software V3.00 aiPOCT Dock Bluetooth PID\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk\vendor\common" -D__PROJECT_B80_HCI__=1 -DCHIP_TYPE=CHIP_TYPE_8208 -Wall -O2 -fpack-struct -fshort-enums -finline-small-functions -std=gnu99 -fshort-wchar -fms-extensions -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


