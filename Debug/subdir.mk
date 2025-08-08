################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../CarState.c 

COMPILED_SRCS += \
CarState.src 

C_DEPS += \
CarState.d 

OBJS += \
CarState.o 


# Each subdirectory must supply rules for building sources it contributes
CarState.src: ../CarState.c subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
CarState.o: CarState.src subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean--2e-

clean--2e-:
	-$(RM) CarState.d CarState.o CarState.src

.PHONY: clean--2e-

