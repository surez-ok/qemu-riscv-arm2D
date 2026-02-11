# ==============================
# ARM-2D Library Makefile
# ==============================

# 输出静态库
TARGET_LIB = libarm2d.a

ifeq ($(ARM2D_HOST),1)
	DEFINES += -DHOST
	DEFINES += -DARM_SECTION\(x\)= -D__va_list=va_list
	CFLAGS := -fms-extensions -Wno-macro-redefined
else
	ifeq ($(PLATFORM_VIRT),)
		$(error PLATFORM_VIRT must be set when ARM2D_HOST=0)
	endif
	INCLUDES := -I$(PLATFORM_VIRT)/
	INCLUDES += -I$(PLATFORM_VIRT)/math/   
	INCLUDES += -I$(PLATFORM_VIRT)/qemu-display-ramfb

DEFINES += \
	-DRTE_Acceleration_Arm_2D_Helper_Disp_Adapter0

	SOURCES := \
	$(PLATFORM_VIRT)/arm_2d_disp_adapter_0.c \
	$(PLATFORM_VIRT)/Virtual_TFT_Port.c
	SOURCES += \
	$(PLATFORM_VIRT)/math/arm_common_tables.c \
	$(PLATFORM_VIRT)/math/arm_cos_f32.c \
	$(PLATFORM_VIRT)/math/arm_cos_q31.c \
	$(PLATFORM_VIRT)/math/arm_sin_f32.c \
	$(PLATFORM_VIRT)/math/arm_sin_q31.c
	SOURCES += \
	$(PLATFORM_VIRT)/qemu-display-ramfb/fb.c \
	$(PLATFORM_VIRT)/qemu-display-ramfb/qemu_dma.c
	CFLAGS := -Wno-nonnull-compare -Wno-unused-value -fms-extensions
endif

INCLUDES += -ILibrary/Include/template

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
	Library/Source/arm_2d.c \
	Library/Source/arm_2d_async.c \
	Library/Source/arm_2d_draw.c \
	Library/Source/arm_2d_conversion.c \
	Library/Source/arm_2d_helium.c \
	Library/Source/arm_2d_alpha_blending.c \
	Library/Source/arm_2d_transform.c \
	Library/Source/arm_2d_filter.c

INCLUDES += -ILibrary/Include/

ifeq ($(ARM2D_HELPER),1)
	INCLUDES += -IHelper/Include/ 
	SOURCES += \
		Helper/Source/arm_2d_helper.c \
		Helper/Source/arm_2d_helper_pfb.c \
		Helper/Source/arm_2d_helper_scene.c \
		Helper/Source/arm_2d_helper_list.c \
		Helper/Source/arm_2d_helper_shape.c \
		Helper/Source/arm_2d_helper_control.c \
		Helper/Source/arm_2d_asset_white_dot_small.c \
		Helper/Source/arm_2d_asset_cmsis_logo.c \
		Helper/Source/arm_2d_asset_circle_small.c \
		Helper/Source/arm_2d_helper_built_in.c \
		Helper/Source/busy_wheel.c \
		Helper/Source/console_box.c
	DEFINES += -DRTE_Acceleration_Arm_2D_Helper_PFB
endif

ifeq ($(ARM2D_HELPER),1)
	INCLUDES += \
		-Iexamples/common/scenes/alarm_clock \
		-Iexamples/common/scenes/animate_background \
		-Iexamples/common/scenes/bubble_charging \
		-Iexamples/common/scenes/fan \
		-Iexamples/common/scenes/fitness \
		-Iexamples/common/scenes/histogram \
		-Iexamples/common/scenes/knob \
		-Iexamples/common/scenes/meter \
		-Iexamples/common/scenes/watch
	SOURCES += \
		examples/common/scenes/alarm_clock/arm_2d_scene_alarm_clock.c \
		examples/common/scenes/animate_background/arm_2d_scene_animate_background.c \
		examples/common/scenes/animate_background/arm_2d_scene_animate_background_vres.c \
		examples/common/scenes/bubble_charging/arm_2d_scene_bubble_charging.c \
		examples/common/scenes/fan/arm_2d_scene_fan.c \
		examples/common/scenes/fitness/arm_2d_scene_fitness.c \
		examples/common/scenes/histogram/arm_2d_scene_histogram.c \
		examples/common/scenes/knob/arm_2d_scene_knob.c \
		examples/common/scenes/meter/arm_2d_scene_meter.c \
		examples/common/scenes/watch/arm_2d_scene_watch.c
endif

# ==============================
# RTOS 支持
# ==============================
ifeq ($(ARM2D_CMSIS_RTOS2),1)
	SOURCES += Helper/Source/template/arm_2d_helper_rtos_cmsis_rtos2.c
	DEFINES += -DRTE_Acceleration_Arm_2D_Helper_RTOS_CMSIS_RTOS2
endif

ifeq ($(ARM2D_RT_THREAD),1)
	SOURCES += Helper/Source/template/arm_2d_helper_rtos_rt_thread.c
	DEFINES += -DRTE_Acceleration_Arm_2D_Helper_RTOS_RT_Thread
endif

# ==============================
# LCD Printf 支持
# ==============================
ifeq ($(ARM2D_LCD_PRINTF),1)
	INCLUDES += -Iexamples/common/controls/
	SOURCES += \
		Helper/Source/arm_2d_helper_font.c \
		Helper/Source/GLCD_Fonts.c
	DEFINES += -DRTE_Acceleration_Arm_2D_Extra_LCD_printf
endif

# ==============================
# 图像加载器支持（TJPGD 等）
# ==============================
ifeq ($(ARM2D_TJPGD_LOADER),1)
	INCLUDES += \
		-Iexamples/common/loader \
		-Iexamples/common/loader/tjpgd_loader \
		-Iexamples/common/loader/qoi_loader \
		-Iexamples/common/loader/freetype_loader/freetype/include \
		-Iexamples/common/loader/zjpgd_loader

	SOURCES += \
		examples/common/opcodes/arm_2d_user_opcode_draw_circle.c \
		examples/common/opcodes/arm_2d_user_opcode_draw_line.c \
		examples/common/loader/generic_loader/arm_2d_generic_loader.c \
		examples/common/loader/__arm_2d_loader_common.c \
		examples/common/loader/tjpgd_loader/tjpgd_loader.c \
		examples/common/loader/tjpgd_loader/tjpgd/tjpgd.c \
		examples/common/loader/zjpgd_loader/zjpgd_loader.c \
		examples/common/loader/zjpgd_loader/zjpgd/zjpgd.c \
		examples/common/loader/qoi_loader/qoi_loader.c \
		examples/common/loader/qoi_loader/qoi_decoder/arm_qoi_decoder.c \
		examples/common/loader/freetype_loader/freetype_loader.c \
		examples/common/loader/freetype_loader/freetype/src/base/ftsystem.c \
		examples/common/loader/freetype_loader/freetype/src/base/ftinit.c \
		examples/common/loader/freetype_loader/freetype/src/base/ftbase.c \
		examples/common/loader/freetype_loader/freetype/src/base/ftdebug.c \
		examples/common/loader/freetype_loader/freetype/src/base/ftbitmap.c \
		examples/common/loader/freetype_loader/freetype/src/base/ftglyph.c \
		examples/common/loader/freetype_loader/freetype/src/sfnt/sfnt.c \
		examples/common/loader/freetype_loader/freetype/src/truetype/truetype.c \
		examples/common/loader/freetype_loader/freetype/src/smooth/smooth.c \
		examples/common/loader/freetype_loader/freetype/src/autofit/autofit.c \
		examples/common/loader/freetype_loader/freetype/src/cff/cff.c \
		examples/common/loader/freetype_loader/freetype/src/psaux/psaux.c
	DEFINES += \
		-DRTE_Acceleration_Arm_2D_Extra_TJpgDec_Loader \
		-DRTE_Acceleration_Arm_2D_Extra_ZJpgDec_Loader \
		-DRTE_Acceleration_Arm_2D_Extra_JPEG_Loader \
		-DRTE_Acceleration_Arm_2D_Extra_Loader \
		-DRTE_Acceleration_Arm_2D_Extra_QOI_Loader \
		-DRTE_Acceleration_Arm_2D_Extra_FreeType_Loader
	DEFINES += \
		-DZJD_USR_CFG=\"arm_zjpgd_cfg.h\"
endif

# ==============================
# Controls 支持
# ==============================
ifeq ($(ARM2D_CONTROLS),1)
	INCLUDES += -Iexamples/common/controls/
	SOURCES += \
		examples/common/controls/controls.c \
		examples/common/controls/spinning_wheel.c \
		examples/common/controls/progress_bar_drill.c \
		examples/common/controls/progress_bar_flowing.c \
		examples/common/controls/progress_bar_simple.c \
		examples/common/controls/progress_bar_round.c \
		examples/common/controls/__simple_list.c \
		examples/common/controls/number_list.c \
		examples/common/controls/text_list.c \
		examples/common/controls/text_tracking_list.c \
		examples/common/controls/progress_wheel.c \
		examples/common/controls/list_view.c \
		examples/common/controls/icon_list.c \
		examples/common/controls/battery_gasgauge.c \
		examples/common/controls/dynamic_nebula.c \
		examples/common/controls/histogram.c \
		examples/common/controls/spin_zoom_widget.c \
		examples/common/controls/cloudy_glass.c \
		examples/common/controls/meter_pointer.c \
		examples/common/controls/text_box.c \
		examples/common/controls/qrcode_box/qrcode_box.c \
		examples/common/controls/qrcode_box/qrcodegen.c \
		examples/common/controls/crt_screen.c \
		examples/common/controls/image_box.c \
		examples/common/controls/foldable_panel.c \
		examples/common/controls/ring_indication.c \
		examples/common/controls/waveform_view.c \
		examples/common/asset/arm_2d_asset_WhiteDotMiddle.c \
		examples/common/asset/arm_2d_asset_WhiteDotBig.c \
		examples/common/asset/arm_2d_asset_SpinWheel.c \
		examples/common/asset/arm_2d_asset_blue_slashes.c \
		examples/common/asset/arm_2d_asset_wave.c \
		examples/common/asset/arm_2d_asset_GreenCircle.c \
		examples/common/asset/arm_2d_asset_QuaterArcSmall.c \
		examples/common/asset/arm_2d_asset_QuaterArcMiddle.c \
		examples/common/asset/arm_2d_asset_QuaterArcBig.c \
		examples/common/asset/arm_2d_asset_ListCover.c \
		examples/common/asset/arm_2d_asset_battery_boarder_1.c \
		examples/common/asset/arm_2d_asset_battery_gasgauge_block.c \
		examples/common/asset/arm_2d_asset_battery_gasgauge_grade_boarder.c \
		examples/common/asset/arm_2d_asset_SinWave.c \
		examples/common/asset/arm_2d_asset_glass_reflection_wide.c \
		examples/common/asset/arm_2d_asset_glass_reflection_narrow.c \
		examples/common/asset/arm_2d_asset_Lighting.c \
		examples/common/asset/arm_2d_asset_Pointer.c \
		examples/common/asset/arm_2d_asset_watch_panel.c \
		examples/common/asset/arm_2d_asset_pointer_sec.c \
		examples/common/asset/arm_2d_asset_gear_01.c \
		examples/common/asset/arm_2d_asset_gear_02.c \
		examples/common/asset/arm_2d_asset_star.c \
		examples/common/asset/arm_2d_asset_small_icon_sun.c \
		examples/common/asset/arm_2d_asset_software.c \
		examples/common/asset/arm_2d_asset_circle_mask.c \
		examples/common/asset/arm_2d_asset_wifi_signal.c \
		examples/common/asset/arm_2d_asset_helium.c \
		examples/common/asset/arm_2d_asset_background.c \
		examples/common/asset/arm_2d_asset_BackgroundSmall.c \
		examples/common/asset/arm_2d_asset_WatchCoverRound.c \
		examples/common/asset/arm_2d_asset_GlassHalo.c \
		examples/common/asset/arm_2d_asset_alarm_clock_font32.c \
		examples/common/asset/arm_2d_asset_alarm_clock_font64.c \
		examples/common/asset/arm_2d_asset_ECG.c \
		examples/common/asset/arm_2d_asset_ECGScan.c \
		examples/common/asset/arm_2d_asset_fan_blade.c \
		examples/common/asset/arm_2d_asset_RadialGradient.c \
		examples/common/asset/arm_2d_asset_GlassBall.c \
		examples/common/asset/arm_2d_asset_HallowOutCircleMask.c \
		examples/common/asset/arm_2d_asset_Fire8x4.c \
		examples/common/asset/arm_2d_asset_DigitsFont.c \
		examples/common/asset/arm_2d_asset_liberalsans_regular_ascii_font14.c \
		examples/common/asset/arm_2d_asset_liberalsans_regular_ascii_font32.c \
		examples/common/asset/arm_2d_asset_liberalsans_regular_ascii_font64.c \
		examples/common/asset/arm_2d_asset_ClockMarking.c \
		examples/common/asset/arm_2d_asset_compass.c \
		examples/common/asset/arm_2d_asset_Earth.c \
		examples/common/asset/arm_2d_asset_knob_circle_quater.c \
		examples/common/asset/arm_2d_asset_radial_line_cover.c \
		examples/common/asset/arm_2d_asset_radial_line_pattern.c \
		examples/common/asset/arm_2d_asset_wedge_pattern.c \
		examples/common/asset/arm_2d_asset_GlassBall40.c \
		examples/common/asset/arm_2d_asset_doge.c \
		examples/common/asset/arm_2d_asset_doge_small.c \
		examples/common/asset/arm_2d_asset_white_noise.c \
		examples/common/asset/arm_2d_asset_TinyCross.c \
		examples/common/asset/arm_2d_asset_TinyDot.c \
		examples/common/asset/arm_2d_asset_ScanSector.c \
		examples/common/asset/arm_2d_asset_SolidCircleSmall.c \
		examples/common/asset/arm_2d_asset_RoundedSquare.c \
		examples/common/asset/arm_2d_asset_RadarBackground.c \
		examples/common/asset/arm_2d_asset_MeterPanel.c \
		examples/common/asset/arm_2d_asset_QuarterSector.c \
		examples/common/asset/arm_2d_asset_ThreeQuarterRing.c \
		examples/common/asset/arm_2d_asset_icon_automobile.c \
		examples/common/asset/arm_2d_asset_icon_compute.c \
		examples/common/asset/arm_2d_asset_icon_Developer.c \
		examples/common/asset/arm_2d_asset_icon_drone.c \
		examples/common/asset/arm_2d_asset_icon_Durability.c \
		examples/common/asset/arm_2d_asset_icon_enterprise.c \
		examples/common/asset/arm_2d_asset_icon_healthcare.c \
		examples/common/asset/arm_2d_asset_icon_mobile.c \
		examples/common/asset/arm_2d_asset_icon_multicore.c \
		examples/common/asset/arm_2d_asset_icon_smartmeter.c \
		examples/common/asset/arm_2d_asset_icon_visual_sensor.c \
		examples/common/asset/arm_2d_asset_icon_wearables.c
	DEFINES += -DRTE_Acceleration_Arm_2D_Extra_Controls
endif

# ==============================
# Benchmark 支持
# ==============================
ifeq ($(ARM2D_BENCHMARK_GENERIC),1)
	INCLUDES += -Iexamples/common/benchmark/
	SOURCES += \
		examples/common/benchmark/benchmark_generic.c \
		examples/common/benchmark/arm_2d_scene_benchmark_generic.c \
		examples/common/benchmark/arm_2d_scene_benchmark_generic_cover.c
	DEFINES += \
		-DRTE_Acceleration_Arm_2D_Extra_Benchmark \
		-DRTE_Acceleration_Arm_2D_Extra_Benchmark_Generic
endif

ifeq ($(ARM2D_BENCHMARK_WATCHPANEL),1)
	INCLUDES += -Iexamples/common/benchmark/
	SOURCES += \
		examples/common/benchmark/benchmark_watch_panel.c \
		examples/common/benchmark/arm_2d_scene_benchmark_watch_panel.c \
		examples/common/benchmark/arm_2d_scene_benchmark_watch_panel_cover.c
	DEFINES += \
		-DRTE_Acceleration_Arm_2D_Extra_Benchmark \
		-DRTE_Acceleration_Arm_2D_Extra_Benchmark_Watch_Panel
endif

# ==============================
# Demo 支持
# ==============================
INCLUDES += \
		-Iexamples/demos \
		-Iexamples/common/opcodes
	SOURCES += \
		examples/demos/album_cover.c \
		examples/demos/arm_2d_scene_atom.c \
		examples/demos/arm_2d_scene_audiomark.c \
		examples/demos/arm_2d_scene_balls.c \
		examples/demos/arm_2d_scene_basics.c \
		examples/demos/arm_2d_scene_blink.c \
		examples/demos/arm_2d_scene_compass.c \
		examples/demos/arm_2d_scene_console.c \
		examples/demos/arm_2d_scene_console_window.c \
		examples/demos/arm_2d_scene_filters.c \
		examples/demos/arm_2d_scene_flight_attitude_instrument.c \
		examples/demos/arm_2d_scene_font.c \
		examples/demos/arm_2d_scene_gas_gauge.c \
		examples/demos/arm_2d_scene_hollow_out_list.c \
		examples/demos/arm_2d_scene_iir_blur.c \
		examples/demos/arm_2d_scene_listview.c \
		examples/demos/arm_2d_scene_matrix.c \
		examples/demos/arm_2d_scene_menu.c \
		examples/demos/arm_2d_scene_music_player.c \
		examples/demos/arm_2d_scene_panel.c \
		examples/demos/arm_2d_scene_pave.c \
		examples/demos/arm_2d_scene_progress_status.c \
		examples/demos/arm_2d_scene_qoi.c \
		examples/demos/arm_2d_scene_qrcode.c \
		examples/demos/arm_2d_scene_radars.c \
		examples/demos/arm_2d_scene_rickrolling.c \
		examples/demos/arm_2d_scene_ring_indicator.c \
		examples/demos/arm_2d_scene_ruler.c \
		examples/demos/arm_2d_scene_shaped_panel.c \
		examples/demos/arm_2d_scene_space_badge.c \
		examples/demos/arm_2d_scene_text_reader.c \
		examples/demos/arm_2d_scene_tjpgd.c \
		examples/demos/arm_2d_scene_transform.c \
		examples/demos/arm_2d_scene_user_defined_opcode.c \
		examples/demos/arm_2d_scene_virtual_resource.c \
		examples/demos/arm_2d_scene_watch_face_01.c \
		examples/demos/arm_2d_scene_waveform.c \
		examples/demos/Battleship.c \
		examples/demos/doge_dance.c \
		examples/demos/Eyeball.c \
		examples/demos/film_mask.c \
		examples/demos/girl_dance.c \
		examples/demos/hollow_out_mask.c \
		examples/demos/LeftEye.c \
		examples/demos/pitch_scale_marker.c \
		examples/demos/rick_rolling_jpg_75.c \
		examples/demos/ring_indicator.c \
		examples/demos/roll_scale_marker.c \
		examples/demos/solid_line.c \
		examples/demos/solid_square.c \
		examples/demos/space_fleet.c
# ==============================
# 编译规则
# ==============================

OBJECTS := $(SOURCES:.c=.o)
DEPS := $(OBJECTS:.o=.d)

CFLAGS += -g $(SUBDIR_CFLAGS) $(MARCH_FLAG) $(INCLUDES) $(DEFINES)
all: $(TARGET_LIB)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET_LIB): $(OBJECTS)
	$(AR) rcs $@ $^

clean:
	$(RM) -rf $(OBJECTS) $(TARGET_LIB) $(DEPS)

-include $(DEPS)

.PHONY: all clean
