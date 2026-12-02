// FUN_0204fe08 - readable. matched: src/arm9/FUN_0204fe08.c
/* Advance a delayed combat hit-trigger collider: register when timer expires, scan once, then remove. */
#include <psz_stage_v5.h>

s32 AuraFxColTrigger_TickV5(AuraFxColTriggerV5 *trigger)
{
    FxDesc3WordsV5 defs_a;
    FxDesc3WordsV5 defs_b;
    u32 col_cfg[3];

    trigger->delay_frames -= 1;
    if (trigger->finished)
        return 1;
    if (trigger->spawned) {
        trigger->hit_handle = trigger->col_handle;
        FxTrigger_OnHitScanV5(&trigger->owner_id);
        trigger->finished = 1;
        ColMgr_UnregisterShapeV5(BoneMgr_GetInstanceV5(), trigger->col_handle);
        trigger->col_handle = STAGE_V5_HANDLE_NONE;
    } else if (trigger->delay_frames <= 0) {
        u32 key_words[2];
        defs_a = g_FxTriggerColDefsAV5;
        defs_b = g_FxTriggerColDefsBV5;
        if (ActorId_IsEnemyV5(trigger->owner_id))
            FxTrigger_CopyColDefsV5(col_cfg, &defs_b);
        else
            FxTrigger_CopyColDefsV5(col_cfg, &defs_a);
        STAGE_V5_ZERO_BYTES(key_words, COL_BOX_CONFIG_SIZE);
        key_words[1] = trigger->owner_id;
        trigger->col_handle = ColMgr_RegisterShapeV5(BoneMgr_GetInstanceV5(), trigger->col_shape, 1, col_cfg, key_words);
        ColMgr_SetModeV5(BoneMgr_GetInstanceV5(), trigger->col_handle, 0);
        trigger->spawned = 1;
    }
    return 0;
}
