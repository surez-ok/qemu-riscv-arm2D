#include  <stdint.h>

#define fourcc_code(a, b, c, d) ((uint32_t)(a) | ((uint32_t)(b) << 8) | \
                                 ((uint32_t)(c) << 16) | ((uint32_t)(d) << 24))


#define DRM_FORMAT_RGB565       fourcc_code('R', 'G', '1', '6') /* [15:0] R:G:B 5:6:5 little endian */
#define DRM_FORMAT_RGB888       fourcc_code('R', 'G', '2', '4') /* [23:0] R:G:B little endian */
#define DRM_FORMAT_XRGB8888     fourcc_code('X', 'R', '2', '4') /* [31:0] x:R:G:B 8:8:8:8 little endian */

typedef struct {
    uint64_t fb_addr;
    uint32_t fb_width;
    uint32_t fb_height;
    uint32_t fb_bpp;
} fb_info;

void fb_setup(fb_info *fb,
              uint64_t virt_fb_addr,
              uint32_t fb_width,
              uint32_t fb_height,
              uint32_t fb_bpp);

int32_t fb_fill_single_color(fb_info *fb,
                            uint16_t x,
                            uint16_t y,
                            uint16_t width,
                            uint16_t height,
                            const uint8_t color[4]);

int32_t fb_draw_bitmap(fb_info *fb,
                      uint16_t x,
                      uint16_t y,
                      uint16_t width,
                      uint16_t height,
                      const uint8_t *bitmap);