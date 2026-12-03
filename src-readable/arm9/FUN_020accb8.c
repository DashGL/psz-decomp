// FUN_020accb8 - readable. matched: src/arm9/FUN_020accb8.c
/* Set player movement yaw from directional input and start either dash (mode 1) or normal walk movement. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void PlayerActor_StartMoveOrDash(PlayerMoveActor *actor, s32 input_dir, s32 dash_arg)
{
    actor->move_yaw = PlayerActor_ComputeInputYaw(actor, input_dir);
    actor->target_yaw = actor->move_yaw;
    if (actor->get_move_mode() == 1)
        PlayerActor_BeginDash(actor, actor, dash_arg);
    else
        NpcActor_BeginMove(actor);
}

#ifdef __cplusplus
}
#endif
