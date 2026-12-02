// FUN_0203cfe0 - readable. matched: src/arm9/FUN_0203cfe0.c
/* Return 1 when LocalPlayer can accept a new action (unlocked, state < 9, slot != 1). */
#include <psz_player.h>

int LocalPlayer_CanAcceptAction(PlayerActor *actor)
{
    u32 local_flags = actor->local_flags;

    if (!(local_flags & PLAYER_LOCAL_FLAG_CAM_LOCK) &&
        !(local_flags & PLAYER_LOCAL_FLAG_MENU) &&
        actor->state < PLAYER_STATE_CAN_ACT_MAX &&
        actor->vtable->get_action_slot(actor) != 1)
        return 1;
    return 0;
}
