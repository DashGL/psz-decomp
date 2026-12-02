// FUN_020358e8 - readable. matched: src/arm9/FUN_020358e8.c
/* Forward slot data to the model controller of an actor's indexed model record. */
#include <psz_stage_v2.h>

void StageActor_SetModelSlot(StageActorV2 *actor, u32 model_idx, s32 slot_idx, void *data)
{
    StageModelRecord *records = actor->models;
    ModelCtrl_SetSlotData(records[model_idx].model_ctrl, slot_idx, data);
}
