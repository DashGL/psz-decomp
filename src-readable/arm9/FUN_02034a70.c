// FUN_02034a70 - readable. matched: src/arm9/FUN_02034a70.c
/* Lazily initialize the fallback land record and return the indexed land record [0, 40) or fallback. */
#include <psz_stage_col.h>

void *LandTable_GetRecord(s32 slot_idx)
{
    if (!(g_LandFallbackInitFlags & 1)) {
        g_LandFallbackRecord._unk00 = 0;
        g_LandFallbackRecord.default_kind = -1;
        g_LandFallbackRecord.flags[0] = 0;
        g_LandFallbackRecord.flags[1] = 0;
        g_LandFallbackRecord.flags[2] = 0;
        g_LandFallbackInitFlags |= 1;
    }
    if (slot_idx < 0 || slot_idx >= LAND_TABLE_SLOT_COUNT)
        return &g_LandFallbackRecordAlias;
    {
        void *land_rec = g_LandRecordTable[slot_idx];
        if (!land_rec)
            land_rec = &g_LandFallbackRecordAlias;
        return land_rec;
    }
}
