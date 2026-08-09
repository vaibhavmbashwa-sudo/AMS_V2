################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
/Users/vaibhavmb/Documents/AMS_2/AMS_V2/Core/Src/adc.c \
/Users/vaibhavmb/Documents/AMS_2/AMS_V2/Core/Src/fdcan.c \
/Users/vaibhavmb/Documents/AMS_2/AMS_V2/Core/Src/gpdma.c \
/Users/vaibhavmb/Documents/AMS_2/AMS_V2/Core/Src/gpio.c \
/Users/vaibhavmb/Documents/AMS_2/AMS_V2/Core/Src/main.c \
/Users/vaibhavmb/Documents/AMS_2/AMS_V2/Core/Src/spi.c \
/Users/vaibhavmb/Documents/AMS_2/AMS_V2/Core/Src/stm32h5xx_hal_msp.c \
/Users/vaibhavmb/Documents/AMS_2/AMS_V2/Core/Src/stm32h5xx_it.c \
../Application/User/Core/syscalls.c \
../Application/User/Core/sysmem.c \
/Users/vaibhavmb/Documents/AMS_2/AMS_V2/Core/Src/tim.c \
/Users/vaibhavmb/Documents/AMS_2/AMS_V2/Core/Src/usart.c 

OBJS += \
./Application/User/Core/adc.o \
./Application/User/Core/fdcan.o \
./Application/User/Core/gpdma.o \
./Application/User/Core/gpio.o \
./Application/User/Core/main.o \
./Application/User/Core/spi.o \
./Application/User/Core/stm32h5xx_hal_msp.o \
./Application/User/Core/stm32h5xx_it.o \
./Application/User/Core/syscalls.o \
./Application/User/Core/sysmem.o \
./Application/User/Core/tim.o \
./Application/User/Core/usart.o 

C_DEPS += \
./Application/User/Core/adc.d \
./Application/User/Core/fdcan.d \
./Application/User/Core/gpdma.d \
./Application/User/Core/gpio.d \
./Application/User/Core/main.d \
./Application/User/Core/spi.d \
./Application/User/Core/stm32h5xx_hal_msp.d \
./Application/User/Core/stm32h5xx_it.d \
./Application/User/Core/syscalls.d \
./Application/User/Core/sysmem.d \
./Application/User/Core/tim.d \
./Application/User/Core/usart.d 


# Each subdirectory must supply rules for building sources it contributes
Application/User/Core/adc.o: /Users/vaibhavmb/Documents/AMS_2/AMS_V2/Core/Src/adc.c Application/User/Core/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H523xx -c -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS6830/inc" -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS2950/inc" -I../../Core/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc/Legacy -I../../Drivers/CMSIS/Device/ST/STM32H5xx/Include -I../../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
Application/User/Core/fdcan.o: /Users/vaibhavmb/Documents/AMS_2/AMS_V2/Core/Src/fdcan.c Application/User/Core/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H523xx -c -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS6830/inc" -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS2950/inc" -I../../Core/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc/Legacy -I../../Drivers/CMSIS/Device/ST/STM32H5xx/Include -I../../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
Application/User/Core/gpdma.o: /Users/vaibhavmb/Documents/AMS_2/AMS_V2/Core/Src/gpdma.c Application/User/Core/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H523xx -c -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS6830/inc" -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS2950/inc" -I../../Core/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc/Legacy -I../../Drivers/CMSIS/Device/ST/STM32H5xx/Include -I../../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
Application/User/Core/gpio.o: /Users/vaibhavmb/Documents/AMS_2/AMS_V2/Core/Src/gpio.c Application/User/Core/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H523xx -c -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS6830/inc" -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS2950/inc" -I../../Core/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc/Legacy -I../../Drivers/CMSIS/Device/ST/STM32H5xx/Include -I../../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
Application/User/Core/main.o: /Users/vaibhavmb/Documents/AMS_2/AMS_V2/Core/Src/main.c Application/User/Core/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H523xx -c -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS6830/inc" -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS2950/inc" -I../../Core/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc/Legacy -I../../Drivers/CMSIS/Device/ST/STM32H5xx/Include -I../../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
Application/User/Core/spi.o: /Users/vaibhavmb/Documents/AMS_2/AMS_V2/Core/Src/spi.c Application/User/Core/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H523xx -c -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS6830/inc" -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS2950/inc" -I../../Core/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc/Legacy -I../../Drivers/CMSIS/Device/ST/STM32H5xx/Include -I../../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
Application/User/Core/stm32h5xx_hal_msp.o: /Users/vaibhavmb/Documents/AMS_2/AMS_V2/Core/Src/stm32h5xx_hal_msp.c Application/User/Core/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H523xx -c -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS6830/inc" -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS2950/inc" -I../../Core/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc/Legacy -I../../Drivers/CMSIS/Device/ST/STM32H5xx/Include -I../../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
Application/User/Core/stm32h5xx_it.o: /Users/vaibhavmb/Documents/AMS_2/AMS_V2/Core/Src/stm32h5xx_it.c Application/User/Core/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H523xx -c -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS6830/inc" -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS2950/inc" -I../../Core/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc/Legacy -I../../Drivers/CMSIS/Device/ST/STM32H5xx/Include -I../../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
Application/User/Core/%.o Application/User/Core/%.su Application/User/Core/%.cyclo: ../Application/User/Core/%.c Application/User/Core/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H523xx -c -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS6830/inc" -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS2950/inc" -I../../Core/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc/Legacy -I../../Drivers/CMSIS/Device/ST/STM32H5xx/Include -I../../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
Application/User/Core/tim.o: /Users/vaibhavmb/Documents/AMS_2/AMS_V2/Core/Src/tim.c Application/User/Core/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H523xx -c -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS6830/inc" -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS2950/inc" -I../../Core/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc/Legacy -I../../Drivers/CMSIS/Device/ST/STM32H5xx/Include -I../../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"
Application/User/Core/usart.o: /Users/vaibhavmb/Documents/AMS_2/AMS_V2/Core/Src/usart.c Application/User/Core/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H523xx -c -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS6830/inc" -I"/Users/vaibhavmb/Documents/AMS_2/AMS_V2/STM32CubeIDE/Application/User/ADBMS2950/inc" -I../../Core/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc -I../../Drivers/STM32H5xx_HAL_Driver/Inc/Legacy -I../../Drivers/CMSIS/Device/ST/STM32H5xx/Include -I../../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Application-2f-User-2f-Core

clean-Application-2f-User-2f-Core:
	-$(RM) ./Application/User/Core/adc.cyclo ./Application/User/Core/adc.d ./Application/User/Core/adc.o ./Application/User/Core/adc.su ./Application/User/Core/fdcan.cyclo ./Application/User/Core/fdcan.d ./Application/User/Core/fdcan.o ./Application/User/Core/fdcan.su ./Application/User/Core/gpdma.cyclo ./Application/User/Core/gpdma.d ./Application/User/Core/gpdma.o ./Application/User/Core/gpdma.su ./Application/User/Core/gpio.cyclo ./Application/User/Core/gpio.d ./Application/User/Core/gpio.o ./Application/User/Core/gpio.su ./Application/User/Core/main.cyclo ./Application/User/Core/main.d ./Application/User/Core/main.o ./Application/User/Core/main.su ./Application/User/Core/spi.cyclo ./Application/User/Core/spi.d ./Application/User/Core/spi.o ./Application/User/Core/spi.su ./Application/User/Core/stm32h5xx_hal_msp.cyclo ./Application/User/Core/stm32h5xx_hal_msp.d ./Application/User/Core/stm32h5xx_hal_msp.o ./Application/User/Core/stm32h5xx_hal_msp.su ./Application/User/Core/stm32h5xx_it.cyclo ./Application/User/Core/stm32h5xx_it.d ./Application/User/Core/stm32h5xx_it.o ./Application/User/Core/stm32h5xx_it.su ./Application/User/Core/syscalls.cyclo ./Application/User/Core/syscalls.d ./Application/User/Core/syscalls.o ./Application/User/Core/syscalls.su ./Application/User/Core/sysmem.cyclo ./Application/User/Core/sysmem.d ./Application/User/Core/sysmem.o ./Application/User/Core/sysmem.su ./Application/User/Core/tim.cyclo ./Application/User/Core/tim.d ./Application/User/Core/tim.o ./Application/User/Core/tim.su ./Application/User/Core/usart.cyclo ./Application/User/Core/usart.d ./Application/User/Core/usart.o ./Application/User/Core/usart.su

.PHONY: clean-Application-2f-User-2f-Core

