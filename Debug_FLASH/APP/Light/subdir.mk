################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../APP/Light/Light.c 

OBJS += \
./APP/Light/Light.o 

C_DEPS += \
./APP/Light/Light.d 


# Each subdirectory must supply rules for building sources it contributes
APP/Light/%.o: ../APP/Light/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@APP/Light/Light.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


