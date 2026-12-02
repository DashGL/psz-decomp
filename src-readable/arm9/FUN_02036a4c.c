// FUN_02036a4c - readable. matched: src/arm9/FUN_02036a4c.c
/* Set a hide mask bit on a stage actor, hiding all models on the 0-to-nonzero transition. */
#include <psz_stage_v2.h>

void StageActor_SetHideBit(StageActorV2 *actor, u32 bit_shift)
{
    u32 bit_mask;
    if (!actor->hide_mask) {
        s32 model_idx;
        for (model_idx = 0; model_idx < actor->model_count; model_idx++)
            ModelCtrl_SetHidden(actor->models[model_idx].model_ctrl, 0);
    }
    bit_mask = 1u << bit_shift;
    actor->hide_mask |= bit_mask;
}
