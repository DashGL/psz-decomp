// FUN_020df018 - readable. matched: src/arm9/FUN_020df018.c
/* Grow a DwcHttpBuffer by delta bytes, preserving its data and adjusting cursor/end pointers. */
#include "psz_upper_v8.h"

s32 DwcHttp_GrowBuffer(DwcHttpWork *http, DwcHttpBuffer *buf, s32 delta)
{
    char *(*alloc_fn)(const char *, s32) = http->alloc_fn;
    void (*free_fn)(const char *, void *, s32) = http->free_fn;
    char *new_base;
    if (delta <= 0)
        return 0;
    new_base = alloc_fn(g_DwcHttpAllocNewPtrTag, buf->size + delta);
    if (!new_base)
        return 0;
    Upper8_MiCpuCopy8(buf->base, new_base, buf->size);
    free_fn(g_DwcHttpFreeBufTag, buf->base, 0);
    if (!new_base)
        return 0;
    buf->cursor += new_base - buf->base;
    buf->size += delta;
    buf->base = new_base;
    buf->end = new_base + buf->size;
    return 1;
}
