#include "bitmap.h"

void bitmap_init(Bitmap *bitmap, uint64_t *buffer, size_t bit_count) {
    if (bitmap == NULL)
        return;
    bitmap->bits = buffer;
    bitmap->bit_count = bit_count;
}

void bitmap_set(Bitmap *bitmap, size_t index) {
    if (bitmap == NULL || bitmap->bits == NULL || index >= bitmap->bit_count)
        return;
    bitmap->bits[index / BITMAP_BITS_PER_WORD] |=
        1ULL << (index % BITMAP_BITS_PER_WORD);
}

void bitmap_clear(Bitmap *bitmap, size_t index) {
    if (bitmap == NULL || bitmap->bits == NULL || index >= bitmap->bit_count)
        return;
    bitmap->bits[index / BITMAP_BITS_PER_WORD] &=
        ~(1ULL << (index % BITMAP_BITS_PER_WORD));
}

bool bitmap_get(const Bitmap *bitmap, size_t index) {
    if (bitmap == NULL || bitmap->bits == NULL || index >= bitmap->bit_count)
        return false;
    return (bitmap->bits[index / BITMAP_BITS_PER_WORD] >>
            (index % BITMAP_BITS_PER_WORD)) & 1ULL;
}

size_t bitmap_find_free(const Bitmap *bitmap) {
    if (bitmap == NULL || bitmap->bits == NULL)
        return SIZE_MAX;
    for (size_t i = 0; i < bitmap->bit_count; i++) {
        if (!bitmap_get(bitmap, i))
            return i;
    }
    return SIZE_MAX;
}

void bitmap_set_all(Bitmap *bitmap) {
    if (bitmap == NULL || bitmap->bits == NULL)
        return;
    size_t count = (bitmap->bit_count + BITMAP_BITS_PER_WORD - 1) /
                   BITMAP_BITS_PER_WORD;
    for (size_t i = 0; i < count; i++)
        bitmap->bits[i] = UINT64_MAX;

    size_t remainder = bitmap->bit_count % BITMAP_BITS_PER_WORD;
    if (remainder != 0)
        bitmap->bits[count - 1] = (1ULL << remainder) - 1;
}

void bitmap_clear_all(Bitmap *bitmap) {
    if (bitmap == NULL || bitmap->bits == NULL)
        return;
    size_t count = (bitmap->bit_count + BITMAP_BITS_PER_WORD - 1) /
                   BITMAP_BITS_PER_WORD;
    for (size_t i = 0; i < count; i++)
        bitmap->bits[i] = 0;
}
