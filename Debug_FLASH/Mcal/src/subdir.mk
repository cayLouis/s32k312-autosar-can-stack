################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Mcal/src/Can.c \
../Mcal/src/Can_MbConfig.c \
../Mcal/src/Can_RingBuffer.c 

OBJS += \
./Mcal/src/Can.o \
./Mcal/src/Can_MbConfig.o \
./Mcal/src/Can_RingBuffer.o 

C_DEPS += \
./Mcal/src/Can.d \
./Mcal/src/Can_MbConfig.d \
./Mcal/src/Can_RingBuffer.d 


# Each subdirectory must supply rules for building sources it contributes
Mcal/src/%.o: ../Mcal/src/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@Mcal/src/Can.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


