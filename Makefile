TARGET_EXEC := qemu_riscv_arm2D

CC := riscv64-unknown-elf-gcc
CXX := riscv64-unknown-elf-g++

QEMU_ARM2D_ROOT := .

BUILD_DIR := ./build
SRC_DIRS := . \
            $(QEMU_ARM2D_ROOT)/boot \
            $(QEMU_ARM2D_ROOT)/qemu-display-ramfb \
            $(QEMU_ARM2D_ROOT)/Arm-2D/Library/Source \
            $(QEMU_ARM2D_ROOT)/Arm-2D/Helper/Source \
            $(QEMU_ARM2D_ROOT)/Arm-2D/platform \
            $(QEMU_ARM2D_ROOT)/Arm-2D/platform/math \
            $(QEMU_ARM2D_ROOT)/Arm-2D/examples/riscv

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

# Every folder in ./src will need to be passed to GCC so that it can find header files
INC_DIRS := $(SRC_DIRS) \
            $(QEMU_ARM2D_ROOT)/qemu-display-ramfb/include \
            $(QEMU_ARM2D_ROOT)/Arm-2D/Library/Include \
            $(QEMU_ARM2D_ROOT)/Arm-2D/Helper/Include

# Add a prefix to INC_DIRS. So moduleA would become -ImoduleA. GCC understands this -I flag
INC_FLAGS := $(addprefix -I,$(INC_DIRS))

# The -MMD and -MP flags together generate Makefiles for us!
# These files will have .d instead of .o as the output.
CFLAGS := -march=rv64imafdc -mabi=lp64d -mcmodel=medany $(INC_FLAGS) -MMD -MP -g -O2 -Wno-int-conversion
CPPFLAGS := -march=rv64imafdc -mabi=lp64d -mcmodel=medany $(INC_FLAGS) -MMD -MP -g -O2
LDFLAGS := -g -march=rv64imafdc -mabi=lp64d -static -mcmodel=medany -nostartfiles -lc -lgcc -T linker.ld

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
	qemu-system-riscv64 -machine virt -cpu rv64,g=true,c=true -kernel $< -device ramfb -bios none -serial stdio  -vnc :31

run_qemu_debug: $(BUILD_DIR)/$(TARGET_EXEC)
	qemu-system-riscv64 -machine virt -cpu rv64,g=true,c=true -kernel $< -device ramfb -bios none -serial stdio  -vnc :31 -S -gdb tcp::1234

dasm: $(BUILD_DIR)/$(TARGET_EXEC)
	riscv64-unknown-elf-objdump -d $< > $(TARGET_EXEC).dasm

clean:
	-rm -r $(BUILD_DIR)

# Include the .d makefiles. The - at the front suppresses the errors of missing
# Makefiles. Initially, all the .d files will be missing, and we don't want those
# errors to show up.
-include $(DEPS)
