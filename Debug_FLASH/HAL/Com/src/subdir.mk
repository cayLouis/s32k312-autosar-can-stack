################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../HAL/Com/src/Com.c \
../HAL/Com/src/Com_Cfg.c 

OBJS += \
./HAL/Com/src/Com.o \
./HAL/Com/src/Com_Cfg.o 

C_DEPS += \
./HAL/Com/src/Com.d \
./HAL/Com/src/Com_Cfg.d 


# Each subdirectory must supply rules for building sources it contributes
HAL/Com/src/%.o: ../HAL/Com/src/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@HAL/Com/src/Com.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


