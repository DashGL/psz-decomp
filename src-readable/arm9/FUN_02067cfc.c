// FUN_02067cfc - readable. matched: src/arm9/FUN_02067cfc.c
/* Release a hardware timer channel reservation in the OS timer allocation bitmask. */
#include <psz_nitro_arm_v2.h>

void OSi_UnsetTimerReserved(s32 timer_id)
{
    g_OSTimerReservedMask &= ~(1 << timer_id);
}
