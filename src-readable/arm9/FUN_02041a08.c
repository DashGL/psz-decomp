// FUN_02041a08 - readable. matched: src/arm9/FUN_02041a08.c
// Copies a 5-word (20-byte) AreaKey descriptor.

#include <psz_scene.h>

void AreaKey_Copy(AreaKey *dst, const AreaKey *src) {
    dst->fields[0] = src->fields[0];
    dst->fields[1] = src->fields[1];
    dst->fields[2] = src->fields[2];
    dst->fields[3] = src->fields[3];
    dst->fields[4] = src->fields[4];
}
