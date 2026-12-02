// FUN_0203bf20 - readable. matched: src/arm9/FUN_0203bf20.c
/* Write a network animation slot value [0..15] into slot [0..10] of the player actor. */
#include <psz_stage_ext.h>

s32 PlayerActor_SetNetAnimSlot(PlayerActorExt *actor, s32 slot_idx, u32 anim_val)
{
    if (slot_idx >= 0 && slot_idx <= PLAYER_NET_ANIM_SLOT_MAX && anim_val <= PLAYER_NET_ANIM_VAL_MAX) {
        actor->net_anim_slots[slot_idx] = anim_val;
        return 1;
    }
    return 0;
}
