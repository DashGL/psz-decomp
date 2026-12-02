// FUN_02036a88 - readable. matched: src/arm9/FUN_02036a88.c
/* Clear a hide mask bit on a stage actor, revealing all models when the mask hits zero. */
#include <psz_stage_v2.h>

void StageActor_ClearHideBit(StageActorV2 *actor, u32 bit_shift)
{
    u32 bit_mask = 1u << bit_shift;
    if (actor->hide_mask == bit_mask) {
        s32 model_idx;
        for (model_idx = 0; model_idx < actor->model_count; model_idx++)
            ModelCtrl_SetVisible(actor->models[model_idx].model_ctrl, 0);
    }
    actor->hide_mask &= ~bit_mask;
}
