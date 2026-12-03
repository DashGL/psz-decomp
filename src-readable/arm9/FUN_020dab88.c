// FUN_020dab88 - readable. matched: src/arm9/FUN_020dab88.c
/* Clear a DWC AC sub-buffer allocation bit, invoke the free callback, and null work slot. */
#include "psz_upper_v5.h"

void DwcAc_FreeSubBuffer(u32 mask, void *allocation, u32 size)
{
    DwcAcWork *ac_work = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_WORK);
    if (ac_work && (ac_work->alloc_mask & mask)) {
        ac_work->alloc_mask &= ~mask;
        ac_work->free_fn(mask, allocation, size);
        if (mask == DWC_AC_SUBBUF_WORK)
            g_DwcAcSubBuffers[3] = 0;
    }
}
