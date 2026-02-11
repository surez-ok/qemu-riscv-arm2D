TARGET_EXEC := qemu_riscv_arm2D

VNC_PORT := 31
TCP_PORT := 1234

QEMU_ARM2D_ROOT := ../../

# 交叉编译工具链
CC      := riscv64-unknown-elf-gcc
CXX     := riscv64-unknown-elf-g++
AR      := riscv64-unknown-elf-ar
RM      := rm
QEMU    := qemu-system-riscv64
OBJDUMP := riscv64-unknown-elf-objdump

LINKER := $(QEMU_ARM2D_ROOT)/boot/linker.ld

ARM2D_HOST               ?= 0
ARM2D_HELPER             ?= 1
ARM2D_CMSIS_RTOS2        ?= 0
ARM2D_RT_THREAD          ?= 0
ARM2D_LCD_PRINTF         ?= 1
ARM2D_TJPGD_LOADER       ?= 1
ARM2D_CONTROLS           ?= 1
ARM2D_BENCHMARK_GENERIC  ?= 0
ARM2D_BENCHMARK_WATCHPANEL ?= 0
PLATFORM_VIRT            ?= platform

SUBDIR_VARS := \
              CC=$(CC) \
              CXX=$(CXX) \
              AR=$(AR) \
              RM=$(RM) \
              ARM2D_HOST=$(ARM2D_HOST) \
              ARM2D_HELPER=$(ARM2D_HELPER) \
              ARM2D_CMSIS_RTOS2=$(ARM2D_CMSIS_RTOS2) \
              ARM2D_RT_THREAD=$(ARM2D_RT_THREAD) \
              ARM2D_LCD_PRINTF=$(ARM2D_LCD_PRINTF) \
              ARM2D_TJPGD_LOADER=$(ARM2D_TJPGD_LOADER) \
              ARM2D_CONTROLS=$(ARM2D_CONTROLS) \
              ARM2D_BENCHMARK_GENERIC=$(ARM2D_BENCHMARK_GENERIC) \
              ARM2D_BENCHMARK_WATCHPANEL=$(ARM2D_BENCHMARK_WATCHPANEL) \
              PLATFORM_VIRT=$(PLATFORM_VIRT)

SRC_DIRS := . \
            ./Acceleration \
            $(QEMU_ARM2D_ROOT)/boot

ifeq ($(ARM2D_HELPER),1)
	DEFINES += -DRTE_Acceleration_Arm_2D_Helper_PFB
endif

ifeq ($(ARM2D_HOST),0)
	DEFINES += -DRTE_Acceleration_Arm_2D_Helper_Disp_Adapter0 \
             -D__DISP0_CFG_VIRTUAL_RESOURCE_HELPER__=2
endif

DEFINES += -DRTE_Acceleration_Arm_2D_Scene0

DEFINES += \
	-DRTE_Acceleration_Arm_2D \
	-DRTE_Acceleration_Arm_2D_Alpha_Blending \
	-DRTE_Acceleration_Arm_2D_Transform \
	-DRTE_Acceleration_Arm_2D_Filter

ifeq ($(ARM2D_TJPGD_LOADER),1)
	DEFINES += \
		-DRTE_Acceleration_Arm_2D_Extra_TJpgDec_Loader \
		-DRTE_Acceleration_Arm_2D_Extra_ZJpgDec_Loader \
		-DRTE_Acceleration_Arm_2D_Extra_JPEG_Loader \
		-DRTE_Acceleration_Arm_2D_Extra_Loader \
		-DRTE_Acceleration_Arm_2D_Extra_QOI_Loader \
		-DRTE_Acceleration_Arm_2D_Extra_FreeType_Loader
endif

ifeq ($(ARM2D_CONTROLS),1)
	DEFINES += -DRTE_Acceleration_Arm_2D_Extra_Controls
endif

# ==============================
# LCD Printf 支持
# ==============================
ifeq ($(ARM2D_LCD_PRINTF),1)
	DEFINES += -DRTE_Acceleration_Arm_2D_Extra_LCD_printf
endif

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
OBJS := $(SRCS:%=%.o)

# String substitution (suffix version without %).
DEPS := $(OBJS:.o=.d)


# The -MMD and -MP flags together generate Makefiles for us!
# These files will have .d instead of .o as the output.
ARCH_FLAG ?= -march=rv64imafdc -mabi=lp64d -mcmodel=medany 

CFLAGS := $(ARCH_FLAG) \
          $(DEFINES)   \
          $(INC_FLAGS) \
          -MMD -MP -g -O2 -Wno-int-conversion
CPPFLAGS := $(CFLAGS)

SUBDIR_CFLAGS := $(ARCH_FLAG) -MMD -MP -g -O2

SUBDIR_VARS += \
              SUBDIR_CFLAGS="$(SUBDIR_CFLAGS)"

LDFLAGS := -g \
           $(ARCH_FLAG) \
           -static \
           -nostartfiles \
           -Wl,--start-group \
           -lm \
           -lc \
           -lgcc \
           -Wl,--end-group \
           -T $(LINKER) \
           -Wl,-Map=$(TARGET_EXEC).map

Arm2D_LIB := $(QEMU_ARM2D_ROOT)/Arm-2D/libarm2d.a

# The final build step.
$(TARGET_EXEC): $(OBJS) $(Arm2D_LIB)
	$(CC) $(OBJS) $(Arm2D_LIB) -o $@ $(LDFLAGS)

# Build step for asm source
%.S.o: %.S
	$(CC) $(CFLAGS) -c $< -o $@

# Build step for C source
%.c.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Build step for C++ source
%.cpp.o: %.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(Arm2D_LIB):
	make -C $(QEMU_ARM2D_ROOT)/Arm-2D $(SUBDIR_VARS)


.PHONY: clean all run run_qemu_debug
all: $(TARGET_EXEC)

run: $(TARGET_EXEC)
	$(QEMU) -machine virt -cpu rv64,g=true,c=true -kernel $< -device ramfb -bios none -serial stdio  -vnc :$(VNC_PORT)

run_qemu_debug: $(TARGET_EXEC)
	$(QEMU) -machine virt -cpu rv64,g=true,c=true -kernel $< -device ramfb -bios none -serial stdio  -vnc :$(VNC_PORT) -S -gdb tcp::$(TCP_PORT)

dasm: $(TARGET_EXEC)
	$(OBJDUMP) -d $< > $(TARGET_EXEC).dasm

clean:
	$(RM) -rf $(OBJS) $(DEPS) $(TARGET_EXEC) $(TARGET_EXEC).map
	make clean -C $(QEMU_ARM2D_ROOT)/Arm-2D $(SUBDIR_VARS)

# Include the .d makefiles. The - at the front suppresses the errors of missing
# Makefiles. Initially, all the .d files will be missing, and we don't want those
# errors to show up.
-include $(DEPS)
