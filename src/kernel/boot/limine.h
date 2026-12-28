#ifndef MYOS_KERNEL_BOOT_LIMINE_H
#define MYOS_KERNEL_BOOT_LIMINE_H

#include <stdint.h>
#include <limine.h>

extern volatile uint64_t limine_base_revision[];
extern volatile struct limine_framebuffer_request framebuffer_request;
extern volatile struct limine_memmap_request memmap_request;

#endif
