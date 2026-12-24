#ifndef MYOS_KERNEL_GRAPHICS_FONT_H
#define MYOS_KERNEL_GRAPHICS_FONT_H

#include <stddef.h>
#include <stdint.h>
#include <kernel/boot/limine.h>

#define FONT_WIDTH 5
#define FONT_HEIGHT 7

void font_draw_char(struct limine_framebuffer *fb,
                    size_t x, size_t y, uint32_t foreground,
                    uint32_t background, char character, size_t scale);
void font_draw_string(struct limine_framebuffer *fb,
                      size_t x, size_t y, uint32_t foreground,
                      uint32_t background, const char *text, size_t scale);

#endif
