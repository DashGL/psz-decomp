// FUN_02039108 - readable. matched: src/arm9/FUN_02039108.c
// Plays a blended bank animation unless motion loading is active, in which case flags pending idle reset.

#include <psz_player.h>

int PlayerActor_TryPlayBlendAnim(PlayerActor *actor, void *anim_arg, void *speed_arg, void *extra_arg) {
    if (!PlayerActor_IsInAnimLoadState(actor))
        return PlayerBase_PlayBlendAnim(actor, anim_arg, speed_arg, extra_arg, 0);
    actor->actor_flags |= PLAYER_FLAG_PENDING_IDLE;
    return 0;
}
