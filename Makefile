TARGET_EXEC := qemu_riscv_arm2D

CC := riscv64-unknown-elf-gcc
CXX := riscv64-unknown-elf-g++

QEMU_ARM2D_ROOT := .

VNC_PORT := 31
TCP_PORT := 1234

BUILD_DIR := ./build
SRC_DIRS := . \
            $(QEMU_ARM2D_ROOT)/boot \
            $(QEMU_ARM2D_ROOT)/examples/eg1_display_cmsislog

INC_FLAGS := \
           -DRTE_Acceleration_Arm_2D_Scene0 \
           -DRTE_Acceleration_Arm_2D_Helper_PFB \
           -DRTE_Acceleration_Arm_2D_Helper_Disp_Adapter0 \
           -DRTE_Acceleration_Arm_2D \
           -DRTE_Acceleration_Arm_2D_Alpha_Blending \
           -DRTE_Acceleration_Arm_2D_Transform \
           -DRTE_Acceleration_Arm_2D_Filter \
           -DRTE_Acceleration_Arm_2D_Extra_TJpgDec_Loader \
           -DRTE_Acceleration_Arm_2D_Extra_ZJpgDec_Loader \
           -DRTE_Acceleration_Arm_2D_Extra_JPEG_Loader \
           -DRTE_Acceleration_Arm_2D_Extra_Loader \
           -DRTE_Acceleration_Arm_2D_Extra_QOI_Loader \
           -DRTE_Acceleration_Arm_2D_Extra_FreeType_Loader \
           -DRTE_Acceleration_Arm_2D_Extra_Controls

INC_DIRS := \
            $(QEMU_ARM2D_ROOT)/Arm-2D/Library/Include \
            $(QEMU_ARM2D_ROOT)/Arm-2D/Helper/Include \
            $(QEMU_ARM2D_ROOT)/Arm-2D/platform/math \
            $(QEMU_ARM2D_ROOT)/Arm-2D/platform \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/scenes/alarm_clock \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/scenes/animate_background \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/scenes/bubble_charging \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/scenes/fan \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/scenes/fitness \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/scenes/histogram \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/scenes/knob \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/scenes/meter \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/scenes/watch \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/controls \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/controls/qrcode_box \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/loader \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/opcodes \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/asset \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/loader/qoi_loader \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/loader/qoi_loader/qoi_decoder \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/loader/generic_loader \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/loader/tjpgd_loader \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/loader/tjpgd_loader/tjpgd \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/loader/zjpgd_loader \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/loader/zjpgd_loader/zjpgd \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/loader/freetype_loader \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/common/loader/freetype_loader/freetype/include \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/demos \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/demos/mask_generation \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/demos/monochrome \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/demos/Physac \
            $(SRC_DIRS) 

# Add a prefix to INC_DIRS. So moduleA would become -ImoduleA. GCC understands this -I flag
INC_FLAGS += $(addprefix -I,$(INC_DIRS))

# Find all the C and C++ files we want to compile
# Note the single quotes around the * expressions. Make will incorrectly expand these otherwise.
# SRCS := $(sort $(shell find $(SRC_DIRS) -name '*.cpp' -or -name '*.c' -or -name '*.s'))
SRCS := $(sort $(wildcard $(addsuffix /*.c, $(SRC_DIRS))))
SRCS += $(sort $(wildcard $(addsuffix /*.S, $(SRC_DIRS))))

# String substitution for every C/C++ file.
# As an example, hello.cpp turns into ./build/hello.cpp.o
OBJS := $(SRCS:%=$(BUILD_DIR)/%.o)

# String substitution (suffix version without %).
# As an example, ./build/hello.cpp.o turns into ./build/hello.cpp.d
DEPS := $(OBJS:.o=.d)


# The -MMD and -MP flags together generate Makefiles for us!
# These files will have .d instead of .o as the output.
CFLAGS := -march=rv64imafdc -mabi=lp64d -mcmodel=medany $(INC_FLAGS) -MMD -MP -g -O2 -Wno-int-conversion
CPPFLAGS := -march=rv64imafdc -mabi=lp64d -mcmodel=medany $(INC_FLAGS) -MMD -MP -g -O2
# LDFLAGS := -g -march=rv64imafdc -mabi=lp64d -static -mcmodel=medany -nostartfiles -lm -lc -lgcc -T linker.ld
LDFLAGS := -g \
           -march=rv64imafdc \
           -mabi=lp64d \
           -static \
           -mcmodel=medany \
           -nostartfiles \
           -Wl,--start-group \
           -lm \
           -lc \
           -lgcc \
           -LArm-2D \
           -larm2d \
           -Wl,--end-group \
           -T linker.ld

# The final build step.
$(BUILD_DIR)/$(TARGET_EXEC): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

# Build step for asm source
$(BUILD_DIR)/%.S.o: %.S
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Build step for C source
$(BUILD_DIR)/%.c.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Build step for C++ source
$(BUILD_DIR)/%.cpp.o: %.cpp
	mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@


.PHONY: clean all run run_qemu_debug
all: $(BUILD_DIR)/$(TARGET_EXEC)

run: $(BUILD_DIR)/$(TARGET_EXEC)
	qemu-system-riscv64 -machine virt -cpu rv64,g=true,c=true -kernel $< -device ramfb -bios none -serial stdio  -vnc :$(VNC_PORT)

run_qemu_debug: $(BUILD_DIR)/$(TARGET_EXEC)
	qemu-system-riscv64 -machine virt -cpu rv64,g=true,c=true -kernel $< -device ramfb -bios none -serial stdio  -vnc :$(VNC_PORT) -S -gdb tcp::$(TCP_PORT)

dasm: $(BUILD_DIR)/$(TARGET_EXEC)
	riscv64-unknown-elf-objdump -d $< > $(TARGET_EXEC).dasm

clean:
	-rm -r $(BUILD_DIR)

# Include the .d makefiles. The - at the front suppresses the errors of missing
# Makefiles. Initially, all the .d files will be missing, and we don't want those
# errors to show up.
-include $(DEPS)
