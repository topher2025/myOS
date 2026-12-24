

#include <stddef.h>
#include <stdint.h>
#include "fb.h"

// Scale an 8-bit colour channel value to the size the framebuffer gives the
// channel and move it into place within a pixel.
static uint32_t fb_channel(uint8_t value, uint8_t mask_size, uint8_t mask_shift) {
    uint64_t max = ((uint64_t)1 << mask_size) - 1;
    return (uint32_t)((value * max / 255) << mask_shift);
}

// Build a pixel from 8-bit red, green and blue values following the channel
// layout of the framebuffer.
uint32_t fb_pixel(struct limine_framebuffer *fb, uint8_t red, uint8_t green, uint8_t blue) {
    return fb_channel(red, fb->red_mask_size, fb->red_mask_shift)
         | fb_channel(green, fb->green_mask_size, fb->green_mask_shift)
         | fb_channel(blue, fb->blue_mask_size, fb->blue_mask_shift);
}

void fb_fill_rect(struct limine_framebuffer *fb,
                  size_t x, size_t y, size_t width, size_t height,
                  uint32_t pixel) {
    if (x >= fb->width || y >= fb->height) {
        return;
    }

    if (width > fb->width - x) {
        width = fb->width - x;
    }
    if (height > fb->height - y) {
        height = fb->height - y;
    }

    volatile uint32_t *pixels = fb->address;
    size_t pitch_pixels = fb->pitch / 4;
    for (size_t row = y; row < y + height; row++) {
        for (size_t column = x; column < x + width; column++) {
            pixels[row * pitch_pixels + column] = pixel;
        }
    }
}
