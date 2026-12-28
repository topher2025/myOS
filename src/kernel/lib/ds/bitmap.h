#ifndef MYOS_KERNEL_LIB_DS_BITMAP_H
#define MYOS_KERNEL_LIB_DS_BITMAP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define BITMAP_BITS_PER_WORD 64

typedef struct {
    uint64_t *bits;
    size_t bit_count;
} Bitmap;

void bitmap_init(Bitmap *bitmap, uint64_t *buffer, size_t bit_count);
void bitmap_set(Bitmap *bitmap, size_t index);
void bitmap_clear(Bitmap *bitmap, size_t index);
bool bitmap_get(const Bitmap *bitmap, size_t index);
size_t bitmap_find_free(const Bitmap *bitmap);
void bitmap_set_all(Bitmap *bitmap);
void bitmap_clear_all(Bitmap *bitmap);

#endif
