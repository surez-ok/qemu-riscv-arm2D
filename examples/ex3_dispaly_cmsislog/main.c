#include "RTE_Components.h"
#include "arm_2d.h"
#include "arm_2d_disp_adapters.h"
//#include "perf_counter.h"
#include "arm_2d_disp_adapter_0.h"
#include <stdio.h>

#include <stdio.h>
#include "arm_2d_helper.h"

#include "arm_2d_scenes.h"
#include "arm_2d_disp_adapters.h"

#ifdef RTE_Acceleration_Arm_2D_Extra_Benchmark
#   include "arm_2d_benchmark.h"
#endif


#include "arm_2d_scene_meter.h"
#include "arm_2d_scene_watch.h"
#include "arm_2d_scene_fitness.h"
#include "arm_2d_scene_alarm_clock.h"
#include "arm_2d_scene_histogram.h"
#include "arm_2d_scene_fan.h"
#include "arm_2d_scene_bubble_charging.h"
#include "arm_2d_scene_animate_background.h"
#include "arm_2d_scene_knob.h"

#include "arm_2d_demos.h"

#   define LCD_TARGET_FPS       60

#include "arm_2d_scenes.h"
extern
arm_2d_scene_player_t DISP0_ADAPTER;
int main (void)
{
    arm_irq_safe {
        arm_2d_init();
    }

    disp_adapter0_init();

#if defined(RTE_Acceleration_Arm_2D_Scene0)
    arm_2d_scene0_init(&DISP0_ADAPTER);
#elif defined(RTE_Acceleration_Arm_2D_Scene1)
    arm_2d_scene1_init(&DISP0_ADAPTER);
#elif defined(RTE_Acceleration_Arm_2D_Scene2)
    arm_2d_scene2_init(&DISP0_ADAPTER);
#elif defined(RTE_Acceleration_Arm_2D_Scene3)
    arm_2d_scene3_init(&DISP0_ADAPTER);
#elif defined(RTE_Acceleration_Arm_2D_Scene4)
    arm_2d_scene4_init(&DISP0_ADAPTER);
#elif defined(RTE_Acceleration_Arm_2D_Scene5)
    arm_2d_scene5_init(&DISP0_ADAPTER);
#endif

    while(1) {
        disp_adapter0_task();
    }

 }

