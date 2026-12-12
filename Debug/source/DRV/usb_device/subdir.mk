################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../source/DRV/usb_device/usb_device_composite.c \
../source/DRV/usb_device/usb_device_descriptor.c \
../source/DRV/usb_device/usb_device_interface_0_cic_vcom.c 

C_DEPS += \
./source/DRV/usb_device/usb_device_composite.d \
./source/DRV/usb_device/usb_device_descriptor.d \
./source/DRV/usb_device/usb_device_interface_0_cic_vcom.d 

OBJS += \
./source/DRV/usb_device/usb_device_composite.o \
./source/DRV/usb_device/usb_device_descriptor.o \
./source/DRV/usb_device/usb_device_interface_0_cic_vcom.o 


# Each subdirectory must supply rules for building sources it contributes
source/DRV/usb_device/%.o: ../source/DRV/usb_device/%.c source/DRV/usb_device/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -D__REDLIB__ -DCPU_LPC55S14JBD64 -DCPU_LPC55S14JBD64_cm33 -DSDK_OS_BAREMETAL -DSERIAL_PORT_TYPE_UART=1 -DSDK_DEBUGCONSOLE=1 -DCR_INTEGER_PRINTF -DPRINTF_FLOAT_ENABLE=0 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"E:\myGitHub\SBL_LPC55S14_Project\drivers" -I"E:\myGitHub\SBL_LPC55S14_Project\device" -I"E:\myGitHub\SBL_LPC55S14_Project\CMSIS" -I"E:\myGitHub\SBL_LPC55S14_Project\utilities" -I"E:\myGitHub\SBL_LPC55S14_Project\component\uart" -I"E:\myGitHub\SBL_LPC55S14_Project\component\serial_manager" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\include" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\class\ccid" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\output\source\device\class" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\include" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\source" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\source\lpcip3511" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\class" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\output\source\device" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\class\cdc" -I"E:\myGitHub\SBL_LPC55S14_Project\component\lists" -I"E:\myGitHub\SBL_LPC55S14_Project\component\osa" -I"E:\myGitHub\SBL_LPC55S14_Project\board" -I"E:\myGitHub\SBL_LPC55S14_Project\source\generated" -I"E:\myGitHub\SBL_LPC55S14_Project\drivers" -I"E:\myGitHub\SBL_LPC55S14_Project\source\DRV\usb_device" -I"E:\myGitHub\SBL_LPC55S14_Project\source\DRV\second_bootloader" -I"E:\myGitHub\SBL_LPC55S14_Project\source\DRV\UART" -I"E:\myGitHub\SBL_LPC55S14_Project\source\MID\Variables" -I"E:\myGitHub\SBL_LPC55S14_Project\source\MID\Routine" -I"E:\myGitHub\SBL_LPC55S14_Project\source\DRV" -I"E:\myGitHub\SBL_LPC55S14_Project\source\include" -I"E:\myGitHub\SBL_LPC55S14_Project\source\MID" -I"E:\myGitHub\SBL_LPC55S14_Project\device" -I"E:\myGitHub\SBL_LPC55S14_Project\CMSIS" -I"E:\myGitHub\SBL_LPC55S14_Project\utilities" -I"E:\myGitHub\SBL_LPC55S14_Project\component\uart" -I"E:\myGitHub\SBL_LPC55S14_Project\component\serial_manager" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\include" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\class\ccid" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\output\source\device\class" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\include" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\source" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\source\lpcip3511" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\class" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\output\source\device" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\class\cdc" -I"E:\myGitHub\SBL_LPC55S14_Project\component\lists" -I"E:\myGitHub\SBL_LPC55S14_Project\component\osa" -I"E:\myGitHub\SBL_LPC55S14_Project\board" -I"E:\myGitHub\SBL_LPC55S14_Project\source\generated" -I"E:\myGitHub\SBL_LPC55S14_Project\source" -Og -fno-common -g3 -Wall -c -ffunction-sections -fdata-sections -ffreestanding -fno-builtin -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-source-2f-DRV-2f-usb_device

clean-source-2f-DRV-2f-usb_device:
	-$(RM) ./source/DRV/usb_device/usb_device_composite.d ./source/DRV/usb_device/usb_device_composite.o ./source/DRV/usb_device/usb_device_descriptor.d ./source/DRV/usb_device/usb_device_descriptor.o ./source/DRV/usb_device/usb_device_interface_0_cic_vcom.d ./source/DRV/usb_device/usb_device_interface_0_cic_vcom.o

.PHONY: clean-source-2f-DRV-2f-usb_device

