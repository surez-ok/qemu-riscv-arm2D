#ifndef _VIRTUAL_TFT_PORT_H_
#define _VIRTUAL_TFT_PORT_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include "arm_2d_cfg.h"
#include "arm_2d_disp_adapter_0.h"

#define __DISP0_CFG_SCEEN_HEIGHT__ 768
#define __DISP0_CFG_SCEEN_WIDTH__ 1024

#if     __DISP0_CFG_ROTATE_SCREEN__ == 1\
    ||  __DISP0_CFG_ROTATE_SCREEN__ == 3
#   define VT_WIDTH           __DISP0_CFG_SCEEN_HEIGHT__
#   define VT_HEIGHT          __DISP0_CFG_SCEEN_WIDTH__
#else
#   define VT_WIDTH           __DISP0_CFG_SCEEN_WIDTH__
#   define VT_HEIGHT          __DISP0_CFG_SCEEN_HEIGHT__
#endif

#if __DISP0_CFG_COLOR_SOLUTION__ == 0
#   define VT_COLOR_DEPTH     __DISP0_CFG_COLOUR_DEPTH__
#elif __DISP0_CFG_COLOR_SOLUTION__ == 1         /* monochrome */
#   define VT_COLOR_DEPTH     1
#endif

#define VT_COLOR_DEPTH 32

#define VT_VIRTUAL_MACHINE 0                   /*Different rendering should be used if running in a Virtual machine*/

#if VT_COLOR_DEPTH == 1 || VT_COLOR_DEPTH == 8 || VT_COLOR_DEPTH == 16 || VT_COLOR_DEPTH == 24 || VT_COLOR_DEPTH == 32
#if VT_COLOR_DEPTH == 1 || VT_COLOR_DEPTH == 8
typedef uint8_t color_typedef;
#elif VT_COLOR_DEPTH == 16
typedef uint16_t color_typedef;
#elif VT_COLOR_DEPTH == 24 || VT_COLOR_DEPTH == 32
typedef uint32_t color_typedef;
#endif
#else
#error "Invalid VT_COLOR_DEPTH in Virtual_TFT_Port.h"
#endif

extern void VT_enter_global_mutex(void);
extern void VT_leave_global_mutex(void);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif //_VIRTUAL_TFT_PORT_H_
