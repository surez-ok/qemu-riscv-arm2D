TARGET_EXEC := qemu_riscv_arm2D

VNC_PORT := 31
TCP_PORT := 1234

QEMU_ARM2D_ROOT := ../../
ARM2D_ROOT := $(QEMU_ARM2D_ROOT)/Arm-2D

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
ARM2D_BENCHMARK_GENERIC  ?= 1
ARM2D_BENCHMARK_WATCHPANEL ?= 0
PLATFORM_VIRT            ?= platform


ifeq ($(ARM2D_HOST),1)
	DEFINES += -DHOST
	DEFINES += -DARM_SECTION\(x\)= -D__va_list=va_list
	CFLAGS := -fms-extensions -Wno-macro-redefined
else
	ifeq ($(PLATFORM_VIRT),)
		$(error PLATFORM_VIRT must be set when ARM2D_HOST=0)
	endif
	INCLUDES := -I$(QEMU_ARM2D_ROOT)/$(PLATFORM_VIRT)/
	INCLUDES += -I$(QEMU_ARM2D_ROOT)/$(PLATFORM_VIRT)/math/   
	INCLUDES += -I$(QEMU_ARM2D_ROOT)/qemu-display-ramfb/display-ramfb

DEFINES += \
	-DRTE_Acceleration_Arm_2D_Helper_Disp_Adapter0

	SOURCES := \
	$(QEMU_ARM2D_ROOT)/$(PLATFORM_VIRT)/Virtual_TFT_Port.c \
	$(QEMU_ARM2D_ROOT)/$(PLATFORM_VIRT)/arm_2d_disp_adapter_0.c
	SOURCES += \
	$(QEMU_ARM2D_ROOT)/$(PLATFORM_VIRT)/math/arm_common_tables.c \
	$(QEMU_ARM2D_ROOT)/$(PLATFORM_VIRT)/math/arm_cos_f32.c \
	$(QEMU_ARM2D_ROOT)/$(PLATFORM_VIRT)/math/arm_cos_q31.c \
	$(QEMU_ARM2D_ROOT)/$(PLATFORM_VIRT)/math/arm_sin_f32.c \
	$(QEMU_ARM2D_ROOT)/$(PLATFORM_VIRT)/math/arm_sin_q31.c
	SOURCES += \
	$(QEMU_ARM2D_ROOT)/qemu-display-ramfb/display-ramfb/fb.c \
	$(QEMU_ARM2D_ROOT)/qemu-display-ramfb/display-ramfb/qemu_dma.c
	CFLAGS := -Wno-nonnull-compare -Wno-unused-value -fms-extensions
endif

DEFINES += \
	-DRTE_Acceleration_Arm_2D \
	-DRTE_Acceleration_Arm_2D_Alpha_Blending \
	-DRTE_Acceleration_Arm_2D_Transform \
	-DRTE_Acceleration_Arm_2D_Filter

CFLAGS += -Wno-format -Wno-unused-function
ifneq (,$(findstring gcc,$(CC)))
	CFLAGS += -Wno-maybe-uninitialized
endif

SOURCES += \
	$(ARM2D_ROOT)/Library/Source/arm_2d.c \
	$(ARM2D_ROOT)/Library/Source/arm_2d_async.c \
	$(ARM2D_ROOT)/Library/Source/arm_2d_draw.c \
	$(ARM2D_ROOT)/Library/Source/arm_2d_conversion.c \
	$(ARM2D_ROOT)/Library/Source/arm_2d_helium.c \
	$(ARM2D_ROOT)/Library/Source/arm_2d_alpha_blending.c \
	$(ARM2D_ROOT)/Library/Source/arm_2d_transform.c \
	$(ARM2D_ROOT)/Library/Source/arm_2d_filter.c

INCLUDES += -I$(ARM2D_ROOT)/Library/Include/

ifeq ($(ARM2D_HELPER),1)
	INCLUDES += -I$(ARM2D_ROOT)/Helper/Include/ 
	SOURCES += \
		$(ARM2D_ROOT)/Helper/Source/arm_2d_helper.c \
		$(ARM2D_ROOT)/Helper/Source/arm_2d_helper_pfb.c \
		$(ARM2D_ROOT)/Helper/Source/arm_2d_helper_scene.c \
		$(ARM2D_ROOT)/Helper/Source/arm_2d_helper_list.c \
		$(ARM2D_ROOT)/Helper/Source/arm_2d_helper_shape.c \
		$(ARM2D_ROOT)/Helper/Source/arm_2d_helper_control.c \
		$(ARM2D_ROOT)/Helper/Source/arm_2d_asset_white_dot_small.c \
		$(ARM2D_ROOT)/Helper/Source/arm_2d_asset_cmsis_logo.c \
		$(ARM2D_ROOT)/Helper/Source/arm_2d_asset_circle_small.c \
		$(ARM2D_ROOT)/Helper/Source/arm_2d_helper_built_in.c \
		$(ARM2D_ROOT)/Helper/Source/busy_wheel.c \
		$(ARM2D_ROOT)/Helper/Source/console_box.c
	DEFINES += -DRTE_Acceleration_Arm_2D_Helper_PFB
endif

ifeq ($(ARM2D_HELPER),1)
	INCLUDES += \
		-I$(ARM2D_ROOT)/examples/common/scenes/alarm_clock \
		-I$(ARM2D_ROOT)/examples/common/scenes/animate_background \
		-I$(ARM2D_ROOT)/examples/common/scenes/bubble_charging \
		-I$(ARM2D_ROOT)/examples/common/scenes/fan \
		-I$(ARM2D_ROOT)/examples/common/scenes/fitness \
		-I$(ARM2D_ROOT)/examples/common/scenes/histogram \
		-I$(ARM2D_ROOT)/examples/common/scenes/knob \
		-I$(ARM2D_ROOT)/examples/common/scenes/meter \
		-I$(ARM2D_ROOT)/examples/common/scenes/watch
	SOURCES += \
		$(ARM2D_ROOT)/examples/common/scenes/alarm_clock/arm_2d_scene_alarm_clock.c \
		$(ARM2D_ROOT)/examples/common/scenes/animate_background/arm_2d_scene_animate_background.c \
		$(ARM2D_ROOT)/examples/common/scenes/animate_background/arm_2d_scene_animate_background_vres.c \
		$(ARM2D_ROOT)/examples/common/scenes/bubble_charging/arm_2d_scene_bubble_charging.c \
		$(ARM2D_ROOT)/examples/common/scenes/fan/arm_2d_scene_fan.c \
		$(ARM2D_ROOT)/examples/common/scenes/fitness/arm_2d_scene_fitness.c \
		$(ARM2D_ROOT)/examples/common/scenes/histogram/arm_2d_scene_histogram.c \
		$(ARM2D_ROOT)/examples/common/scenes/knob/arm_2d_scene_knob.c \
		$(ARM2D_ROOT)/examples/common/scenes/meter/arm_2d_scene_meter.c \
		$(ARM2D_ROOT)/examples/common/scenes/watch/arm_2d_scene_watch.c
endif

# ==============================
# RTOS 支持
# ==============================
ifeq ($(ARM2D_CMSIS_RTOS2),1)
	SOURCES += $(ARM2D_ROOT)/Helper/Source/template/arm_2d_helper_rtos_cmsis_rtos2.c
	DEFINES += -DRTE_Acceleration_Arm_2D_Helper_RTOS_CMSIS_RTOS2
endif

ifeq ($(ARM2D_RT_THREAD),1)
	SOURCES += $(ARM2D_ROOT)/Helper/Source/template/arm_2d_helper_rtos_rt_thread.c
	DEFINES += -DRTE_Acceleration_Arm_2D_Helper_RTOS_RT_Thread
endif

# ==============================
# LCD Printf 支持
# ==============================
ifeq ($(ARM2D_LCD_PRINTF),1)
	INCLUDES += -I$(ARM2D_ROOT)/examples/common/controls/
	SOURCES += \
		$(ARM2D_ROOT)/Helper/Source/arm_2d_helper_font.c \
		$(ARM2D_ROOT)/Helper/Source/arm_2d_asset_glcd_fonts.c
	DEFINES += -DRTE_Acceleration_Arm_2D_Extra_LCD_printf
endif

# ==============================
# 图像加载器支持（TJPGD 等）
# ==============================
ifeq ($(ARM2D_TJPGD_LOADER),1)
	INCLUDES += \
		-I$(ARM2D_ROOT)/examples/common/loader \
		-I$(ARM2D_ROOT)/examples/common/loader/tjpgd_loader \
		-I$(ARM2D_ROOT)/examples/common/loader/qoi_loader \
		-I$(ARM2D_ROOT)/examples/common/loader/freetype_loader/freetype/include \
		-I$(ARM2D_ROOT)/examples/common/loader/zjpgd_loader

	SOURCES += \
		$(ARM2D_ROOT)/examples/common/opcodes/arm_2d_user_opcode_draw_circle.c \
		$(ARM2D_ROOT)/examples/common/opcodes/arm_2d_user_opcode_draw_line.c \
		$(ARM2D_ROOT)/examples/common/loader/generic_loader/arm_2d_generic_loader.c \
		$(ARM2D_ROOT)/examples/common/loader/__arm_2d_loader_common.c \
		$(ARM2D_ROOT)/examples/common/loader/tjpgd_loader/tjpgd_loader.c \
		$(ARM2D_ROOT)/examples/common/loader/tjpgd_loader/tjpgd/tjpgd.c \
		$(ARM2D_ROOT)/examples/common/loader/zjpgd_loader/zjpgd_loader.c \
		$(ARM2D_ROOT)/examples/common/loader/zjpgd_loader/zjpgd/zjpgd.c \
		$(ARM2D_ROOT)/examples/common/loader/qoi_loader/qoi_loader.c \
		$(ARM2D_ROOT)/examples/common/loader/qoi_loader/qoi_decoder/arm_qoi_decoder.c
	DEFINES += \
		-DRTE_Acceleration_Arm_2D_Extra_TJpgDec_Loader \
		-DRTE_Acceleration_Arm_2D_Extra_ZJpgDec_Loader \
		-DRTE_Acceleration_Arm_2D_Extra_JPEG_Loader \
		-DRTE_Acceleration_Arm_2D_Extra_Loader \
		-DRTE_Acceleration_Arm_2D_Extra_QOI_Loader
	DEFINES += \
		-DZJD_USR_CFG=\"arm_zjpgd_cfg.h\"
endif

# ==============================
# Controls 支持
# ==============================
ifeq ($(ARM2D_CONTROLS),1)
	INCLUDES += -I$(ARM2D_ROOT)/examples/common/controls/
	SOURCES += \
		$(ARM2D_ROOT)/examples/common/controls/controls.c \
		$(ARM2D_ROOT)/examples/common/controls/spinning_wheel.c \
		$(ARM2D_ROOT)/examples/common/controls/progress_bar_drill.c \
		$(ARM2D_ROOT)/examples/common/controls/progress_bar_flowing.c \
		$(ARM2D_ROOT)/examples/common/controls/progress_bar_simple.c \
		$(ARM2D_ROOT)/examples/common/controls/progress_bar_round.c \
		$(ARM2D_ROOT)/examples/common/controls/__simple_list.c \
		$(ARM2D_ROOT)/examples/common/controls/number_list.c \
		$(ARM2D_ROOT)/examples/common/controls/text_list.c \
		$(ARM2D_ROOT)/examples/common/controls/text_tracking_list.c \
		$(ARM2D_ROOT)/examples/common/controls/progress_wheel.c \
		$(ARM2D_ROOT)/examples/common/controls/list_view.c \
		$(ARM2D_ROOT)/examples/common/controls/icon_list.c \
		$(ARM2D_ROOT)/examples/common/controls/battery_gasgauge.c \
		$(ARM2D_ROOT)/examples/common/controls/dynamic_nebula.c \
		$(ARM2D_ROOT)/examples/common/controls/histogram.c \
		$(ARM2D_ROOT)/examples/common/controls/spin_zoom_widget.c \
		$(ARM2D_ROOT)/examples/common/controls/cloudy_glass.c \
		$(ARM2D_ROOT)/examples/common/controls/meter_pointer.c \
		$(ARM2D_ROOT)/examples/common/controls/text_box.c \
		$(ARM2D_ROOT)/examples/common/controls/qrcode_box/qrcode_box.c \
		$(ARM2D_ROOT)/examples/common/controls/qrcode_box/qrcodegen.c \
		$(ARM2D_ROOT)/examples/common/controls/crt_screen.c \
		$(ARM2D_ROOT)/examples/common/controls/image_box.c \
		$(ARM2D_ROOT)/examples/common/controls/foldable_panel.c \
		$(ARM2D_ROOT)/examples/common/controls/ring_indication.c \
		$(ARM2D_ROOT)/examples/common/controls/waveform_view.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_WhiteDotMiddle.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_WhiteDotBig.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_SpinWheel.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_blue_slashes.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_wave.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_GreenCircle.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_QuaterArcSmall.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_QuaterArcMiddle.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_QuaterArcBig.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_ListCover.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_battery_boarder_1.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_battery_gasgauge_block.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_battery_gasgauge_grade_boarder.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_SinWave.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_glass_reflection_wide.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_glass_reflection_narrow.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_Lighting.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_Pointer.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_watch_panel.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_pointer_sec.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_gear_01.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_gear_02.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_star.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_small_icon_sun.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_software.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_circle_mask.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_wifi_signal.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_helium.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_background.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_BackgroundSmall.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_WatchCoverRound.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_GlassHalo.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_alarm_clock_font32.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_alarm_clock_font64.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_ECG.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_ECGScan.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_fan_blade.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_RadialGradient.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_GlassBall.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_HallowOutCircleMask.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_Fire8x4.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_DigitsFont.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_liberalsans_regular_ascii_font14.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_liberalsans_regular_ascii_font32.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_liberalsans_regular_ascii_font64.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_ClockMarking.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_compass.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_Earth.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_knob_circle_quater.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_radial_line_cover.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_radial_line_pattern.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_wedge_pattern.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_GlassBall40.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_doge.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_doge_small.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_white_noise.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_TinyCross.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_TinyDot.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_ScanSector.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_SolidCircleSmall.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_RoundedSquare.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_RadarBackground.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_MeterPanel.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_QuarterSector.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_ThreeQuarterRing.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_icon_automobile.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_icon_compute.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_icon_Developer.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_icon_drone.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_icon_Durability.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_icon_enterprise.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_icon_healthcare.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_icon_mobile.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_icon_multicore.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_icon_smartmeter.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_icon_visual_sensor.c \
		$(ARM2D_ROOT)/examples/common/asset/arm_2d_asset_icon_wearables.c
	DEFINES += -DRTE_Acceleration_Arm_2D_Extra_Controls
endif

# ==============================
# Benchmark 支持
# ==============================
ifeq ($(ARM2D_BENCHMARK_GENERIC),1)
	INCLUDES += -I$(ARM2D_ROOT)/examples/common/benchmark/
	SOURCES += \
		$(ARM2D_ROOT)/examples/common/benchmark/benchmark_generic.c \
		$(ARM2D_ROOT)/examples/common/benchmark/arm_2d_scene_benchmark_generic.c \
		$(ARM2D_ROOT)/examples/common/benchmark/arm_2d_scene_benchmark_generic_cover.c
	DEFINES += \
		-DRTE_Acceleration_Arm_2D_Extra_Benchmark \
		-DRTE_Acceleration_Arm_2D_Extra_Benchmark_Generic
endif

ifeq ($(ARM2D_BENCHMARK_WATCHPANEL),1)
	INCLUDES += -I$(ARM2D_ROOT)/examples/common/benchmark/
	SOURCES += \
		$(ARM2D_ROOT)/examples/common/benchmark/benchmark_watch_panel.c \
		$(ARM2D_ROOT)/examples/common/benchmark/arm_2d_scene_benchmark_watch_panel.c \
		$(ARM2D_ROOT)/examples/common/benchmark/arm_2d_scene_benchmark_watch_panel_cover.c
	DEFINES += \
		-DRTE_Acceleration_Arm_2D_Extra_Benchmark \
		-DRTE_Acceleration_Arm_2D_Extra_Benchmark_Watch_Panel
endif

# ==============================
# Demo 支持
# ==============================
INCLUDES += \
		-I$(ARM2D_ROOT)/examples/demos \
		-I$(ARM2D_ROOT)/examples/common/opcodes \
		-I$(ARM2D_ROOT)/examples/common/monochrome \
		-I$(ARM2D_ROOT)/examples/common/mask_generation
	SOURCES += \
		$(ARM2D_ROOT)/examples/demos/album_cover.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_atom.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_audiomark.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_balls.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_basics.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_blink.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_compass.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_console.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_console_window.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_filters.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_flight_attitude_instrument.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_font.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_gas_gauge.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_hollow_out_list.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_iir_blur.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_listview.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_matrix.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_menu.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_music_player.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_panel.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_pave.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_progress_status.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_qoi.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_qrcode.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_radars.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_rickrolling.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_ring_indicator.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_ruler.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_shaped_panel.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_space_badge.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_text_reader.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_tjpgd.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_transform.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_user_defined_opcode.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_virtual_resource.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_watch_face_01.c \
		$(ARM2D_ROOT)/examples/demos/arm_2d_scene_waveform.c \
		$(ARM2D_ROOT)/examples/demos/Battleship.c \
		$(ARM2D_ROOT)/examples/demos/doge_dance.c \
		$(ARM2D_ROOT)/examples/demos/Eyeball.c \
		$(ARM2D_ROOT)/examples/demos/film_mask.c \
		$(ARM2D_ROOT)/examples/demos/girl_dance.c \
		$(ARM2D_ROOT)/examples/demos/hollow_out_mask.c \
		$(ARM2D_ROOT)/examples/demos/LeftEye.c \
		$(ARM2D_ROOT)/examples/demos/pitch_scale_marker.c \
		$(ARM2D_ROOT)/examples/demos/rick_rolling_jpg_75.c \
		$(ARM2D_ROOT)/examples/demos/ring_indicator.c \
		$(ARM2D_ROOT)/examples/demos/roll_scale_marker.c \
		$(ARM2D_ROOT)/examples/demos/solid_line.c \
		$(ARM2D_ROOT)/examples/demos/solid_square.c \
		$(ARM2D_ROOT)/examples/demos/space_fleet.c \
		$(ARM2D_ROOT)/examples/demos/monochrome/arm_2d_scene_mono_clock.c \
		$(ARM2D_ROOT)/examples/demos/monochrome/arm_2d_scene_mono_histogram.c \
		$(ARM2D_ROOT)/examples/demos/monochrome/arm_2d_scene_mono_icon_menu.c \
		$(ARM2D_ROOT)/examples/demos/monochrome/arm_2d_scene_mono_list.c \
		$(ARM2D_ROOT)/examples/demos/monochrome/arm_2d_scene_mono_loading.c \
		$(ARM2D_ROOT)/examples/demos/monochrome/arm_2d_scene_mono_tracking_list.c \
		$(ARM2D_ROOT)/examples/demos/monochrome/SquareDigits.c \
		$(ARM2D_ROOT)/examples/demos/mask_generation/arm_2d_scene_mask_generation.c \
		$(ARM2D_ROOT)/examples/demos/mask_generation/circle_mask_generator.c



# ==============================
# Exmaple:
# ==============================

SRC_DIRS := . \
            ./../demos \
            $(QEMU_ARM2D_ROOT)/boot

DEFINES += -DRTE_Acceleration_Arm_2D_Scene0

INC_DIRS += \
            $(SRC_DIRS) 

# Add a prefix to INC_DIRS. So moduleA would become -ImoduleA. GCC understands this -I flag
INC_FLAGS += $(addprefix -I,$(INC_DIRS))
INC_FLAGS += $(INCLUDES)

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
