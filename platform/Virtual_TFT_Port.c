#include "Virtual_TFT_Port.h"
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "arm_2d.h"
#include <time.h>
#include "arm_2d_disp_adapters.h"

#include "__arm_2d_impl.h"

#include "fb.h"
#include "qemu_dma.h"
#include <stdio.h>

uint32_t SystemCoreClock = 1000000ul;

static uint32_t tft_fb[VT_WIDTH * VT_HEIGHT];

void VT_enter_global_mutex(void){}

void VT_leave_global_mutex(void){}

int64_t arm_2d_helper_get_system_timestamp(void)
{
    uint64_t time;

    __asm__ volatile ("rdtime %0" : "=r"(time));
    // virt timer freq = 10M
    return (int64_t)(time / 10);
}

uint32_t arm_2d_helper_get_reference_clock_frequency(void)
{
    return 1000000ul;
}

static int8_t ramfb_intial = 0;
#define FB_BPP 4
fb_info fb;
__OVERRIDE_WEAK
int32_t Disp0_DrawBitmap(int16_t x,int16_t y,int16_t width,int16_t height,const uint8_t *bitmap)
{
    if (ramfb_intial == 0) {

        fb_setup(&fb, (uint64_t)tft_fb, VT_WIDTH, VT_HEIGHT, FB_BPP);
        ramfb_intial = 1;
    }

    fb_draw_bitmap(&fb, x, y, width, height, bitmap);

    return 0;
}
