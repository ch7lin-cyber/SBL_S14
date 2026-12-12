################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../drivers/fsl_clock.c \
../drivers/fsl_common.c \
../drivers/fsl_common_arm.c \
../drivers/fsl_crc.c \
../drivers/fsl_flexcomm.c \
../drivers/fsl_gpio.c \
../drivers/fsl_i2c.c \
../drivers/fsl_iap.c \
../drivers/fsl_power.c \
../drivers/fsl_reset.c \
../drivers/fsl_spi.c \
../drivers/fsl_sysctl.c \
../drivers/fsl_usart.c \
../drivers/fsl_wwdt.c 

C_DEPS += \
./drivers/fsl_clock.d \
./drivers/fsl_common.d \
./drivers/fsl_common_arm.d \
./drivers/fsl_crc.d \
./drivers/fsl_flexcomm.d \
./drivers/fsl_gpio.d \
./drivers/fsl_i2c.d \
./drivers/fsl_iap.d \
./drivers/fsl_power.d \
./drivers/fsl_reset.d \
./drivers/fsl_spi.d \
./drivers/fsl_sysctl.d \
./drivers/fsl_usart.d \
./drivers/fsl_wwdt.d 

OBJS += \
./drivers/fsl_clock.o \
./drivers/fsl_common.o \
./drivers/fsl_common_arm.o \
./drivers/fsl_crc.o \
./drivers/fsl_flexcomm.o \
./drivers/fsl_gpio.o \
./drivers/fsl_i2c.o \
./drivers/fsl_iap.o \
./drivers/fsl_power.o \
./drivers/fsl_reset.o \
./drivers/fsl_spi.o \
./drivers/fsl_sysctl.o \
./drivers/fsl_usart.o \
./drivers/fsl_wwdt.o 


# Each subdirectory must supply rules for building sources it contributes
drivers/%.o: ../drivers/%.c drivers/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -D__REDLIB__ -DCPU_LPC55S14JBD64 -DCPU_LPC55S14JBD64_cm33 -DSDK_OS_BAREMETAL -DSERIAL_PORT_TYPE_UART=1 -DSDK_DEBUGCONSOLE=1 -DCR_INTEGER_PRINTF -DPRINTF_FLOAT_ENABLE=0 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"E:\myGitHub\SBL_LPC55S14_Project\drivers" -I"E:\myGitHub\SBL_LPC55S14_Project\device" -I"E:\myGitHub\SBL_LPC55S14_Project\CMSIS" -I"E:\myGitHub\SBL_LPC55S14_Project\utilities" -I"E:\myGitHub\SBL_LPC55S14_Project\component\uart" -I"E:\myGitHub\SBL_LPC55S14_Project\component\serial_manager" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\include" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\class\ccid" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\output\source\device\class" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\include" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\source" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\source\lpcip3511" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\class" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\output\source\device" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\class\cdc" -I"E:\myGitHub\SBL_LPC55S14_Project\component\lists" -I"E:\myGitHub\SBL_LPC55S14_Project\component\osa" -I"E:\myGitHub\SBL_LPC55S14_Project\board" -I"E:\myGitHub\SBL_LPC55S14_Project\source\generated" -I"E:\myGitHub\SBL_LPC55S14_Project\drivers" -I"E:\myGitHub\SBL_LPC55S14_Project\source\DRV\usb_device" -I"E:\myGitHub\SBL_LPC55S14_Project\source\DRV\second_bootloader" -I"E:\myGitHub\SBL_LPC55S14_Project\source\DRV\UART" -I"E:\myGitHub\SBL_LPC55S14_Project\source\MID\Variables" -I"E:\myGitHub\SBL_LPC55S14_Project\source\MID\Routine" -I"E:\myGitHub\SBL_LPC55S14_Project\source\DRV" -I"E:\myGitHub\SBL_LPC55S14_Project\source\include" -I"E:\myGitHub\SBL_LPC55S14_Project\source\MID" -I"E:\myGitHub\SBL_LPC55S14_Project\device" -I"E:\myGitHub\SBL_LPC55S14_Project\CMSIS" -I"E:\myGitHub\SBL_LPC55S14_Project\utilities" -I"E:\myGitHub\SBL_LPC55S14_Project\component\uart" -I"E:\myGitHub\SBL_LPC55S14_Project\component\serial_manager" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\include" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\class\ccid" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\output\source\device\class" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\include" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\source" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\source\lpcip3511" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\class" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\output\source\device" -I"E:\myGitHub\SBL_LPC55S14_Project\usb\device\class\cdc" -I"E:\myGitHub\SBL_LPC55S14_Project\component\lists" -I"E:\myGitHub\SBL_LPC55S14_Project\component\osa" -I"E:\myGitHub\SBL_LPC55S14_Project\board" -I"E:\myGitHub\SBL_LPC55S14_Project\source\generated" -I"E:\myGitHub\SBL_LPC55S14_Project\source" -Og -fno-common -g3 -Wall -c -ffunction-sections -fdata-sections -ffreestanding -fno-builtin -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-drivers

clean-drivers:
	-$(RM) ./drivers/fsl_clock.d ./drivers/fsl_clock.o ./drivers/fsl_common.d ./drivers/fsl_common.o ./drivers/fsl_common_arm.d ./drivers/fsl_common_arm.o ./drivers/fsl_crc.d ./drivers/fsl_crc.o ./drivers/fsl_flexcomm.d ./drivers/fsl_flexcomm.o ./drivers/fsl_gpio.d ./drivers/fsl_gpio.o ./drivers/fsl_i2c.d ./drivers/fsl_i2c.o ./drivers/fsl_iap.d ./drivers/fsl_iap.o ./drivers/fsl_power.d ./drivers/fsl_power.o ./drivers/fsl_reset.d ./drivers/fsl_reset.o ./drivers/fsl_spi.d ./drivers/fsl_spi.o ./drivers/fsl_sysctl.d ./drivers/fsl_sysctl.o ./drivers/fsl_usart.d ./drivers/fsl_usart.o ./drivers/fsl_wwdt.d ./drivers/fsl_wwdt.o

.PHONY: clean-drivers

