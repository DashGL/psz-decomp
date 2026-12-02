// FUN_02031164 - readable. matched: src/arm9/FUN_02031164.c
/* Choose an allowed area layout preset from active slots, save flags, and zone preference. */
#include <psz_stage_v5.h>

s32 StageArea_SelectPresetV5(void *area_ctx, StagePresetListV5 *slot_list)
{
    u32 slot_count = slot_list->count;
    u32 active_mask = 0;
    u32 slot_idx = 0;
    s32 allowed[STAGE_PRESET_COUNT];
    s32 preset_idx;

    if (slot_count > STAGE_PRESET_MAX_SLOTS)
        slot_count = STAGE_PRESET_MAX_SLOTS;
    for (slot_idx = 0; slot_idx < slot_count; slot_idx++) {
        if (slot_list->entries[slot_idx].active)
            active_mask |= 1u << slot_idx;
    }
    active_mask |= STAGE_PRESET_BIT_DEFAULT;

    for (preset_idx = 0; preset_idx < STAGE_PRESET_COUNT; preset_idx++) {
        u32 required = g_StagePresetMaskTableV5[preset_idx];
        if ((required & active_mask) == required)
            allowed[preset_idx] = 1;
        else
            allowed[preset_idx] = 0;
    }

    if (SaveCtx_HasSpecialFlagV5(g_StageSaveContextV5)
        && !SaveCtx_IsClearedV5(g_StageSaveContextV5)
        && allowed[STAGE_PRESET_SPECIAL])
        return STAGE_PRESET_SPECIAL;

    {
        StageAreaMgrV5 *area_mgr = g_StageAreaMgrV5;
        StageAreaZoneDescV5 *zone_desc = StageAreaMgr_FindZoneV5(area_mgr, area_mgr->area_id[2]);
        if (zone_desc) {
            s32 preferred = zone_desc->preferred_preset;
            s32 fallback_idx;
            if (preferred >= 0 && preferred < STAGE_PRESET_COUNT && allowed[preferred])
                return preferred;
            for (fallback_idx = 3; fallback_idx >= 0; fallback_idx--) {
                if (allowed[fallback_idx])
                    return fallback_idx;
            }
        }
    }
    return 0;
}
