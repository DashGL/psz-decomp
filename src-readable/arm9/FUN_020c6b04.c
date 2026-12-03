// FUN_020c6b04 - readable. matched: src/arm9/FUN_020c6b04.c
/* Deactivate a fog/lighting preset slot and transition smoothly to the next highest active preset. */
#include "psz_upper_v7.h"

void FogCtrl_DeactivatePreset(UpperFogController *ctrl, s32 slot_idx, s32 fade_sec)
{
    s32 was_top;
    void *cur_preset;
    void *next_preset;
    if (fade_sec < 0)
        fade_sec = 0;
    if (slot_idx < 0 || slot_idx >= UPPER_FOG_SLOT_COUNT)
        return;
    if (!ctrl->slots[slot_idx].active)
        return;
    was_top = 0;
    if (slot_idx == FogCtrl_FindTopActiveSlot(ctrl))
        was_top = 1;
    ctrl->slots[slot_idx].active = 0;
    if (!was_top)
        return;
    cur_preset = FogCtrl_GetCurrentPreset(&ctrl->current_preset);
    if (!cur_preset)
        return;
    ctrl->blend_t = 0;
    ctrl->blend_step = UPPER7_SELECT(fade_sec == 0, UPPER_FX_ONE, FX_Div(UPPER_FX_ONE, fade_sec * UPPER_FOG_FPS_BASE));
    ctrl->blending = 1;
    FogPreset_Copy(&ctrl->start_preset, cur_preset);
    next_preset = FogCtrl_GetTopActivePreset(ctrl);
    if (next_preset)
        FogPreset_Copy(&ctrl->target_preset, next_preset);
    else {
        FogPreset_Copy(&ctrl->target_preset, &ctrl->start_preset);
        MI_CpuFill8(ctrl->target_preset.table_bytes, 0, UPPER_FOG_PALETTE_BYTES);
    }
    ctrl->current_preset.hdr_a = ctrl->target_preset.hdr_a;
    ctrl->current_preset.hdr_b = ctrl->target_preset.hdr_b;
    ctrl->initialized = 1;
}
