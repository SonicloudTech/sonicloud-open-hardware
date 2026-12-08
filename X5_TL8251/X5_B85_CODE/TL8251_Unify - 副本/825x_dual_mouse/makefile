################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include vendor/common/subdir.mk
-include vendor/8258_dual_mouse/subdir.mk
-include drivers/8258/flash/subdir.mk
-include drivers/8258/subdir.mk
-include drivers/subdir.mk
-include common/subdir.mk
-include boot/8278/subdir.mk
-include boot/8271/subdir.mk
-include boot/8258/subdir.mk
-include boot/8253/subdir.mk
-include boot/8251/subdir.mk
-include boot/8238/subdir.mk
-include application/usbstd/subdir.mk
-include application/print/subdir.mk
-include application/keyboard/subdir.mk
-include application/audio/subdir.mk
-include application/app/subdir.mk
-include subdir.mk
-include objects.mk

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := TL8251_Unify
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
LST += \
825x_dual_mouse.lst \

FLASH_IMAGE += \

SIZEDUMMY += \
sizedummy \


# All Target
all:
	+@$(MAKE) --no-print-directory main-build && $(MAKE) --no-print-directory post-build

# Main-build Target
main-build: TL8251_Unify.elf secondary-outputs

# Tool invocations
TL8251_Unify.elf: $(OBJS) $(USER_OBJS) makefile objects.mk $(OPTIONAL_TOOL_DEPS)
	@echo 'Building target: $@'
	@echo 'Invoking: TC32 C Linker'
	tc32-elf-ld --gc-sections -L"D:\wjr\Project_TeLink3\B85\TL_X5_1\TL8251_Unify\proj_lib" -L"D:\wjr\Project_TeLink3\B85\TL_X5_1\TL8251_Unify\application\audio" -T ../boot.link -o"TL8251_Unify.elf" $(OBJS) $(USER_OBJS) $(LIBS)
	@echo 'Finished building target: $@'
	@echo ' '

825x_dual_mouse.lst: TL8251_Unify.elf makefile objects.mk $(OPTIONAL_TOOL_DEPS)
	@echo 'Invoking: TC32 Create Extended Listing'
	tc32-elf-objdump -x -D -l -S TL8251_Unify.elf  >"825x_dual_mouse.lst"
	@echo 'Finished building: $@'
	@echo ' '

: TL8251_Unify.elf makefile objects.mk $(OPTIONAL_TOOL_DEPS)
	@echo 'Create Flash image (binary format)'
	tc32-elf-objcopy TL8251_Unify.elf
	@echo 'Finished building: $@'
	@echo ' '

sizedummy: TL8251_Unify.elf makefile objects.mk $(OPTIONAL_TOOL_DEPS)
	@echo 'Invoking: Print Size'
	tc32-elf-size -t TL8251_Unify.elf
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) $(FLASH_IMAGE)$(ELFS)$(OBJS)$(LST)$(SIZEDUMMY) TL8251_Unify.elf
	-@echo ' '

post-build:
	-"D:\wjr\Project_TeLink3\B85\TL_X5_1\TL8251_Unify/tl_check_fw.sh"   825x_dual_mouse   TL8251_Unify
	-@echo ' '

secondary-outputs: $(LST) $(FLASH_IMAGE) $(SIZEDUMMY)

.PHONY: all clean dependents main-build post-build

-include ../makefile.targets
