// FUN_0204b49c - readable. matched: src/arm9/FUN_0204b49c.c
/* Apply an animation frame to every occupied animation slot on an aura node's model. */
#include <psz_stage_v3.h>

void AuraFxBase_SetAllAnimFrames(AuraFxBaseV3 *node, u32 frame)
{
    void *model = node->model_obj;
    if (model) {
        s32 slot_idx;
        for (slot_idx = 0; slot_idx < AURA_FX_ANIM_SLOT_COUNT; slot_idx++) {
            if (node->anim_slot_ids[slot_idx] != AURA_FX_ANIM_SLOT_EMPTY) {
                void *anim_slot = Model3D_GetAnimSlotV3(model, slot_idx);
                if (anim_slot)
                    AnimSlotCtrl_SetFrameV3(anim_slot, frame);
            }
        }
    }
}
