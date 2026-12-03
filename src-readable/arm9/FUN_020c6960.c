// FUN_020c6960 - readable. matched: src/arm9/FUN_020c6960.c
/* Step fixed-point fog/lighting preset interpolation toward target_preset, snapping at 1.0. */
#include "psz_upper_v7.h"

void FogCtrl_StepBlend(UpperFogController *ctrl)
{
    s32 tbl_idx;
    UpperFogPreset *cur_preset = &ctrl->current_preset;
    UpperFogPreset *dst_preset = &ctrl->target_preset;
    s32 next_t = ctrl->blend_t + ctrl->blend_step;
    if (next_t >= UPPER_FX_ONE) {
        FogPreset_Copy(cur_preset, dst_preset);
        ctrl->blending = 0;
        if (FogCtrl_FindTopActiveSlot(ctrl) == UPPER_FOG_SLOT_COUNT)
            ctrl->initialized = 0;
    } else {
        UpperFogPreset *src_preset = &ctrl->start_preset;
        s32 inv_t = UPPER_FX_ONE - next_t;
        cur_preset->depth_val = UPPER7_FX_LERP_S32(src_preset->depth_val, dst_preset->depth_val, inv_t, next_t);
        cur_preset->color_bytes[0] = (src_preset->color_bytes[0] * inv_t + dst_preset->color_bytes[0] * next_t) >> 12;
        cur_preset->color_bytes[1] = (src_preset->color_bytes[1] * inv_t + dst_preset->color_bytes[1] * next_t) >> 12;
        cur_preset->color_bytes[2] = (src_preset->color_bytes[2] * inv_t + dst_preset->color_bytes[2] * next_t) >> 12;
        cur_preset->color_bytes[3] = (src_preset->color_bytes[3] * inv_t + dst_preset->color_bytes[3] * next_t) >> 12;
        for (tbl_idx = 0; tbl_idx < UPPER_FOG_PALETTE_BYTES; tbl_idx++)
            cur_preset->table_bytes[tbl_idx] = (src_preset->table_bytes[tbl_idx] * inv_t + dst_preset->table_bytes[tbl_idx] * next_t) >> 12;
    }
    ctrl->blend_t = next_t;
}
