#include <stdio.h>
#include <stdint.h>
#include "fb.h"
#include "image_rgb_map.h"

#define FB_WIDTH 1024
#define FB_HEIGHT 768
#define FB_BPP 4

uint32_t tb_array[FB_WIDTH * FB_HEIGHT];

void kernel_main(void)
{
  fb_info fb;

  fb_setup(&fb, tb_array, FB_WIDTH, FB_HEIGHT, FB_BPP);
  // 0xEEF1C5
  uint8_t pixel_1[4] = {255, 255, 255, 0}; // white

  fb_fill_single_color(&fb, 0, 0, 1024, 768, pixel_1);

  uint8_t pixel_2[4] = {0, 0, 255, 0}; // red

  fb_fill_single_color(&fb, 300, 300, 200, 200, pixel_2);

  fb_draw_bitmap(&fb, 20, 20, 329, 440, (uint8_t*)&c_bmpimgArrayCCCA8888[0]);

  while (1);
}
