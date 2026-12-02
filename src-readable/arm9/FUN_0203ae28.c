// FUN_0203ae28 - readable. matched: src/arm9/FUN_0203ae28.c
/* Return 1 when neither action-lock nor cast-block flags are set and the player is active. */
#include <psz_stage_ext.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 PlayerActor_CanStartAction(PlayerActorExt *actor)
{
    u32 actor_flags = actor->flags;
    s32 action_locked = STAGE_EXT_BOOL(actor_flags & PLAYER_FLAG_ACTION_LOCK);
    if (!action_locked) {
        s32 cast_blocked = STAGE_EXT_BOOL(actor_flags & PLAYER_FLAG_CAST_BLOCK);
        if (!cast_blocked && StageExt_PlayerIsActiveState(actor))
            return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
