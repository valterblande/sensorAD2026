################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/adc.c \
../Src/dac.c \
../Src/fpuFuncs.c \
../Src/main.c \
../Src/sinalBuffers.c \
../Src/spi.c \
../Src/syscalls.c \
../Src/sysclk.c \
../Src/sysmem.c \
../Src/systick.c \
../Src/uart.c 

OBJS += \
./Src/adc.o \
./Src/dac.o \
./Src/fpuFuncs.o \
./Src/main.o \
./Src/sinalBuffers.o \
./Src/spi.o \
./Src/syscalls.o \
./Src/sysclk.o \
./Src/sysmem.o \
./Src/systick.o \
./Src/uart.o 

C_DEPS += \
./Src/adc.d \
./Src/dac.d \
./Src/fpuFuncs.d \
./Src/main.d \
./Src/sinalBuffers.d \
./Src/spi.d \
./Src/syscalls.d \
./Src/sysclk.d \
./Src/sysmem.d \
./Src/systick.d \
./Src/uart.d 


# Each subdirectory must supply rules for building sources it contributes
Src/%.o Src/%.su Src/%.cyclo: ../Src/%.c Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32L4 -DSTM32 -DNUCLEO_L476RG -DSTM32L476RGTx -DSTM32L476xx -c -I../Inc -I"C:/Users/ValterBlande/STM32CubeIDE/workspace_2.2.0/chip_headers/CMSIS/Include" -I"C:/Users/ValterBlande/STM32CubeIDE/workspace_2.2.0/chip_headers/CMSIS/Device/ST/STM32L4xx/Include" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src

clean-Src:
	-$(RM) ./Src/adc.cyclo ./Src/adc.d ./Src/adc.o ./Src/adc.su ./Src/dac.cyclo ./Src/dac.d ./Src/dac.o ./Src/dac.su ./Src/fpuFuncs.cyclo ./Src/fpuFuncs.d ./Src/fpuFuncs.o ./Src/fpuFuncs.su ./Src/main.cyclo ./Src/main.d ./Src/main.o ./Src/main.su ./Src/sinalBuffers.cyclo ./Src/sinalBuffers.d ./Src/sinalBuffers.o ./Src/sinalBuffers.su ./Src/spi.cyclo ./Src/spi.d ./Src/spi.o ./Src/spi.su ./Src/syscalls.cyclo ./Src/syscalls.d ./Src/syscalls.o ./Src/syscalls.su ./Src/sysclk.cyclo ./Src/sysclk.d ./Src/sysclk.o ./Src/sysclk.su ./Src/sysmem.cyclo ./Src/sysmem.d ./Src/sysmem.o ./Src/sysmem.su ./Src/systick.cyclo ./Src/systick.d ./Src/systick.o ./Src/systick.su ./Src/uart.cyclo ./Src/uart.d ./Src/uart.o ./Src/uart.su

.PHONY: clean-Src

