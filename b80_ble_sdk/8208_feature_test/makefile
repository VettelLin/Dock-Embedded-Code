################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include subdir.mk
-include vendor/common/subdir.mk
-include vendor/8208_feature/feature_soft_uart/subdir.mk
-include vendor/8208_feature/feature_soft_timer/subdir.mk
-include vendor/8208_feature/feature_slave_md/subdir.mk
-include vendor/8208_feature/feature_slave_dle/subdir.mk
-include vendor/8208_feature/feature_scan_in_adv_and_conn/subdir.mk
-include vendor/8208_feature/feature_phy_test/subdir.mk
-include vendor/8208_feature/feature_phy_conn/subdir.mk
-include vendor/8208_feature/feature_gatt_security/subdir.mk
-include vendor/8208_feature/feature_emi_test/subdir.mk
-include vendor/8208_feature/feature_backup/subdir.mk
-include vendor/8208_feature/feature_adv_power/subdir.mk
-include vendor/8208_feature/feature_adv_in_conn/subdir.mk
-include vendor/8208_feature/subdir.mk
-include drivers/subdir.mk
-include drivers/flash/subdir.mk
-include drivers/ext_driver/subdir.mk
-include common/subdir.mk
-include boot/subdir.mk
-include application/keyboard/subdir.mk
-include objects.mk

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
LST += \
8208_feature_test.lst \

FLASH_IMAGE += \

SIZEDUMMY += \
sizedummy \


# All Target
all: telink_b80_ble_single_connection_sdk.elf secondary-outputs

# Tool invocations
telink_b80_ble_single_connection_sdk.elf: $(OBJS) $(USER_OBJS)
	@echo 'Building target: $@'
	@echo 'Invoking: TC32 C Linker'
	tc32-elf-ld --gc-sections -L"C:\04-22-25 Zebra More Advanced Software Oval Heater\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk\proj_lib" -T ../boot.link -o"telink_b80_ble_single_connection_sdk.elf" $(OBJS) $(USER_OBJS) $(LIBS)
	@echo 'Finished building target: $@'
	@echo ' '
	$(MAKE) --no-print-directory post-build

8208_feature_test.lst: telink_b80_ble_single_connection_sdk.elf
	@echo 'Invoking: TC32 Create Extended Listing'
	tc32-elf-objdump -x -D -l -S telink_b80_ble_single_connection_sdk.elf  >"8208_feature_test.lst"
	@echo 'Finished building: $@'
	@echo ' '

: telink_b80_ble_single_connection_sdk.elf
	@echo 'Create Flash image (binary format)'
	tc32-elf-objcopy telink_b80_ble_single_connection_sdk.elf
	@echo 'Finished building: $@'
	@echo ' '

sizedummy: telink_b80_ble_single_connection_sdk.elf
	@echo 'Invoking: Print Size'
	tc32-elf-size -t telink_b80_ble_single_connection_sdk.elf
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) $(FLASH_IMAGE)$(ELFS)$(OBJS)$(LST)$(SIZEDUMMY) telink_b80_ble_single_connection_sdk.elf
	-@echo ' '

post-build:
	-"C:\04-22-25 Zebra More Advanced Software Oval Heater\B80_BLE_Single_Connection_SDK (2)\b80_ble_sdk/tl_check_fw.sh"   8208_feature_test   telink_b80_ble_single_connection_sdk
	-@echo ' '

secondary-outputs: $(LST) $(FLASH_IMAGE) $(SIZEDUMMY)

.PHONY: all clean dependents
.SECONDARY: post-build

-include ../makefile.targets
