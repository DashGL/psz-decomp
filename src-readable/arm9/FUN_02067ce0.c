// FUN_02067ce0 - readable. matched: src/arm9/FUN_02067ce0.c
/* Mark a hardware timer channel as reserved in the OS timer allocation bitmask. */
#include <psz_nitro_arm_v2.h>

void OSi_SetTimerReserved(s32 timer_id)
{
    g_OSTimerReservedMask |= (1 << timer_id);
}
