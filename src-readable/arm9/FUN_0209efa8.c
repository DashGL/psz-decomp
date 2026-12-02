// FUN_0209efa8 - readable. matched: src/arm9/FUN_0209efa8.c
/* Resolve a world-FX slot key to its flat rank-table offset using the field chat trigger rank. */
#include <psz_ui_v3.h>

s32 WorldFxSlotMgr_CalcRankOffset(WorldFxSlotMgr *mgr, const WorldFxSlotKey *key)
{
    s32 group_rank = FieldChatMgr_GetTriggerRank(FieldChatMgr_GetInstance(), key->group_id);

    return (key->slot_index - 1) + group_rank * WORLD_FX_RANK_ROW_STRIDE;
}
