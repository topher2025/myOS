#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <kernel/boot/limine.h>
#include <kernel/lib/mem/mem.h>
#include <kernel/graphics/fb.h>
#include <kernel/graphics/font.h>
#include <kernel/mm/pmm.h>

// Halt and catch fire function.
static void hcf(void) {
    for (;;) {
        asm ("hlt");
    }
}
// Print a nice pattern to a framebuffer as an example.
static void fb_pattern(struct limine_framebuffer *fb) {
    volatile uint32_t *fb_ptr = fb->address;
    for (size_t y = 0; y < fb->height; y++) {
        for (size_t x = 0; x < fb->width; x++) {
            uint8_t nX = x * 255 / fb->width;
            uint8_t nY = y * 255 / fb->height;
            fb_ptr[y * (fb->pitch / 4) + x] = fb_pixel(fb, 0, nY, nX);
        }
    }
}

// The following will be our kernel's entry point.
// If renaming kmain() to something else, make sure to change the
// linker script accordingly.
void kmain(void) {
    // Ensure the bootloader actually understands our base revision (see spec).
    if (LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision) == false) {
        hcf();
    }

    // Ensure we got a framebuffer.
    if (framebuffer_request.response == NULL
     || framebuffer_request.response->framebuffer_count < 1) {
        hcf();
    }

    if (memmap_request.response == NULL)
        hcf();

    pmm_init(memmap_request.response);

    // Print the pattern to every framebuffer.
    for (uint64_t i = 0; i < framebuffer_request.response->framebuffer_count; i++) {
        struct limine_framebuffer *framebuffer = framebuffer_request.response->framebuffers[i];

        // Ensure the framebuffer has 32-bit RGB pixels, the only kind we handle.
        if (framebuffer->memory_model != LIMINE_FRAMEBUFFER_RGB || framebuffer->bpp != 32) {
            hcf();
        }

        uint32_t foreground = fb_pixel(framebuffer, 255, 255, 255);
        uint32_t background = fb_pixel(framebuffer, 12, 22, 38);
        font_draw_string(framebuffer, 24, 24, foreground, background,
                         "myOS", 4);
        font_draw_string(framebuffer, 24, 24, foreground, background, "Kernel loaded", 4);
    }

    // We're done, just hang...
    hcf();
}
