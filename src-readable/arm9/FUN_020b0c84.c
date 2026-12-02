// FUN_020b0c84 - readable. matched: src/arm9/FUN_020b0c84.c
/* Insert a unique tag identifier into the first empty slot of the actor's 8-slot tag table. */
#include <psz_ui_v3.h>

s32 StageModelActor_AddTagId(StageModelActor *actor, s32 tag_id)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < STAGE_MODEL_TAG_COUNT; slot_idx++)
        if (actor->tag_ids[slot_idx] == tag_id)
            return 0;
    for (slot_idx = 0; slot_idx < STAGE_MODEL_TAG_COUNT; slot_idx++) {
        if (actor->tag_ids[slot_idx] == STAGE_MODEL_TAG_EMPTY) {
            actor->tag_ids[slot_idx] = tag_id;
            return 1;
        }
    }
    return 0;
}
