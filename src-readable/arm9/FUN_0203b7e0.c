// FUN_0203b7e0 - readable. matched: src/arm9/FUN_0203b7e0.c
/* Compute the combined technique slot ID from the player's tech index and tech group bits. */
#include <psz_stage_ext.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 PlayerActor_GetTechSlotId(PlayerActorExt *actor)
{
    s32 tech_idx = actor->tech_index;
    if (tech_idx) {
        s32 in_range = STAGE_EXT_BOOL(tech_idx >= 0 && tech_idx < PLAYER_TECH_GROUP_SIZE);
        if (in_range) {
            s32 group_idx = (actor->tech_group_word & PLAYER_TECH_MASK) - 1;
            if (group_idx >= 0 && group_idx < PLAYER_TECH_GROUP_MAX) {
                s32 base_slot = group_idx * PLAYER_TECH_GROUP_SIZE;
                return base_slot + tech_idx;
            }
            return tech_idx;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
