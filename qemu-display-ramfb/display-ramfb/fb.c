#include <stdint.h>
#include <string.h>
#include <stdio.h>

#include "fb.h"
#include "qemu_dma.h"

static int __ramfb_setup(fb_info *fb)
{
    uint32_t select = qemu_cfg_find_file();
    if (select == 0) {
        return 1;
    }

    uint32_t fb_stride = fb->fb_bpp * fb->fb_width;

    struct QemuRAMFBCfg cfg = {
        .addr   = __builtin_bswap64(fb->fb_addr),
        .fourcc = __builtin_bswap32(DRM_FORMAT_XRGB8888),
        .flags  = __builtin_bswap32(0),
        .width  = __builtin_bswap32(fb->fb_width),
        .height = __builtin_bswap32(fb->fb_height),
        .stride = __builtin_bswap32(fb_stride),
    };
    qemu_cfg_write_entry(&cfg, select, sizeof(cfg));

    return 0;
}

void fb_setup(fb_info *fb,
              uint64_t virt_fb_addr,
              uint32_t fb_width,
              uint32_t fb_height,
              uint32_t fb_bpp)
{
    int ret = check_fw_cfg_dma();
    if (ret == 0) {
        printf("guest fw_cfg dma-interface enabled \n");
    } else {
        printf("guest fw_cfg dma-interface NOT enabled - abort! \n");
        return;
    }

    fb->fb_addr = (uint64_t)virt_fb_addr;
    fb->fb_width = fb_width;
    fb->fb_height = fb_height;
    fb->fb_bpp = fb_bpp;

    /* since this is just a "proof of concept", the complete "heap" serves as framebuffer... */
    if (__ramfb_setup(fb) != 0) {
        printf("error setting up ramfb! \n");
        return;
    }

    printf("setup ramfb success\n");
}

/**
 * Fill single color onto the framebuffer
 *
 * @param fb Framebuffer information
 * @param x Top-left X coordinate
 * @param y Top-left Y coordinate
 * @param width Bitmap width in pixels
 * @param height Bitmap height in pixels
 * @param bitmap single color(XRGB8888)
 * @return 0 on success, -1 on failure
 */
int32_t fb_fill_single_color(fb_info *fb,
                            uint16_t x,
                            uint16_t y,
                            uint16_t width,
                            uint16_t height,
                            const uint8_t color[4])
{
    if (!fb || fb->fb_bpp != 4) {
        return -1;
    }

    if (x >= fb->fb_width || y >= fb->fb_height ||
        width == 0 || height == 0) {
        return -1;
    }

    uint16_t draw_width = width;
    uint16_t draw_height = height;

    if (x + draw_width > fb->fb_width) {
        draw_width = fb->fb_width - x;
    }
    if (y + draw_height > fb->fb_height) {
        draw_height = fb->fb_height - y;
    }

    size_t dst_stride = fb->fb_width * fb->fb_bpp;

    for (uint16_t row = 0; row < draw_height; row++) {
        for (uint16_t col = 0; col < draw_width; col++) {
            uint8_t *dst_start = (uint8_t*)fb->fb_addr + (y + row) * dst_stride + (x + col) * fb->fb_bpp;
            memcpy(dst_start, color, fb->fb_bpp);
        }
    }

    return 0;
}

/**
 * Draw a bitmap onto the framebuffer
 * @note bitmap must be in same pixel format as framebuffer (BGRA8888, 4 BPP)
 *
 * @param fb Framebuffer information
 * @param x Top-left X coordinate
 * @param y Top-left Y coordinate
 * @param width Bitmap width in pixels
 * @param height Bitmap height in pixels
 * @param bitmap Bitmap data (pixel format must match framebuffer)
 * @return 0 on success, -1 on failure
 */
int32_t fb_draw_bitmap(fb_info *fb,
                      uint16_t x,
                      uint16_t y,
                      uint16_t width,
                      uint16_t height,
                      const uint8_t *bitmap)
{
    if (!fb || !bitmap || fb->fb_bpp != 4) {
        return -1;
    }

    if (x >= fb->fb_width || y >= fb->fb_height ||
        width == 0 || height == 0) {
        return -1;
    }

    uint16_t draw_width = width;
    uint16_t draw_height = height;

    if (x + draw_width > fb->fb_width) {
        draw_width = fb->fb_width - x;
    }
    if (y + draw_height > fb->fb_height) {
        draw_height = fb->fb_height - y;
    }

    size_t src_stride = width * fb->fb_bpp;
    size_t dst_stride = fb->fb_width * fb->fb_bpp;
    size_t draw_stride = draw_width * fb->fb_bpp;

    uint8_t *dst_start = (uint8_t*)fb->fb_addr + y * dst_stride + x * fb->fb_bpp;
    const uint8_t *src_start = bitmap;

    for (uint16_t row = 0; row < draw_height; row++) {
        memcpy(dst_start + row * dst_stride,
               src_start + row * src_stride,
               draw_stride);
    }

    return 0;
}
