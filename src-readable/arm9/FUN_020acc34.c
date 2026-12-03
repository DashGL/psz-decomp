// FUN_020acc34 - readable. matched: src/arm9/FUN_020acc34.c
/* Update a player actor's movement and target yaw from directional input according to its move mode. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void PlayerActor_UpdateMoveYaw(PlayerMoveActor *actor, s32 input_dir)
{
    if (!actor->get_move_mode()) {
        actor->saved_facing_yaw = actor->facing_yaw;
        actor->move_yaw = PlayerActor_ComputeInputYaw(actor, input_dir);
        actor->target_yaw = actor->move_yaw;
        return;
    }
    if (actor->sub_move_state == 2)
        actor->target_yaw = PlayerActor_ComputeInputYaw(actor, input_dir);
}

#ifdef __cplusplus
}
#endif
