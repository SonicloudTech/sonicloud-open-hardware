################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_UPPER_SRCS += \
../boot/8238/cstartup_8238_RET_16K.S \
../boot/8238/cstartup_8238_RET_32K.S 

OBJS += \
./boot/8238/cstartup_8238_RET_16K.o \
./boot/8238/cstartup_8238_RET_32K.o 


# Each subdirectory must supply rules for building sources it contributes
boot/8238/%.o: ../boot/8238/%.S boot/8238/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: TC32 CC/Assembler'
	tc32-elf-gcc -DMCU_STARTUP_8251_RET_32K -c -o"$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


