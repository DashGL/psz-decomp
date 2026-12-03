// FUN_020752bc - readable. matched: src/arm9/FUN_020752bc.c
//
// Ticks a field actor's movement and action state machine (idle, walk, warp,
// attack/combo states, and root-motion matrix sync) before running post-update.

#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldActor_UpdateState(FcFieldActor *actor)
{
    FcActorItemBuf item;
    int matrix[12], rotation[9];
    VecFx32 pos_warp0, pos_warp18;
    int warp_flag;
    FcActorActionFn callback;
    FcActorPart *part;

    if (actor->is_ready()) {
        switch (FC_AS_UINT(actor->action_state)) {
        case 0:
            actor->status_flags &= ~1;
            actor->status_flags &= ~256;
            if (!actor->lock_timer)
                FC_ActorIdleUpdate(actor);
            if (FC_ENUM_BOOL(actor->status_flags & 0x04000000)) {
                warp_flag = actor->warp_flag;
                vec3_copy(&pos_warp0, &actor->pos);
                if (FC_ActorTryStartWarp(actor, &pos_warp0, actor->yaw, warp_flag)) {
                    actor->status_flags &= ~0x04000000;
                    actor->status_flags |= 0x20000000;
                }
            }
            break;
        case 3:
            if (!actor->lock_timer)
                FC_ActorIdleUpdate(actor);
            else {
                FC_ActorStepTowardTarget(FC_AS_MOVE_ACTOR(actor));
                FC_ActorApplyVelocity(actor);
            }
            actor->status_flags &= ~1;
            actor->status_flags &= ~256;
            break;
        case 5:
        case 6:
            FC_ActorStepAction(actor);
            actor->move_speed = actor->base_speed;
            if (FC_ENUM_BOOL(actor->status_flags & 16384))
                actor->move_speed >>= 1;
            actor->status_flags &= ~1;
            actor->status_flags &= ~256;
            break;
        case 12:
        case 15:
            FC_ActorStepAction(actor);
            if (!FC_ActorIsAnimating(actor)) {
                actor->pos.x = actor->prev_pos.x;
                actor->pos.z = actor->prev_pos.z;
                FC_Vec3Assign(&actor->target_pos, &actor->pos);
                FC_ActorSetFacingYaw(actor, actor->target_yaw);
                actor->action_state = 0;
                actor->next_mode = 0;
            }
            break;
        case 9:
            if (actor->equip_sub.read_active_item(item.words) && item.bytes[1] == 16) {
                part = actor->part;
                if (part && FC_ModelPartGetFrame(part, 0) >= 40960) {
                    callback = actor->action_cb;
                    if (callback) {
                        callback(actor, 0);
                        actor->action_cb = 0;
                    }
                }
            }
            FC_ActorStepAction(actor);
            part = actor->part;
            if (part && FC_ModelPartCheckEvent(part, 0)) {
                actor->pos.x = actor->prev_pos.x;
                actor->pos.z = actor->prev_pos.z;
                FC_Vec3Assign(&actor->target_pos, &actor->pos);
            }
            if (!FC_ActorIsAnimating(actor)) {
                FC_ActorSetFacingYaw(actor, actor->target_yaw);
                actor->action_state = 0;
                actor->next_mode = 0;
            }
            break;
        case 10:
        case 11:
        case 13:
            FC_ActorStepAction(actor);
            part = actor->part;
            if (part && FC_ModelPartCheckEvent(part, 0)) {
                actor->pos.x = actor->prev_pos.x;
                actor->pos.z = actor->prev_pos.z;
                FC_Vec3Assign(&actor->target_pos, &actor->pos);
            }
            if (!FC_ActorIsAnimating(actor)) {
                FC_ActorSetFacingYaw(actor, actor->target_yaw);
                actor->action_state = 0;
                actor->next_mode = 0;
            }
            break;
        case 18:
            if (!FC_ActorIsAnimating(actor) && FC_ENUM_BOOL(actor->status_flags & 0x20000000)) {
                warp_flag = actor->warp_flag;
                vec3_copy(&pos_warp18, &actor->pos);
                FC_ActorFinishWarp(actor, &pos_warp18, actor->yaw, warp_flag);
                actor->status_flags &= ~0x20000000;
            }
            break;
        }
        part = actor->part;
        if (part && !FC_ENUM_BOOL(actor->status_flags & 1)) {
            if (FC_ModelPartIsDone(part, 0)) {
                actor->pos.x = actor->prev_pos.x;
                actor->pos.z = actor->prev_pos.z;
                FC_Vec3Assign(&actor->target_pos, &actor->pos);
            } else {
                part = actor->part;
                if (!FC_ENUM_BOOL(part->part_flags & 1)) {
                    actor->pos.x = actor->prev_pos.x;
                    actor->pos.z = actor->prev_pos.z;
                    FC_Vec3Assign(&actor->target_pos, &actor->pos);
                } else if (FC_ModelPartGetMatrix(part, 0, matrix, rotation) == 1) {
                    actor->prev_pos.x = matrix[9];
                    actor->prev_pos.z = matrix[11];
                }
            }
        }
    } else
        FC_Vec3Assign(&actor->target_pos, &actor->pos);
    FC_ActorPostUpdate(actor);
}

#ifdef __cplusplus
}
#endif
