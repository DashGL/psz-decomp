// FUN_0207088c - readable. matched: src/arm9/FUN_0207088c.c
/* Query a target position via vtable slot 29, compute and store yaw, or return fallback yaw. */
#include <psz_game_v6.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 ActorAction_QueryTargetYaw(G6PlayerActor *actor, u32 query_arg)
{
    VecFx32 target_pos;
    s32 computed_yaw;

    if (G6_AS_YAW_QUERY_VOBJ(actor)->queryTargetPos(&target_pos, query_arg) == 1) {
        computed_yaw = ActorAction_ComputeYawFromPos(actor, &target_pos);
        actor->target_yaw = G6_AS_U16(computed_yaw);
        actor->yaw = actor->target_yaw;
        return computed_yaw;
    }
    return actor->fallback_yaw;
}

#ifdef __cplusplus
}
#endif
