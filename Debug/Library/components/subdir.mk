################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Library/components/led.c 

OBJS += \
./Library/components/led.o 

C_DEPS += \
./Library/components/led.d 


# Each subdirectory must supply rules for building sources it contributes
Library/components/%.o Library/components/%.su Library/components/%.cyclo: ../Library/components/%.c Library/components/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F446RETx -DNUCLEO_F446RE -c -I../Inc -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Inc" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Src" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Drivers/CMSIS/Device/ST/STM32F4xx" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Drivers/CMSIS/Include" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Drivers/CMSIS/Device/ST/STM32F4xx/Include" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/components" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/protocols" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/stm32" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Test" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Startup" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Library/components/sx1272" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Library/components/DS18B20" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Library/protocols" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Library/stm32" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Port" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Src" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Startup" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Test" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Port" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/components/DS18B20" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/components/sx1272" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/protocols/i2c" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/protocols/onewire" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/protocols/spi" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -ftls-model=local-exec -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Library-2f-components

clean-Library-2f-components:
	-$(RM) ./Library/components/led.cyclo ./Library/components/led.d ./Library/components/led.o ./Library/components/led.su

.PHONY: clean-Library-2f-components

