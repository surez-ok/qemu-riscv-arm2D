#include <stdio.h>
#include <stdint.h>
#include "fb.h"
#include "qemu_dma.h"
#include "image_rgb_map.h"

#define FB_WIDTH 1024
#define FB_HEIGHT 768
#define FB_BPP 4

uint32_t tb_array[FB_WIDTH * FB_HEIGHT];
void kernel_main(void) {

  if (check_fw_cfg_dma()) {
    printf("guest fw_cfg dma-interface enabled \n");
  } else {
    printf("guest fw_cfg dma-interface NOT enabled - abort \n");
    return;
  }
  uint32_t fb_stride = FB_BPP * FB_WIDTH;

  fb_info fb = {
    .fb_addr = (uint64_t)tb_array,
    .fb_width = FB_WIDTH,
    .fb_height = FB_HEIGHT,
    .fb_bpp = FB_BPP,

    .fb_stride = fb_stride,
    .fb_size = fb_stride * FB_HEIGHT,
  };

  /* since this is just a "proof of concept", the complete "heap" serves as framebuffer... */
  if (ramfb_setup(&fb) != 0) {
    printf("error setting up ramfb \n");
  }
  
  printf("setup ramfb successfull\n");

  uint8_t pixel[3] = {255, 255, 255};

  for (int i = 0; i < fb.fb_width; i++) {
     for (int j = 0; j < fb.fb_height; j++) {
       write_rgb256_pixel(&fb, i, j, pixel);
     }
  }

  draw_rgb256_map(&fb, 329, 440, (uint8_t*)&imgArray[0]);

  while (1);
}
