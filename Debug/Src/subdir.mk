################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/main.c \
../Src/my_app.c \
../Src/syscalls.c \
../Src/sysmem.c \
../Src/util.c 

OBJS += \
./Src/main.o \
./Src/my_app.o \
./Src/syscalls.o \
./Src/sysmem.o \
./Src/util.o 

C_DEPS += \
./Src/main.d \
./Src/my_app.d \
./Src/syscalls.d \
./Src/sysmem.d \
./Src/util.d 


# Each subdirectory must supply rules for building sources it contributes
Src/%.o Src/%.su Src/%.cyclo: ../Src/%.c Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F446RETx -DNUCLEO_F446RE -c -I../Inc -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Inc" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Src" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Drivers/CMSIS/Device/ST/STM32F4xx" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Drivers/CMSIS/Include" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Drivers/CMSIS/Device/ST/STM32F4xx/Include" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/components" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/protocols" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/stm32" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Test" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Startup" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Library/components/sx1272" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Library/components/DS18B20" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Library/protocols" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Library/stm32" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Port" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Src" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Startup" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Debug/Test" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Port" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/components/DS18B20" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/components/sx1272" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/protocols/i2c" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/protocols/onewire" -I"C:/Users/Renar/STM32CubeIDE/F446-Drivers/Library/protocols/spi" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -ftls-model=local-exec -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src

clean-Src:
	-$(RM) ./Src/main.cyclo ./Src/main.d ./Src/main.o ./Src/main.su ./Src/my_app.cyclo ./Src/my_app.d ./Src/my_app.o ./Src/my_app.su ./Src/syscalls.cyclo ./Src/syscalls.d ./Src/syscalls.o ./Src/syscalls.su ./Src/sysmem.cyclo ./Src/sysmem.d ./Src/sysmem.o ./Src/sysmem.su ./Src/util.cyclo ./Src/util.d ./Src/util.o ./Src/util.su

.PHONY: clean-Src

