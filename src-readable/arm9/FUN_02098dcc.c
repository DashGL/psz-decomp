// FUN_02098dcc - readable. matched: src/arm9/FUN_02098dcc.c
/* Resolve the player actor for this ref and test one of the three status flag bits (0..2). */
#include <psz_net_ext.h>

s32 NpcActorRef_HasPlayerFlagBit(NpcActorRef *actor_ref, s32 bit_idx)
{
    if (bit_idx >= 0 && bit_idx < NPC_ACTOR_FLAG_BIT_COUNT) {
        NpcPartyActor *actor = NpcActorRef_GetPlayerActor(actor_ref);

        if (actor)
            return NET_EXT_FLAG_BIT(actor->status_flags, NET_EXT_BIT_MASK_U32(bit_idx));
    }
    return 0;
}
