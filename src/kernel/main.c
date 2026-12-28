#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <kernel/boot/limine.h>
#include <kernel/lib/mem/mem.h>
#include "kernel/lib/io/output/kprintf.h"
#include <kernel/graphics/fb.h>
#include <kernel/graphics/font.h>
//#include <kernel/mm/pmm.h>

// Halt and catch fire function.
static void hcf(void) {
    for (;;) {
        asm ("hlt");
    }
}


// The following will be our kernel's entry point.
// If renaming kmain() to something else, make sure to change the
// linker script accordingly.
void kmain(void) {
    kprintf("Starting Kernel\n");
    // Ensure the bootloader actually understands our base revision (see spec).
    if (LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision) == false) {
        hcf();
    }

    // Ensure we got a framebuffer.
    kprintf("Loading framebuffer...");
    if (framebuffer_request.response == NULL
     || framebuffer_request.response->framebuffer_count < 1) {
        kprintf("No framebuffer. Exiting.\n");
        hcf();
    }
    kprintf("Done.\n");

    // Ensure we got a memmap.
    kprintf("Loading memmap...");
    if (memmap_request.response == NULL) {
        kprintf("No memmap provided. Exiting...\n");
        hcf();
    }
    kprintf("Done.\n");




    // We're done, just hang...
    hcf();
}
