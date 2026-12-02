// FUN_02033644 - readable. matched: src/arm9/FUN_02033644.c
/* Add delta to the global stage counter word and return its low byte. */
#include <psz_stage_col.h>

u32 StageGlobal_AddCounterByte(u32 delta)
{
    u32 updated = g_StageGlobalCounter.counter + delta;
    g_StageGlobalCounter.counter = updated;
    return STAGE_LOW_BYTE(updated);
}
