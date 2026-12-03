################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include src/subdir.mk
-include generate/src/subdir.mk
-include board/subdir.mk
-include RTD/src/subdir.mk
-include Project_Settings/Startup_Code/subdir.mk
-include Mcal/src/subdir.mk
-include HAL/Com/src/subdir.mk
-include HAL/CanIf/src/subdir.mk
-include FreeRTOS/Source/portable/MemMang/subdir.mk
-include FreeRTOS/Source/portable/GCC/ARM_CM7/r0p1/subdir.mk
-include FreeRTOS/Source/subdir.mk
-include APP/Light/subdir.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_SIZE += \
S32K312_AutoSAR_Can_Stack.siz \


# All Target
all: S32K312_AutoSAR_Can_Stack.elf secondary-outputs

# Tool invocations
S32K312_AutoSAR_Can_Stack.elf: $(OBJS) C:/Users/luo.can4/Documents/S32DSWorkspace3.5/S32K312_AutoSAR_Can_Stack/Project_Settings/Linker_Files/linker_flash_s32k312.ld $(USER_OBJS)
	@echo 'Building target: $@'
	@echo 'Invoking: Standard S32DS C Linker'
	arm-none-eabi-gcc -o "S32K312_AutoSAR_Can_Stack.elf" "@S32K312_AutoSAR_Can_Stack.args"  $(USER_OBJS)
	@echo 'Finished building target: $@'
	@echo ' '

S32K312_AutoSAR_Can_Stack.siz: S32K312_AutoSAR_Can_Stack.elf
	@echo 'Invoking: Standard S32DS Print Size'
	arm-none-eabi-size --format=berkeley S32K312_AutoSAR_Can_Stack.elf
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) ./*
	-@echo ' '

secondary-outputs: $(SECONDARY_SIZE)

.PHONY: all clean dependents

-include ../makefile.targets
