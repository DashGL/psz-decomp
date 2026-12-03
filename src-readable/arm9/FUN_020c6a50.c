// FUN_020c6a50 - readable. matched: src/arm9/FUN_020c6a50.c
/* Activate a fog/lighting preset slot and begin a timed fixed-point blend if it has top priority. */
#include "psz_upper_v7.h"

void FogCtrl_ActivatePreset(UpperFogController *ctrl, s32 slot_idx, const UpperFogPreset *new_preset, s32 fade_sec)
{
    if (fade_sec < 0)
        fade_sec = 0;
    if (slot_idx >= 0 && slot_idx < UPPER_FOG_SLOT_COUNT) {
        FogPreset_Copy(&ctrl->slots[slot_idx].preset, new_preset);
        ctrl->slots[slot_idx].active = 1;
    }
    if (slot_idx <= FogCtrl_FindTopActiveSlot(ctrl)) {
        s32 step_rate;
        ctrl->blend_t = 0;
        if (fade_sec == 0)
            step_rate = UPPER_FX_ONE;
        else
            step_rate = FX_Div(UPPER_FX_ONE, fade_sec * UPPER_FOG_FPS_BASE);
        ctrl->blend_step = step_rate;
        ctrl->blending = 1;
        FogPreset_Copy(&ctrl->target_preset, new_preset);
        if (ctrl->initialized) {
            ctrl->current_preset.hdr_a = new_preset->hdr_a;
            ctrl->current_preset.hdr_b = new_preset->hdr_b;
        } else {
            FogPreset_Copy(&ctrl->current_preset, new_preset);
            MI_CpuFill8(ctrl->current_preset.table_bytes, 0, UPPER_FOG_PALETTE_BYTES);
            ctrl->initialized = 1;
        }
        FogPreset_Copy(&ctrl->start_preset, &ctrl->current_preset);
    }
}
