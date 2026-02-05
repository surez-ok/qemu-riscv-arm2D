#include "RTE_Components.h"
#include "arm_2d.h"
#include "arm_2d_disp_adapters.h"
//#include "perf_counter.h"
#include "arm_2d_disp_adapter_0.h"
#include <stdio.h>

extern void VT_Fill_Multiple_Colors();
int main(void) 
{

    arm_irq_safe
    {
        arm_2d_init(); // 初始化 arm-2d
    }
   // VT_Fill_Multiple_Colors(0, 0, 768, 1024, 0xFFFFFFFF);
    disp_adapter0_init();
    while(1)
    {
    //    VT_Fill_Multiple_Colors(0, 0, 768, 1024, 0x55555555);
     //   disp_adapter0_task();
    }
}
