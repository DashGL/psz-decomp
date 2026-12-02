// FUN_0209c3b8 - readable. matched: src/arm9/FUN_0209c3b8.c
/* Compute the flattened area stage index (stage * 3 + sub) using either an active override or live session state. */
#include <psz_net_ext.h>

extern StageAreaMgr *g_WorldAreaMgr;
extern s8 g_QuestSessionState[];

s32 AreaStage_ComputeSlotIndex(void)
{
    s32 stage_idx = 0;
    s32 sub_idx = 0;

    if (!AreaOverride_Read(&stage_idx, &sub_idx)) {
        s32 raw_stage;

        STAGE_AREA_LOAD_PRIMARY(g_WorldAreaMgr, raw_stage);
        stage_idx = SaveItem_FindTableIndex(raw_stage);
        if (stage_idx == -1)
            stage_idx = AREA_STAGE_FALLBACK_IDX;
        sub_idx = g_QuestSessionState[0xd];
    }
    return stage_idx * AREA_STAGE_STRIDE + sub_idx;
}
