################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../vendor/8258_dual_mouse/AAA_24G_APP.c \
../vendor/8258_dual_mouse/AAA_24G_RF.c \
../vendor/8258_dual_mouse/AAA_LED.c \
../vendor/8258_dual_mouse/AAA_Public.c \
../vendor/8258_dual_mouse/AAA_Sensor.c \
../vendor/8258_dual_mouse/AAA_USB.c \
../vendor/8258_dual_mouse/AAA_app.c \
../vendor/8258_dual_mouse/AAA_app_att.c \
../vendor/8258_dual_mouse/AAA_battery_check.c \
../vendor/8258_dual_mouse/AAA_emi.c \
../vendor/8258_dual_mouse/AAA_main.c \
../vendor/8258_dual_mouse/AAA_usb_desc.c 

OBJS += \
./vendor/8258_dual_mouse/AAA_24G_APP.o \
./vendor/8258_dual_mouse/AAA_24G_RF.o \
./vendor/8258_dual_mouse/AAA_LED.o \
./vendor/8258_dual_mouse/AAA_Public.o \
./vendor/8258_dual_mouse/AAA_Sensor.o \
./vendor/8258_dual_mouse/AAA_USB.o \
./vendor/8258_dual_mouse/AAA_app.o \
./vendor/8258_dual_mouse/AAA_app_att.o \
./vendor/8258_dual_mouse/AAA_battery_check.o \
./vendor/8258_dual_mouse/AAA_emi.o \
./vendor/8258_dual_mouse/AAA_main.o \
./vendor/8258_dual_mouse/AAA_usb_desc.o 


# Each subdirectory must supply rules for building sources it contributes
vendor/8258_dual_mouse/%.o: ../vendor/8258_dual_mouse/%.c vendor/8258_dual_mouse/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: TC32 Compiler'
	tc32-elf-gcc -ffunction-sections -fdata-sections -I"D:\wjr\Project_TeLink3\B85\TL_X5_1\TL8251_Unify" -I"D:\wjr\Project_TeLink3\B85\TL_X5_1\TL8251_Unify\vendor\common" -I"D:\wjr\Project_TeLink3\B85\TL_X5_1\TL8251_Unify\drivers\8258" -D__PROJECT_8258_DUAL_MOUSE__=1 -DCHIP_TYPE=CHIP_TYPE_825x -Wall -O2 -fpack-struct -fshort-enums -finline-small-functions -std=gnu99 -fshort-wchar -fms-extensions -c -o"$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


