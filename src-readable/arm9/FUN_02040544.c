// FUN_02040544 - readable. matched: src/arm9/FUN_02040544.c
/* Read an indexed spawn slot (masked to 0..3) into out_pos and out_yaw if active. */
#include <psz_stage_v2.h>

s32 StageSpawnTrack_GetSlot(StageSpawnTrack *track, VecFx32 *out_pos, u16 *out_yaw, u32 slot_idx)
{
    StageSpawnNode *node = &track->slots[slot_idx & STAGE_SPAWN_SLOT_MASK];
    if (!node->active)
        return 0;
    *out_pos = node->pos;
    *out_yaw = node->yaw;
    return 1;
}
