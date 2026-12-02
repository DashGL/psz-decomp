// FUN_02094638 - readable. matched: src/arm9/FUN_02094638.c
/* Apply a movement vector to a field actor, broadcast periodic move sync packets, and step motion. */
#include <psz_ui_v6.h>

void FieldActor_SyncMoveAndStep(FieldPlayerActor *actor, s32 move_mode, VecFx32 *move_vec)
{
    if (actor) {
        VecFx32 vec_copy;
        s32 vz = move_vec->z;
        s32 vy = move_vec->y;
        s32 vx = move_vec->x;

        vec_copy.x = vx;
        vec_copy.y = vy;
        vec_copy.z = vz;
        UiV6_ActorApplyMoveVec(actor, &vec_copy);
        if (actor->sync_ticks % FIELD_ACTOR_SYNC_INTERVAL == 0)
            UiV6_NetSendMoveSync(&g_FieldMoveSyncCtx, actor->actor_id, move_vec, move_mode,
                actor->sync_state, actor->move_angle);
        UiV6_ActorStepMotion(actor, move_mode, actor->motion_param);
    }
}
