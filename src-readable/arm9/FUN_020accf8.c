// FUN_020accf8 - readable. matched: src/arm9/FUN_020accf8.c
/* Restore a player actor's facing yaw from its saved yaw when its movement mode is idle (0). */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void PlayerActor_RestoreFacingYaw(PlayerMoveActor *actor)
{
    if (!actor->get_move_mode())
        actor->facing_yaw = actor->saved_facing_yaw;
}

#ifdef __cplusplus
}
#endif
