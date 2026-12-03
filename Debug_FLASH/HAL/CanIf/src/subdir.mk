################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../HAL/CanIf/src/CanIf.c \
../HAL/CanIf/src/CanIf_Cfg.c 

OBJS += \
./HAL/CanIf/src/CanIf.o \
./HAL/CanIf/src/CanIf_Cfg.o 

C_DEPS += \
./HAL/CanIf/src/CanIf.d \
./HAL/CanIf/src/CanIf_Cfg.d 


# Each subdirectory must supply rules for building sources it contributes
HAL/CanIf/src/%.o: ../HAL/CanIf/src/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Standard S32DS C Compiler'
	arm-none-eabi-gcc "@HAL/CanIf/src/CanIf.args" -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


