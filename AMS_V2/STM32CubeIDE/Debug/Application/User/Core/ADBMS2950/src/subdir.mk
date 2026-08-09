################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Application/User/Core/ADBMS2950/src/adBms2950TestHelper.c \
../Application/User/Core/ADBMS2950/src/adbms_2950.c \
../Application/User/Core/ADBMS2950/src/adi_bms_2950cmdlist.c \
../Application/User/Core/ADBMS2950/src/adi_bms_2950data.c \
../Application/User/Core/ADBMS2950/src/adi_bms_utility.c \
../Application/User/Core/ADBMS2950/src/application.c \
../Application/User/Core/ADBMS2950/src/pal.c \
../Application/User/Core/ADBMS2950/src/print_result.c 

OBJS += \
./Application/User/Core/ADBMS2950/src/adBms2950TestHelper.o \
./Application/User/Core/ADBMS2950/src/adbms_2950.o \
./Application/User/Core/ADBMS2950/src/adi_bms_2950cmdlist.o \
./Application/User/Core/ADBMS2950/src/adi_bms_2950data.o \
./Application/User/Core/ADBMS2950/src/adi_bms_utility.o \
./Application/User/Core/ADBMS2950/src/application.o \
./Application/User/Core/ADBMS2950/src/pal.o \
./Application/User/Core/ADBMS2950/src/print_result.o 

C_DEPS += \
./Application/User/Core/ADBMS2950/src/adBms2950TestHelper.d \
./Application/User/Core/ADBMS2950/src/adbms_2950.d \
./Application/User/Core/ADBMS2950/src/adi_bms_2950cmdlist.d \
./Application/User/Core/ADBMS2950/src/adi_bms_2950data.d \
./Application/User/Core/ADBMS2950/src/adi_bms_utility.d \
./Application/User/Core/ADBMS2950/src/application.d \
./Application/User/Core/ADBMS2950/src/pal.d \
./Application/User/Core/ADBMS2950/src/print_result.d 


# Each subdirectory must supply rules for building sources it contributes
Application/User/Core/ADBMS2950/src/%.o Application/User/Core/ADBMS2950/src/%.su Application/User/Core/ADBMS2950/src/%.cyclo: ../Application/User/Core/ADBMS2950/src/%.c Application/User/Core/ADBMS2950/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H523xx -c -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS6830/inc" -I../../Core/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc/Legacy -I../../Drivers/CMSIS/Device/ST/STM32H5xx/Include -I../../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Application-2f-User-2f-Core-2f-ADBMS2950-2f-src

clean-Application-2f-User-2f-Core-2f-ADBMS2950-2f-src:
	-$(RM) ./Application/User/Core/ADBMS2950/src/adBms2950TestHelper.cyclo ./Application/User/Core/ADBMS2950/src/adBms2950TestHelper.d ./Application/User/Core/ADBMS2950/src/adBms2950TestHelper.o ./Application/User/Core/ADBMS2950/src/adBms2950TestHelper.su ./Application/User/Core/ADBMS2950/src/adbms_2950.cyclo ./Application/User/Core/ADBMS2950/src/adbms_2950.d ./Application/User/Core/ADBMS2950/src/adbms_2950.o ./Application/User/Core/ADBMS2950/src/adbms_2950.su ./Application/User/Core/ADBMS2950/src/adi_bms_2950cmdlist.cyclo ./Application/User/Core/ADBMS2950/src/adi_bms_2950cmdlist.d ./Application/User/Core/ADBMS2950/src/adi_bms_2950cmdlist.o ./Application/User/Core/ADBMS2950/src/adi_bms_2950cmdlist.su ./Application/User/Core/ADBMS2950/src/adi_bms_2950data.cyclo ./Application/User/Core/ADBMS2950/src/adi_bms_2950data.d ./Application/User/Core/ADBMS2950/src/adi_bms_2950data.o ./Application/User/Core/ADBMS2950/src/adi_bms_2950data.su ./Application/User/Core/ADBMS2950/src/adi_bms_utility.cyclo ./Application/User/Core/ADBMS2950/src/adi_bms_utility.d ./Application/User/Core/ADBMS2950/src/adi_bms_utility.o ./Application/User/Core/ADBMS2950/src/adi_bms_utility.su ./Application/User/Core/ADBMS2950/src/application.cyclo ./Application/User/Core/ADBMS2950/src/application.d ./Application/User/Core/ADBMS2950/src/application.o ./Application/User/Core/ADBMS2950/src/application.su ./Application/User/Core/ADBMS2950/src/pal.cyclo ./Application/User/Core/ADBMS2950/src/pal.d ./Application/User/Core/ADBMS2950/src/pal.o ./Application/User/Core/ADBMS2950/src/pal.su ./Application/User/Core/ADBMS2950/src/print_result.cyclo ./Application/User/Core/ADBMS2950/src/print_result.d ./Application/User/Core/ADBMS2950/src/print_result.o ./Application/User/Core/ADBMS2950/src/print_result.su

.PHONY: clean-Application-2f-User-2f-Core-2f-ADBMS2950-2f-src

