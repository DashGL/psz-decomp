// FUN_02039200 - readable. matched: src/arm9/FUN_02039200.c
/* Resolve a PlayerActor owner from its +0xf0 subobject when input-locked and visible. */
#include <psz_player.h>

#ifdef __cplusplus
extern "C" {
#endif

void *PlayerActorSub_ResolveOwner(PlayerActorSub *sub)
{
    if (sub) {
        int locked = PlayerActorSub_HasFlag(sub, PLAYER_FLAG_LOCK_INPUT);
        if (locked) {
            PlayerActorDerived *actor = PlayerActorSub_ToOwner(sub);
            if (!PlayerActor_IsSubHidden(actor))
                return actor;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
