################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
SDK/headers/source/%.obj: ../SDK/headers/source/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'C2000 Compiler: "$<"'
	"C:/ti/ccs2051/ccs/tools/compiler/ti-cgt-c2000_25.11.0.LTS/bin/cl2000" -v28 -ml -mt --cla_support=cla2 --float_support=fpu64 --idiv_support=idiv0 --tmu_support=tmu0 --vcu_support=vcrc -O1 --opt_for_speed=3 --fp_mode=relaxed --include_path="D:/Nexcom/Firmware/01_Project/04_ATTLA/ATTLA_PRT/ATTLA_PRT/ATTLA_PRT_CPU1/SDK/driverlib" --include_path="D:/Nexcom/Firmware/01_Project/04_ATTLA/ATTLA_PRT/ATTLA_PRT/ATTLA_PRT_CPU1" --include_path="D:/Nexcom/Firmware/01_Project/04_ATTLA/ATTLA_PRT/ATTLA_PRT/ATTLA_PRT_CPU1/SDK/common/include" --include_path="D:/Nexcom/Firmware/01_Project/04_ATTLA/ATTLA_PRT/ATTLA_PRT/ATTLA_PRT_CPU1/SDK/headers/include" --include_path="D:/Nexcom/Firmware/01_Project/04_ATTLA/ATTLA_PRT/ATTLA_PRT/ATTLA_PRT_CPU1/device" --include_path="C:/ti/ccs2051/ccs/tools/compiler/ti-cgt-c2000_25.11.0.LTS/include" --include_path="D:/Nexcom/Firmware/01_Project/04_ATTLA/ATTLA_PRT/ATTLA_PRT/ATTLA_PRT_CPU1/HAL" --include_path="D:/Nexcom/Firmware/01_Project/04_ATTLA/ATTLA_PRT/ATTLA_PRT/ATTLA_PRT_CPU1/CSU" --include_path="D:/Nexcom/Firmware/01_Project/04_ATTLA/ATTLA_PRT/ATTLA_PRT/ATTLA_PRT_CPU1/SDK/easydsp" --include_path="D:/Nexcom/Firmware/01_Project/04_ATTLA/ATTLA_PRT/ATTLA_PRT/ATTLA_PRT_CPU1/HAL/W6100" --define=DEBUG --define=CPU1 --define=_DUAL_HEADERS --define=DONT_DECLARE_IFR_IER --define=_RAM --define=_F2838X --diag_suppress=10063 --diag_warning=225 --diag_wrap=off --display_error_number --gen_func_subsections=on --abi=eabi --preproc_with_compile --preproc_dependency="SDK/headers/source/$(basename $(<F)).d_raw" --include_path="D:/Nexcom/Firmware/01_Project/04_ATTLA/ATTLA_PRT/ATTLA_PRT/ATTLA_PRT_CPU1/CPU1_RAM/syscfg" --obj_directory="SDK/headers/source" $(GEN_OPTS__FLAG) "$<"
	@echo ' '


