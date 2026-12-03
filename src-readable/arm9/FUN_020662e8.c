// FUN_020662e8 - readable. matched: src/arm9/FUN_020662e8.c
/* Increment and return the next unique sequential OSThread identifier. */
#include <psz_nitro_arm_v2.h>

u32 OSi_GetUnusedThreadId(void)
{
    u32 next_id = g_OSThreadInfo.max_seq_id + 1u;
    g_OSThreadInfo.max_seq_id = next_id;
    return next_id;
}
