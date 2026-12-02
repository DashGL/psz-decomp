// FUN_02098df8 - readable. matched: src/arm9/FUN_02098df8.c
/* Initialize an NpcActorRef with the given party slot index and clear its reserved word. */
#include <psz_net_ext.h>

NpcActorRef *NpcActorRef_Init(NpcActorRef *actor_ref, s32 actor_slot)
{
    actor_ref->actor_slot = actor_slot;
    actor_ref->reserved_tag = 0;
    return actor_ref;
}
