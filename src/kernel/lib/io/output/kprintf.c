#include "kprintf.h"

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <kernel/boot/limine.h>
#include <kernel/graphics/fb.h>
#include <kernel/graphics/font.h>

static struct limine_framebuffer *console_fb;
static uint32_t console_foreground;
static uint32_t console_background;
static size_t console_x;
static size_t console_y;

static void console_scroll(void) {
    if (console_fb == NULL)
        return;

    if (console_fb->height > 8) {
        size_t rows = console_fb->height - 8;
        size_t row_words = console_fb->pitch / 4;
        uint32_t *pixels = console_fb->address;
        for (size_t y = 0; y < rows; y++) {
            for (size_t x = 0; x < row_words; x++)
                pixels[y * row_words + x] =
                    pixels[(y + 8) * row_words + x];
        }
        fb_fill_rect(console_fb, 0, console_fb->height - 8,
                     console_fb->width, 8, console_background);
        console_y = console_fb->height - 8;
    } else {
        fb_fill_rect(console_fb, 0, 0, console_fb->width,
                     console_fb->height, console_background);
        console_y = 0;
    }
}

static void console_init(void) {
    if (console_fb != NULL)
        return;
    if (framebuffer_request.response == NULL ||
        framebuffer_request.response->framebuffer_count < 1)
        return;

    console_fb = framebuffer_request.response->framebuffers[0];
    console_foreground = fb_pixel(console_fb, 255, 255, 255);
    console_background = fb_pixel(console_fb, 12, 22, 38);
    console_x = 0;
    console_y = 0;
}

static void console_putc(char character) {
    console_init();
    if (console_fb == NULL)
        return;

    if (character == '\n' || character == '\v') {
        console_x = 0;
        console_y += 8;
    } else if (character == '\f') {
        fb_fill_rect(console_fb, 0, 0, console_fb->width,
                     console_fb->height, console_background);
        console_x = 0;
        console_y = 0;
        return;
    } else if (character == '\b') {
        if (console_x >= 6)
            console_x -= 6;
        fb_fill_rect(console_fb, console_x, console_y, 6, 7,
                     console_background);
        return;
    } else if (character == '\r') {
        console_x = 0;
        return;
    } else if (character == '\t') {
        size_t spaces = 4 - ((console_x / 6) % 4);
        for (size_t i = 0; i < spaces; i++)
            console_putc(' ');
        return;
    } else {
        if (console_x + 5 >= console_fb->width) {
            console_x = 0;
            console_y += 8;
        }
        if (console_y + 7 >= console_fb->height)
            console_scroll();

        fb_fill_rect(console_fb, console_x, console_y, 6, 7,
                     console_background);
        font_draw_char(console_fb, console_x, console_y,
                       console_foreground, console_background,
                       character, 1);
        console_x += 6;
    }

    if (console_y + 7 >= console_fb->height)
        console_scroll();
}

static int emit_string(const char *text) {
    int count = 0;
    if (text == NULL)
        text = "(null)";
    for (; *text != '\0'; text++) {
        console_putc(*text);
        count++;
    }
    return count;
}

static int emit_number(uint64_t value, unsigned base, bool uppercase) {
    char buffer[32];
    char digits_lower[] = "0123456789abcdef";
    char digits_upper[] = "0123456789ABCDEF";
    char *digits = uppercase ? digits_upper : digits_lower;
    size_t length = 0;
    int count = 0;

    do {
        buffer[length++] = digits[value % base];
        value /= base;
    } while (value != 0);

    while (length != 0) {
        console_putc(buffer[--length]);
        count++;
    }
    return count;
}

int kprintf(const char *format, ...) {
    if (format == NULL)
        return 0;

    va_list args;
    va_start(args, format);
    int count = 0;

    for (; *format != '\0'; format++) {
        if (*format != '%') {
            console_putc(*format);
            count++;
            continue;
        }

        format++;
        if (*format == '\0')
            break;

        switch (*format) {
        case '%':
            console_putc('%');
            count++;
            break;
        case 'c': {
            char character = (char)va_arg(args, int);
            console_putc(character);
            count++;
            break;
        }
        case 's':
            {
                const char *text = va_arg(args, const char *);
                count += emit_string(text);
            }
            break;
        case 'd':
        case 'i': {
            int64_t value = va_arg(args, int);
            if (value < 0) {
                uint64_t magnitude = (uint64_t)(-value);
                count += 1;
                console_putc('-');
                count += emit_number(magnitude, 10, false);
            } else {
                count += emit_number((uint64_t)value, 10, false);
            }
            break;
        }
        case 'u':
            count += emit_number(va_arg(args, unsigned int), 10, false);
            break;
        case 'x':
            count += emit_number(va_arg(args, unsigned int), 16, false);
            break;
        case 'X':
            count += emit_number(va_arg(args, unsigned int), 16, true);
            break;
        case 'p':
            console_putc('0');
            console_putc('x');
            count += 2;
            {
                void *pointer = va_arg(args, void *);
                count += emit_number((uintptr_t)pointer, 16, false);
            }
            break;
        default:
            console_putc('%');
            console_putc(*format);
            count += 2;
            break;
        }
    }

    va_end(args);
    return count;
}
