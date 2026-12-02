// FUN_02035900 - readable. matched: src/arm9/FUN_02035900.c
/* Reset an animation slot on an actor's model record and restore default anim state. */
#include <psz_stage_v2.h>

void StageActor_ResetModelAnim(StageActorV2 *actor, s32 model_idx, s32 slot_idx)
{
    StageModelRecord *rec = &actor->models[model_idx];
    ModelCtrl_ResetAnimSlot(rec->model_ctrl, slot_idx);
    STAGE_MODEL_RESET_ANIM_SLOT(rec, slot_idx);
}
