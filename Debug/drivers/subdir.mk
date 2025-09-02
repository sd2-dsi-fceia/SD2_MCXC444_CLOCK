################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../drivers/fsl_clock.c \
../drivers/fsl_common.c \
../drivers/fsl_common_arm.c \
../drivers/fsl_gpio.c \
../drivers/fsl_llwu.c \
../drivers/fsl_lptmr.c \
../drivers/fsl_lpuart.c \
../drivers/fsl_pmc.c \
../drivers/fsl_rcm.c \
../drivers/fsl_smc.c \
../drivers/fsl_uart.c 

C_DEPS += \
./drivers/fsl_clock.d \
./drivers/fsl_common.d \
./drivers/fsl_common_arm.d \
./drivers/fsl_gpio.d \
./drivers/fsl_llwu.d \
./drivers/fsl_lptmr.d \
./drivers/fsl_lpuart.d \
./drivers/fsl_pmc.d \
./drivers/fsl_rcm.d \
./drivers/fsl_smc.d \
./drivers/fsl_uart.d 

OBJS += \
./drivers/fsl_clock.o \
./drivers/fsl_common.o \
./drivers/fsl_common_arm.o \
./drivers/fsl_gpio.o \
./drivers/fsl_llwu.o \
./drivers/fsl_lptmr.o \
./drivers/fsl_lpuart.o \
./drivers/fsl_pmc.o \
./drivers/fsl_rcm.o \
./drivers/fsl_smc.o \
./drivers/fsl_uart.o 


# Each subdirectory must supply rules for building sources it contributes
drivers/%.o: ../drivers/%.c drivers/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -std=gnu99 -D__REDLIB__ -DMCUXPRESSO_SDK -DCPU_MCXC444VLH -DFRDM_MCXC444 -DFREEDOM -DSDK_DEBUGCONSOLE=1 -DMCUX_META_BUILD -DMCXC444_SERIES -DCPU_MCXC444VLH_cm0plus -DCR_INTEGER_PRINTF -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"C:\Users\Daniel\Downloads\workspace_mcxc444\frdmmcxc444_power_mode_switch2\source" -I"C:\Users\Daniel\Downloads\workspace_mcxc444\frdmmcxc444_power_mode_switch2\drivers" -I"C:\Users\Daniel\Downloads\workspace_mcxc444\frdmmcxc444_power_mode_switch2\CMSIS" -I"C:\Users\Daniel\Downloads\workspace_mcxc444\frdmmcxc444_power_mode_switch2\CMSIS\m-profile" -I"C:\Users\Daniel\Downloads\workspace_mcxc444\frdmmcxc444_power_mode_switch2\device" -I"C:\Users\Daniel\Downloads\workspace_mcxc444\frdmmcxc444_power_mode_switch2\device\periph2" -I"C:\Users\Daniel\Downloads\workspace_mcxc444\frdmmcxc444_power_mode_switch2\utilities" -I"C:\Users\Daniel\Downloads\workspace_mcxc444\frdmmcxc444_power_mode_switch2\utilities\str" -I"C:\Users\Daniel\Downloads\workspace_mcxc444\frdmmcxc444_power_mode_switch2\utilities\debug_console_lite" -I"C:\Users\Daniel\Downloads\workspace_mcxc444\frdmmcxc444_power_mode_switch2\component\uart" -I"C:\Users\Daniel\Downloads\workspace_mcxc444\frdmmcxc444_power_mode_switch2\board" -O0 -fno-common -g3 -gdwarf-4 -c -ffunction-sections -fdata-sections -fno-builtin -imacros "C:\Users\Daniel\Downloads\workspace_mcxc444\frdmmcxc444_power_mode_switch2\source\mcux_config.h" -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m0plus -mthumb -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-drivers

clean-drivers:
	-$(RM) ./drivers/fsl_clock.d ./drivers/fsl_clock.o ./drivers/fsl_common.d ./drivers/fsl_common.o ./drivers/fsl_common_arm.d ./drivers/fsl_common_arm.o ./drivers/fsl_gpio.d ./drivers/fsl_gpio.o ./drivers/fsl_llwu.d ./drivers/fsl_llwu.o ./drivers/fsl_lptmr.d ./drivers/fsl_lptmr.o ./drivers/fsl_lpuart.d ./drivers/fsl_lpuart.o ./drivers/fsl_pmc.d ./drivers/fsl_pmc.o ./drivers/fsl_rcm.d ./drivers/fsl_rcm.o ./drivers/fsl_smc.d ./drivers/fsl_smc.o ./drivers/fsl_uart.d ./drivers/fsl_uart.o

.PHONY: clean-drivers

