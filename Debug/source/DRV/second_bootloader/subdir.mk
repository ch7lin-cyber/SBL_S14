################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../source/DRV/second_bootloader/_my_mcuBoot_Process.c \
../source/DRV/second_bootloader/crc32.c \
../source/DRV/second_bootloader/dimage.c \
../source/DRV/second_bootloader/kptl.c \
../source/DRV/second_bootloader/mcuboot.c \
../source/DRV/second_bootloader/memory.c \
../source/DRV/second_bootloader/sbl_api.c 

C_DEPS += \
./source/DRV/second_bootloader/_my_mcuBoot_Process.d \
./source/DRV/second_bootloader/crc32.d \
./source/DRV/second_bootloader/dimage.d \
./source/DRV/second_bootloader/kptl.d \
./source/DRV/second_bootloader/mcuboot.d \
./source/DRV/second_bootloader/memory.d \
./source/DRV/second_bootloader/sbl_api.d 

OBJS += \
./source/DRV/second_bootloader/_my_mcuBoot_Process.o \
./source/DRV/second_bootloader/crc32.o \
./source/DRV/second_bootloader/dimage.o \
./source/DRV/second_bootloader/kptl.o \
./source/DRV/second_bootloader/mcuboot.o \
./source/DRV/second_bootloader/memory.o \
./source/DRV/second_bootloader/sbl_api.o 


# Each subdirectory must supply rules for building sources it contributes
source/DRV/second_bootloader/%.o: ../source/DRV/second_bootloader/%.c source/DRV/second_bootloader/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -D__REDLIB__ -DCPU_LPC55S14JBD64 -DCPU_LPC55S14JBD64_cm33 -DSDK_OS_BAREMETAL -DSERIAL_PORT_TYPE_UART=1 -DSDK_DEBUGCONSOLE=1 -DCR_INTEGER_PRINTF -DPRINTF_FLOAT_ENABLE=0 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"E:\myGitHub\SBL_LPC55S14_Project\drivers" -I"E:\myGitHub\SBL_LPC55S14_Project\device" -I"E:\myGitHub\SBL_LPC55S14_Project\CMSIS" -I"E:\myGitHub\SBL_LPC55S14_Project\utilities" -I"E:\myGitHub\SBL_LPC55S14_Project\component\uart" -I"E:\myGitHub\SBL_LPC55S14_Project\component\serial_manager" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\include" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\class\ccid" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\output\source\device\class" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\include" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\source" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\source\lpcip3511" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\class" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\output\source\device" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\class\cdc" -I"E:\myGitHub\SBL_LPC55S14_Project\component\lists" -I"E:\myGitHub\SBL_LPC55S14_Project\component\osa" -I"E:\myGitHub\SBL_LPC55S14_Project\board" -I"E:\myGitHub\SBL_LPC55S14_Project\source\generated" -I"E:\myGitHub\SBL_LPC55S14_Project\drivers" -I"E:\myGitHub\SBL_LPC55S14_Project\source\DRV\usb_device" -I"E:\myGitHub\SBL_LPC55S14_Project\source\DRV\second_bootloader" -I"E:\myGitHub\SBL_LPC55S14_Project\source\DRV\UART" -I"E:\myGitHub\SBL_LPC55S14_Project\source\MID\Variables" -I"E:\myGitHub\SBL_LPC55S14_Project\source\MID\Routine" -I"E:\myGitHub\SBL_LPC55S14_Project\source\DRV" -I"E:\myGitHub\SBL_LPC55S14_Project\source\include" -I"E:\myGitHub\SBL_LPC55S14_Project\source\MID" -I"E:\myGitHub\SBL_LPC55S14_Project\device" -I"E:\myGitHub\SBL_LPC55S14_Project\CMSIS" -I"E:\myGitHub\SBL_LPC55S14_Project\utilities" -I"E:\myGitHub\SBL_LPC55S14_Project\component\uart" -I"E:\myGitHub\SBL_LPC55S14_Project\component\serial_manager" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\include" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\class\ccid" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\output\source\device\class" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\include" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\source" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\source\lpcip3511" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\class" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\output\source\device" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\class\cdc" -I"E:\myGitHub\SBL_LPC55S14_Project\component\lists" -I"E:\myGitHub\SBL_LPC55S14_Project\component\osa" -I"E:\myGitHub\SBL_LPC55S14_Project\board" -I"E:\myGitHub\SBL_LPC55S14_Project\source\generated" -I"E:\myGitHub\SBL_LPC55S14_Project\source" -Og -fno-common -g3 -Wall -c -ffunction-sections -fdata-sections -ffreestanding -fno-builtin -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-source-2f-DRV-2f-second_bootloader

clean-source-2f-DRV-2f-second_bootloader:
	-$(RM) ./source/DRV/second_bootloader/_my_mcuBoot_Process.d ./source/DRV/second_bootloader/_my_mcuBoot_Process.o ./source/DRV/second_bootloader/crc32.d ./source/DRV/second_bootloader/crc32.o ./source/DRV/second_bootloader/dimage.d ./source/DRV/second_bootloader/dimage.o ./source/DRV/second_bootloader/kptl.d ./source/DRV/second_bootloader/kptl.o ./source/DRV/second_bootloader/mcuboot.d ./source/DRV/second_bootloader/mcuboot.o ./source/DRV/second_bootloader/memory.d ./source/DRV/second_bootloader/memory.o ./source/DRV/second_bootloader/sbl_api.d ./source/DRV/second_bootloader/sbl_api.o

.PHONY: clean-source-2f-DRV-2f-second_bootloader

