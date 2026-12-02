// FUN_02099d8c - readable. matched: src/arm9/FUN_02099d8c.c
/* Return a pointer to preset 3-word vector 0..2, or the global zero vector if out of bounds. */
#include <psz_net_ext.h>

extern NpcTargetVec3 g_NpcZeroVec3[];
extern NpcTargetVec3 g_NpcPresetVecTable[];

NpcTargetVec3 *NpcDataMgr_GetPresetVec(NpcDataMgr *mgr, s32 preset_idx)
{
    if (preset_idx >= 0 && preset_idx < NPC_DATA_PRESET_COUNT)
        return &g_NpcPresetVecTable[preset_idx];
    return g_NpcZeroVec3;
}
