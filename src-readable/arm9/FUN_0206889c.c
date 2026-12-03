// FUN_0206889c - readable. matched: src/arm9/FUN_0206889c.c
/* Return nonzero if the specified processor has registered a PXI receive callback for fifotag. */
#include <psz_nitro_arm_v2.h>

s32 PXI_IsCallbackReady(s32 fifotag, s32 proc)
{
    PXISharedWork *shared_work = PXI_SHARED_CALLBACK_READY;
    return NITRO_BOOL(shared_work->callback_ready_bits[proc] & (1 << fifotag));
}
