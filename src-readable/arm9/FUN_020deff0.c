// FUN_020deff0 - readable. matched: src/arm9/FUN_020deff0.c
/* Invoke the DWC HTTP allocator's free callback if a buffer slot is allocated, then zero the slot. */
#include "psz_upper_v3.h"

void DwcHttp_FreeBuffer(DwcHttpContext *ctx, s32 *buf_slot)
{
    DwcHttpFreeFn free_cb = ctx->free_fn;
    if (*buf_slot)
        free_cb(g_DwcHttpFreeTag, *buf_slot, 0);
    Upper_MiCpuFill8(buf_slot, 0, DWC_HTTP_BUF_SLOT_SIZE);
}
