// FUN_02048458 - readable. matched: src/arm9/FUN_02048458.c
/* Scale and activate a beam-group's primary and secondary aura nodes, playing a 3D sound when enabled. */
#include <psz_stage_v5.h>

void AuraFxBeamGroup_ActivateV5(AuraFxBeamGroupV5 *group)
{
    VecFx32 sfx_pos;
    u32 area_rec[5];
    VecFx32 scale_vec;
    s32 area_mode = STAGE_V5_HANDLE_NONE;
    s32 scale_amt = FX32_ONE;
    s32 slot_idx;

    StageAreaMgr_GetRecordV5(area_rec, g_StageAreaMgrV5);
    if (StageMapRecord_GetAreaModeV5(area_rec, &area_mode) && area_mode == 2)
        scale_amt *= 2;
    scale_vec.x = scale_amt;
    scale_vec.y = scale_amt;
    scale_vec.z = scale_amt;
    AuraFxBeamGroup_SetScaleV5(group, &scale_vec);

    for (slot_idx = 0; slot_idx < FX_V5_BEAM_SUB_SLOTS; slot_idx++) {
        if (group->primary[slot_idx]) {
            group->primary[slot_idx]->sub_mode = group->active_mode;
            AuraFxBeam_ResetV5(group->primary[slot_idx]);
            if (group->active_mode && slot_idx > 1)
                group->primary[slot_idx]->flags |= FX_V5_FLAG_HIDDEN;
        }
        if (group->secondary[slot_idx]) {
            group->secondary[slot_idx]->sub_mode = group->active_mode;
            AuraFxBeam_ResetV5(group->secondary[slot_idx]);
            if (group->active_mode && slot_idx > 1)
                group->secondary[slot_idx]->flags |= FX_V5_FLAG_HIDDEN;
        }
    }
    if (!group->active_mode && g_StageLocalPlayerV5) {
        sfx_pos.x = 0;
        sfx_pos.y = 0;
        sfx_pos.z = 0;
        if (group->primary[0])
            sfx_pos = group->primary[0]->pos;
        FxAudio_Play3DV5(0, 7, &sfx_pos, STAGE_V5_HANDLE_NONE);
    }
}
