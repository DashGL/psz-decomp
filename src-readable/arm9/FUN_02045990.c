// FUN_02045990 - readable. matched: src/arm9/FUN_02045990.c
// Copies a 4-byte ItemIdKey byte-by-byte and returns dst.

#include <psz_effect.h>

ItemIdKey *ItemIdKey_Copy(ItemIdKey *dst, const ItemIdKey *src) {
    dst->bytes[0] = src->bytes[0];
    dst->bytes[1] = src->bytes[1];
    dst->bytes[2] = src->bytes[2];
    dst->bytes[3] = src->bytes[3];
    return dst;
}
