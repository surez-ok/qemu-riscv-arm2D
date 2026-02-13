TARGET_EXEC := qemu-display-ramfb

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


# ==============================
# Exmaple:
# ==============================

SRC_DIRS := . \
            $(QEMU_ARM2D_ROOT)/qemu-display-ramfb/display-ramfb \
            $(QEMU_ARM2D_ROOT)/boot

INC_DIRS += \
            $(SRC_DIRS) 

# Add a prefix to INC_DIRS. So moduleA would become -ImoduleA. GCC understands this -I flag
INC_FLAGS += $(addprefix -I,$(INC_DIRS))


# Find all the C and C++ files we want to compile
# Note the single quotes around the * expressions. Make will incorrectly expand these otherwise.
# SRCS := $(sort $(shell find $(SRC_DIRS) -name '*.cpp' -or -name '*.c' -or -name '*.s'))
SOURCES += $(sort $(wildcard $(addsuffix /*.c, $(SRC_DIRS))))
SOURCES += $(sort $(wildcard $(addsuffix /*.S, $(SRC_DIRS))))

# String substitution for every C/C++ file.
OBJECTS := $(SOURCES:%=%.o)

# String substitution (suffix version without %).
DEPS := $(OBJECTS:.o=.d)


# The -MMD and -MP flags together generate Makefiles for us!
# These files will have .d instead of .o as the output.
ARCH_FLAG ?= -march=rv64imafdc -mabi=lp64d -mcmodel=medany 

CFLAGS := $(ARCH_FLAG) \
          $(DEFINES)   \
          $(INC_FLAGS) \
          -MMD -MP -g -O2 -Wno-int-conversion
CPPFLAGS := $(CFLAGS)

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

# ==============================
# 编译规则
# ==============================
.PHONY: all clean

$(TARGET_EXEC): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS)

# Build step for asm source
%.S.o: %.S
	$(CC) $(CFLAGS) -c $< -o $@

# Build step for C source
%.c.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Build step for C++ source
%.cpp.o: %.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

.PHONY: clean all run run_qemu_debug
all: $(TARGET_EXEC)

run: $(TARGET_EXEC)
	$(QEMU) -machine virt -cpu rv64,g=true,c=true -kernel $< -device ramfb -bios none -serial stdio  -vnc :$(VNC_PORT)

run_qemu_debug: $(TARGET_EXEC)
	$(QEMU) -machine virt -cpu rv64,g=true,c=true -kernel $< -device ramfb -bios none -serial stdio  -vnc :$(VNC_PORT) -S -gdb tcp::$(TCP_PORT)

dasm: $(TARGET_EXEC)
	$(OBJDUMP) -d $< > $(TARGET_EXEC).dasm

clean:
	$(RM) -rf $(OBJECTS) $(DEPS) $(TARGET_EXEC) $(TARGET_EXEC).map

# Include the .d makefiles. The - at the front suppresses the errors of missing
# Makefiles. Initially, all the .d files will be missing, and we don't want those
# errors to show up.
-include $(DEPS)
