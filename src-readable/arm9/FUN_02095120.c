// FUN_02095120 - readable. matched: src/arm9/FUN_02095120.c
//
// Validates a field actor's root-motion or current position against stage
// floor collision, clamping out-of-bounds root motion or restoring to a safe
// or default spawn coordinate.

#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldActor_ClampRootMotion(FcMotionActor *actor)
{
    int matrix[12], rotation[9];
    VecFx32 sample;
    FcMeleeItemBuf item;
    VecFx32 current, previous;
    u16 tag;
    void *spawn_mgr;
    FcActorPart *part = actor->part;

    if (!part)
        return;
    if (FC_ModelPartHasRootMotion(part, 0)) {
        if (FC_ModelPartGetMatrix(actor->part, 0, matrix, rotation) == 1) {
            vec3_set(&sample, matrix[9], actor->pos.y, matrix[11]);
            if (FC_StageFloorProbe(&sample, 256))
                return;
            if (actor->action_state == 12 && actor->read_equip_item(item.words)) {
                if (item.bytes[1] == 4 && (item.words[1] & 15) == 2 &&
                    FC_ModelPartGetFrame(actor->part, 0) < 0x18000) {
                    actor->part->part_flags &= ~4U;
                    return;
                }
            }
            if (actor->action_state == 12 && actor->read_equip_item(item.words)) {
                if (item.bytes[1] == 7 && (item.words[1] & 15) == 1) {
                    actor->part->part_flags &= ~4U;
                    return;
                }
            }
            if (actor->action_state == 15 && FC_ModelPartGetFrame(actor->part, 0) < 8192) {
                actor->part->part_flags &= ~4U;
                return;
            }
            actor->part->part_flags |= 4;
        } else
            actor->part->part_flags &= ~4U;
    } else {
        actor->part->part_flags &= ~4U;
        vec3_set(&current, actor->pos.x, actor->pos.y, actor->pos.z);
        if (FC_StageFloorProbe(&current, 256))
            return;
        vec3_set(&previous, actor->prev_pos.x, actor->prev_pos.y, actor->prev_pos.z);
        if (!FC_StageFloorProbe(&current, 256)) {
            if (FC_ENUM_BOOL(actor->status_flags & 8) == FC_BOOL_FALSE) {
                spawn_mgr = FC_StageSpawnMgr;
                VecFx32 fallback = FC_ZeroVec3Const;
                tag = 0;
                if (!spawn_mgr)
                    return;
                FC_StageSpawnGetDefaultPos(spawn_mgr, &fallback, &tag);
                actor->pos.x = fallback.x;
                actor->pos.y = fallback.y;
                actor->pos.z = fallback.z;
            } else
                FC_Vec3Assign(&actor->pos, &actor->safe_pos);
        } else
            FC_Vec3Assign(&actor->pos, &actor->prev_pos);
    }
}

#ifdef __cplusplus
}
#endif
