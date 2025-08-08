################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../code/Attitude.c \
../code/BEEP.c \
../code/GPS.c \
../code/KEY.c \
../code/MahonyAHRS.c \
../code/camera_setting.c \
../code/common.c \
../code/deal_img.c \
../code/draw_path.c \
../code/drift.c \
../code/go.c \
../code/gps_filter.c \
../code/imu.c \
../code/judgment.c \
../code/lcd_menu.c \
../code/motor_encoder.c \
../code/servo.c \
../code/servo_control.c \
../code/speech_recognition.c \
../code/speed.c \
../code/switch.c \
../code/vofa.c 

COMPILED_SRCS += \
code/Attitude.src \
code/BEEP.src \
code/GPS.src \
code/KEY.src \
code/MahonyAHRS.src \
code/camera_setting.src \
code/common.src \
code/deal_img.src \
code/draw_path.src \
code/drift.src \
code/go.src \
code/gps_filter.src \
code/imu.src \
code/judgment.src \
code/lcd_menu.src \
code/motor_encoder.src \
code/servo.src \
code/servo_control.src \
code/speech_recognition.src \
code/speed.src \
code/switch.src \
code/vofa.src 

C_DEPS += \
code/Attitude.d \
code/BEEP.d \
code/GPS.d \
code/KEY.d \
code/MahonyAHRS.d \
code/camera_setting.d \
code/common.d \
code/deal_img.d \
code/draw_path.d \
code/drift.d \
code/go.d \
code/gps_filter.d \
code/imu.d \
code/judgment.d \
code/lcd_menu.d \
code/motor_encoder.d \
code/servo.d \
code/servo_control.d \
code/speech_recognition.d \
code/speed.d \
code/switch.d \
code/vofa.d 

OBJS += \
code/Attitude.o \
code/BEEP.o \
code/GPS.o \
code/KEY.o \
code/MahonyAHRS.o \
code/camera_setting.o \
code/common.o \
code/deal_img.o \
code/draw_path.o \
code/drift.o \
code/go.o \
code/gps_filter.o \
code/imu.o \
code/judgment.o \
code/lcd_menu.o \
code/motor_encoder.o \
code/servo.o \
code/servo_control.o \
code/speech_recognition.o \
code/speed.o \
code/switch.o \
code/vofa.o 


# Each subdirectory must supply rules for building sources it contributes
code/Attitude.src: ../code/Attitude.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/Attitude.o: code/Attitude.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/BEEP.src: ../code/BEEP.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/BEEP.o: code/BEEP.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/GPS.src: ../code/GPS.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/GPS.o: code/GPS.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/KEY.src: ../code/KEY.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/KEY.o: code/KEY.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/MahonyAHRS.src: ../code/MahonyAHRS.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/MahonyAHRS.o: code/MahonyAHRS.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/camera_setting.src: ../code/camera_setting.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/camera_setting.o: code/camera_setting.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/common.src: ../code/common.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/common.o: code/common.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/deal_img.src: ../code/deal_img.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/deal_img.o: code/deal_img.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/draw_path.src: ../code/draw_path.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/draw_path.o: code/draw_path.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/drift.src: ../code/drift.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/drift.o: code/drift.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/go.src: ../code/go.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/go.o: code/go.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/gps_filter.src: ../code/gps_filter.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/gps_filter.o: code/gps_filter.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/imu.src: ../code/imu.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/imu.o: code/imu.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/judgment.src: ../code/judgment.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/judgment.o: code/judgment.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/lcd_menu.src: ../code/lcd_menu.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/lcd_menu.o: code/lcd_menu.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/motor_encoder.src: ../code/motor_encoder.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/motor_encoder.o: code/motor_encoder.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/servo.src: ../code/servo.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/servo.o: code/servo.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/servo_control.src: ../code/servo_control.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/servo_control.o: code/servo_control.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/speech_recognition.src: ../code/speech_recognition.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/speech_recognition.o: code/speech_recognition.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/speed.src: ../code/speed.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/speed.o: code/speed.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/switch.src: ../code/switch.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/switch.o: code/switch.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"
code/vofa.src: ../code/vofa.c code/subdir.mk
	cctc -cs --dep-file="$(*F).d" --misrac-version=2004 -D__CPU__=tc26xb "-fH:/smart_cars_example/yueye/yueye_fjx_youlong/Debug/TASKING_C_C___Compiler-Include_paths__-I_.opt" --iso=99 --c++14 --language=+volatile --exceptions --anachronisms --fp-model=2 -O0 --tradeoff=4 --compact-max-size=200 -g -Wc-w544 -Wc-w557 -Ctc26xb -Y0 -N0 -Z0 -o "$@" "$<"
code/vofa.o: code/vofa.src code/subdir.mk
	astc -Og -Os --no-warnings= --error-limit=42 -o  "$@" "$<"

clean: clean-code

clean-code:
	-$(RM) code/Attitude.d code/Attitude.o code/Attitude.src code/BEEP.d code/BEEP.o code/BEEP.src code/GPS.d code/GPS.o code/GPS.src code/KEY.d code/KEY.o code/KEY.src code/MahonyAHRS.d code/MahonyAHRS.o code/MahonyAHRS.src code/camera_setting.d code/camera_setting.o code/camera_setting.src code/common.d code/common.o code/common.src code/deal_img.d code/deal_img.o code/deal_img.src code/draw_path.d code/draw_path.o code/draw_path.src code/drift.d code/drift.o code/drift.src code/go.d code/go.o code/go.src code/gps_filter.d code/gps_filter.o code/gps_filter.src code/imu.d code/imu.o code/imu.src code/judgment.d code/judgment.o code/judgment.src code/lcd_menu.d code/lcd_menu.o code/lcd_menu.src code/motor_encoder.d code/motor_encoder.o code/motor_encoder.src code/servo.d code/servo.o code/servo.src code/servo_control.d code/servo_control.o code/servo_control.src code/speech_recognition.d code/speech_recognition.o code/speech_recognition.src code/speed.d code/speed.o code/speed.src code/switch.d code/switch.o code/switch.src code/vofa.d code/vofa.o code/vofa.src

.PHONY: clean-code

