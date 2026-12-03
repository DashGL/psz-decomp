// FUN_020dab60 - readable. matched: src/arm9/FUN_020dab60.c
/* Mark a DWC AC sub-buffer bit as allocated and invoke the registered allocator callback. */
#include "psz_upper_v5.h"

u32 DwcAc_AllocSubBuffer(u32 mask, void *alloc_ctx)
{
    DwcAcWork *ac_work = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_WORK);
    if (!(ac_work->alloc_mask & mask)) {
        ac_work->alloc_mask |= mask;
        return ac_work->alloc_fn(mask, alloc_ctx);
    }
    return 0;
}
