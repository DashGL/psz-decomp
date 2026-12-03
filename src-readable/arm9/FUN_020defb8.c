// FUN_020defb8 - readable. matched: src/arm9/FUN_020defb8.c
/* Allocate a DWC HTTP buffer via the work block's allocator and initialize its bounds. */
#include "psz_upper_v5.h"

s32 DwcHttp_AllocBuffer(DwcHttpWork *http, DwcHttpBuffer *buf, u32 size)
{
    void *(*alloc_cb)(const char *, u32) = http->alloc_fn;
    if (!size)
        return 0;
    buf->base = alloc_cb(g_DwcHttpAllocBufTag, size);
    if (!buf->base)
        return 0;
    buf->cursor = buf->base;
    buf->size = size;
    buf->end = buf->base + size;
    return 1;
}
