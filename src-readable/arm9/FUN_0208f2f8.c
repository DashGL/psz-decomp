// FUN_0208f2f8 - readable. matched: src/arm9/FUN_0208f2f8.c
/* Face the player toward the locked target (triggering special-target FX if applicable) and run default attack. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 PlayerAction_DefaultAttack(DefaultAttackActor *actor)
{
    TargetLockDesc lock_desc;
    s32 pos_xz[3];
    VecFx32 aim_pos;

    if (actor) {
        ActionLockList *lock_list = PlayerLock_GetList(actor, 3);
        if (lock_list && lock_list->active_count && PlayerLock_GetTargetPos(lock_list, 0, pos_xz)) {
            aim_pos.x = pos_xz[0];
            aim_pos.y = 0;
            aim_pos.z = pos_xz[1];
            PlayerActor_FacePosition(actor, &aim_pos);
            actor->locked_yaw = actor->facing_yaw;
            if (PlayerLock_GetTargetDesc(lock_list, 0, &lock_desc)) {
                TargetResourceDesc *target_res = UIV7_AS_PTR(TargetResourceDesc, TargetRes_FindById(lock_desc.resource_id));
                if (target_res && target_res->kind == TARGET_RES_KIND_SPECIAL)
                    PlayerActor_TriggerTargetFx(actor, aim_pos);
            }
        }
        return actor->exec_default_attack();
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
