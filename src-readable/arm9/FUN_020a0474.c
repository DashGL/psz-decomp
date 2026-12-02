// FUN_020a0474 - readable. matched: src/arm9/FUN_020a0474.c
/* Update an active stage beacon's camera-facing yaw, bobbing position, and one-shot activation chime. */
#include <psz_ui_v5.h>

void StageBeaconObj_Update(StageBeaconObj *beacon)
{
    StageCameraMgr *cam_mgr;
    StageCameraEntry *cam_entry;
    VecFx32 cur_pos;

    StageBeaconFx_Update(beacon->effect_sub);
    if (beacon->state_flags & STAGE_BEACON_FLAG_ACTIVE) {
        cam_mgr = g_StageCameraMgr;
        if (cam_mgr) {
            cam_entry = cam_mgr->entries[cam_mgr->active_idx];
            if (cam_entry)
                StageObj_SetYaw(beacon, cam_entry->yaw);
        }
        cur_pos = beacon->base_pos;
        beacon->bob_phase += STAGE_FLOAT_BOB_STEP;
        cur_pos.y += UI_FX32_MUL_ROUND(g_SinCosTableRef[2 * (beacon->bob_phase >> STAGE_FLOAT_BOB_ANGLE_SHIFT)], STAGE_FLOAT_BOB_AMP_FX);
        StageObj_SetPos(beacon, &cur_pos);
        if (!(beacon->state_flags & STAGE_BEACON_FLAG_SFX_PLAYED) &&
            UI_ENUM_BIT(beacon->beacon_flags, STAGE_TRIGGER_BIT_OPEN) &&
            StageAudio_CheckChannel(g_StageAudioCtrlRef, STAGE_BEACON_AUDIO_GROUP, STAGE_BEACON_AUDIO_LEVEL)) {
            Sound_PlaySfx(STAGE_BEACON_SFX_BANK, STAGE_BEACON_SFX_ID, 0, 0, STAGE_BEACON_SFX_PAN_NONE);
            beacon->state_flags |= STAGE_BEACON_FLAG_SFX_PLAYED;
        }
    }
    StageObj_UpdateBase(beacon);
}
