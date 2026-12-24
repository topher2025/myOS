#ifndef MYOS_KERNEL_GRAPHICS_FB_H
#define MYOS_KERNEL_GRAPHICS_FB_H

#include <stdint.h>
#include <kernel/boot/limine.h>

uint32_t fb_pixel(struct limine_framebuffer *fb,
                  uint8_t red, uint8_t green, uint8_t blue);
void fb_fill_rect(struct limine_framebuffer *fb,
                  size_t x, size_t y, size_t width, size_t height,
                  uint32_t pixel);

#endif
