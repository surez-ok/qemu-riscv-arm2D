#include "Virtual_TFT_Port.h"
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "arm_2d.h"
#include <time.h>
#include "arm_2d_disp_adapters.h"

#include "__arm_2d_impl.h"

#undef main

#include "fb.h"
#include "qemu_dma.h"



//#define monochrome_2_RGB888(color)                (color < 128 ? 0x00000000 : __RGB32(0xFF, 0xA5, 0x00))             /* nixie tube */
//#define monochrome_2_RGB888(color)                (color < 128 ? 0x00000000 : __RGB32(0x00, 200, 0x00))             /* green screen inverse */
#define monochrome_2_RGB888(color)                (color < 128 ? 0x76837a : 0x1e1a17)             /* gray screen */
//#   define monochrome_2_RGB888(color)                (color < 128 ? 0x7bd01b : 0x003700)             /* green screen 2 */
//#   define monochrome_2_RGB888(color)                (color < 128 ? 0xb6c7e7 : 0x2043a4)             /* blue screen */

#define GRAY8_2_RGB888(color)                     (((color&0xFF)<<16)+((color&0xFF)<<8)+((color&0xFF)))
#define RGB565_2_RGB888(color)                    (((color&0xF800)<<8)+((color&0x7E0)<<5)+((color&0x1F)<<3))

#define RGB888_2_GRAY8(color)                     (((((color&0xff0000)>>16)) + (((color&0xff00)>>8)) + (((color&0xff)))) / 3)
#define RGB888_2_RGB565(color)                    ((((color&0xff0000)>>19) << 11) + (((color&0xff00)>>10) << 5) + (((color&0xff)>>3)))
#define RGB888_2_monochrome(color)                ((RGB888_2_GRAY8(color) < 128 )?0:1)

// 1 8(233) 16(565) 24(888) 32(8888)
#if VT_COLOR_DEPTH == 1
#define DEV_2_VT_RGB(color)                  monochrome_2_RGB888(color)
#define VT_RGB_2_DEV(color)                  RGB888_2_monochrome(color)

static uint8_t s_tFramebuffer[3][VT_WIDTH * VT_HEIGHT];

#elif VT_COLOR_DEPTH == 8
#define DEV_2_VT_RGB(color)                  GRAY8_2_RGB888(color)
#define VT_RGB_2_DEV(color)                  RGB888_2_GRAY8(color)

static uint8_t s_tFramebuffer[3][VT_WIDTH * VT_HEIGHT];

#elif VT_COLOR_DEPTH == 16
#define DEV_2_VT_RGB(color)                  RGB565_2_RGB888(color)
#define VT_RGB_2_DEV(color)                  RGB888_2_RGB565(color)

static uint16_t s_tFramebuffer[3][VT_WIDTH * VT_HEIGHT];

#elif VT_COLOR_DEPTH == 24 || VT_COLOR_DEPTH == 32
#define DEV_2_VT_RGB(color)                 (color)
#define VT_RGB_2_DEV(color)                 (color)
static uint32_t s_tFramebuffer[3][VT_WIDTH * VT_HEIGHT];

#endif

#ifndef VT_SCALING_RATIO
#   define VT_SCALING_RATIO     1
#endif

#if VT_WIDTH >= 1024 || VT_HEIGHT >= 1024
#   define VT_WINDOW_WIDTH     (VT_WIDTH / 4)
#   define VT_WINDOW_HEIGHT    (VT_HEIGHT / 4)
#elif VT_WIDTH >= 240 || VT_HEIGHT >= 240
#   define VT_WINDOW_WIDTH     (VT_WIDTH * VT_SCALING_RATIO)
#   define VT_WINDOW_HEIGHT    (VT_HEIGHT * VT_SCALING_RATIO)
#else
#   define VT_WINDOW_WIDTH      (VT_WIDTH * 2)
#   define VT_WINDOW_HEIGHT     (VT_HEIGHT * 2)
#endif

static uint32_t tft_fb[VT_WIDTH * VT_HEIGHT];
static uint32_t tft_fb2[VT_WIDTH * VT_HEIGHT];

uintptr_t __DISP_ADAPTER0_3FB_FB0_ADDRESS__;
uintptr_t __DISP_ADAPTER0_3FB_FB1_ADDRESS__;
uintptr_t __DISP_ADAPTER0_3FB_FB2_ADDRESS__;

static volatile bool sdl_inited = false;
static volatile bool sdl_refr_cpl = false;
static volatile bool sdl_quit_qry = false;
static volatile bool sdl_joined = false;

static bool left_button_is_down = false;
static int16_t last_x = 0;
static int16_t last_y = 0;


extern void VT_Fill_Single_Color(int32_t x1, int32_t y1, int32_t x2, int32_t y2, color_typedef color);
extern void VT_Fill_Multiple_Colors(int32_t x1, int32_t y1, int32_t x2, int32_t y2, color_typedef * color_p);

void VT_enter_global_mutex(void)
{
}

void VT_leave_global_mutex(void)
{
}


int32_t Disp0_DrawBitmap(int16_t x,int16_t y,int16_t width,int16_t height,const uint8_t *bitmap)
{
    VT_Fill_Multiple_Colors(x, y,x+width-1,y+height-1,(color_typedef*) bitmap);

    return 0;
}

int64_t arm_2d_helper_get_system_timestamp(void)
{
    return (int64_t)1000000ul;
}

uint32_t arm_2d_helper_get_reference_clock_frequency(void)
{
    return 1000000ul;
}

static uint8_t ramfb_init = 0;

void VT_Fill_Single_Color(int32_t x1, int32_t y1, int32_t x2, int32_t y2, color_typedef color)
{
if (ramfb_init == 0) {
    if (check_fw_cfg_dma()) {
        printf("guest fw_cfg dma-interface enabled \n");
    } else {
        printf("guest fw_cfg dma-interface NOT enabled - abort \n");
        return;
    }
    
    uint32_t fb_width = VT_WIDTH;
    uint32_t fb_height = VT_HEIGHT;
    uint32_t fb_bpp = 4;
    uint32_t fb_stride = fb_bpp * fb_width;

    fb_info fb = {
        .fb_addr = tft_fb,
        .fb_width = fb_width,
        .fb_height = fb_height,
        .fb_bpp = fb_bpp,

        .fb_stride = fb_stride,
        .fb_size = fb_stride * fb_height,
    };

    /* since this is just a "proof of concept", the complete "heap" serves as framebuffer... */
    if (ramfb_setup(&fb) != 0) {
        printf("error setting up ramfb \n");
    }
    ramfb_init = 1;
}
    /*Return if the area is out the screen*/
    if(x2 < 0) return;
    if(y2 < 0) return;
    if(x1 > VT_WIDTH - 1) return;
    if(y1 > VT_HEIGHT - 1) return;

    /*Truncate the area to the screen*/
    int32_t act_x1 = x1 < 0 ? 0 : x1;
    int32_t act_y1 = y1 < 0 ? 0 : y1;
    int32_t act_x2 = x2 > VT_WIDTH - 1 ? VT_WIDTH - 1 : x2;
    int32_t act_y2 = y2 > VT_HEIGHT - 1 ? VT_HEIGHT - 1 : y2;

    int32_t x;
    int32_t y;

    for(x = act_x1; x <= act_x2; x++) {
        for(y = act_y1; y <= act_y2; y++) {
            tft_fb[y * VT_WIDTH + x] = 0xff000000|DEV_2_VT_RGB(color);
        }
    }
}

void VT_Fill_Multiple_Colors(int32_t x1, int32_t y1, int32_t x2, int32_t y2, color_typedef * color_p)
{
if (ramfb_init == 0) {
    if (check_fw_cfg_dma()) {
        printf("guest fw_cfg dma-interface enabled \n");
    } else {
        printf("guest fw_cfg dma-interface NOT enabled - abort \n");
        return;
    }
    
    uint32_t fb_width = VT_WIDTH;
    uint32_t fb_height = VT_HEIGHT;
    uint32_t fb_bpp = 4;
    uint32_t fb_stride = fb_bpp * fb_width;

    fb_info fb = {
        .fb_addr = tft_fb,
        .fb_width = fb_width,
        .fb_height = fb_height,
        .fb_bpp = fb_bpp,

        .fb_stride = fb_stride,
        .fb_size = fb_stride * fb_height,
    };

    /* since this is just a "proof of concept", the complete "heap" serves as framebuffer... */
    if (ramfb_setup(&fb) != 0) {
        printf("error setting up ramfb \n");
    }
    ramfb_init = 1;
}
    /*Return if the area is out the screen*/
    if(x2 < 0) return;
    if(y2 < 0) return;
    if(x1 > VT_WIDTH - 1) return;
    if(y1 > VT_HEIGHT - 1) return;

    /*Truncate the area to the screen*/
    int32_t act_x1 = x1 < 0 ? 0 : x1;
    int32_t act_y1 = y1 < 0 ? 0 : y1;
    int32_t act_x2 = x2 > VT_WIDTH - 1 ? VT_WIDTH - 1 : x2;
    int32_t act_y2 = y2 > VT_HEIGHT - 1 ? VT_HEIGHT - 1 : y2;

    int32_t x;
    int32_t y;

    for(y = act_y1; y <= act_y2; y++) {
        for(x = act_x1; x <= act_x2; x++) {
            tft_fb[y * VT_WIDTH + x] = 0xff000000|DEV_2_VT_RGB(*color_p);
            color_p++;
        }

        color_p += x2 - act_x2;
    }
}

