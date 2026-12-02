// FUN_0203d27c - readable. matched: src/arm9/FUN_0203d27c.c
/* Return 1 when LocalPlayer is unlocked and vtable slot 39 permits interaction. */
#include <psz_player.h>

int LocalPlayer_CanInteract(PlayerActor *actor)
{
    u32 local_flags = actor->local_flags;

    if (!(local_flags & PLAYER_LOCAL_FLAG_CAM_LOCK) &&
        !(local_flags & PLAYER_LOCAL_FLAG_MENU) &&
        actor->vtable->can_interact(actor))
        return 1;
    return 0;
}
