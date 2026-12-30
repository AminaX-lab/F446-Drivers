################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_SRCS += \
../Startup/startup_stm32f446retx.s 

OBJS += \
./Startup/startup_stm32f446retx.o 

S_DEPS += \
./Startup/startup_stm32f446retx.d 


# Each subdirectory must supply rules for building sources it contributes
Startup/%.o: ../Startup/%.s Startup/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m4 -g3 -DDEBUG -c -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Src" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Drivers/CMSIS/Device/ST/STM32F4xx" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Drivers/CMSIS/Include" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Drivers/CMSIS/Device/ST/STM32F4xx/Include" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/components" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/protocols" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/stm32" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Test" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Inc" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Startup" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Library/components/sx1272" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Library/components/DS18B20" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Library/protocols" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Library/stm32" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Port" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Src" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Startup" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Test" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Port" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/components/DS18B20" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/components/sx1272" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/protocols/i2c" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/protocols/onewire" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/protocols/spi" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-Startup

clean-Startup:
	-$(RM) ./Startup/startup_stm32f446retx.d ./Startup/startup_stm32f446retx.o

.PHONY: clean-Startup

