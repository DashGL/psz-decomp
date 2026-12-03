// FUN_020ab774 - readable. matched: src/arm9/FUN_020ab774.c
// Updates player lock-on reticles and target candidates each frame from interact
// hit slots, active hard-lock targets, and palette action hit scanners.
#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void FUN_020ab774(FcLockOnActor *actor) {
    FcLockOnHitRec hit_rec;
    FcLockOnVec cam_pos;
    int pair_interact[3], primary_pos[3], pair_scan[3], target_pos[3];
    FcLockOnVec vec_interact, vec_primary, vec_scan;
    int shared_height;
    int delta_interact[2];
    int interact_height;
    int delta_primary[2], delta_scan[2];
    int idx;
    FcCameraTableMgr *cam_mgr;

    for (idx = 0; idx < 7; idx++) {
        if (actor->reticles[idx]) {
            if (!FC_ReticleIsVisible(actor->reticles[idx]))
                actor->reticle_active[idx] = 0;
            FC_ReticleSetVisible(actor->reticles[idx], 0);
        }
    }

    actor->reticle_count = 0;
    actor->candidate_count = 0;
    actor->slot0_count = 0;
    actor->primary_x = 0;
    actor->primary_y = 0;
    actor->primary_z = 0;

    cam_mgr = FC_LOCKON_CAM_MGR;
    if (cam_mgr && !FC_ActorIsIncapacitated(actor) && !FC_ActorIsDead(actor)) {
        FcCameraPose *cam = cam_mgr->cams[cam_mgr->active_cam];
        if (cam) {
            FcHitSlotInfo *slot;
            int found_locked;
            cam_pos = cam->pos;
            shared_height = 4096;

            slot = FC_ActorGetHitSlotInfo(actor, 3);
            if (slot && slot->hit_count &&
                FC_WeaponColGetHitPoint(slot, 0, pair_interact) == 1 &&
                FC_WeaponColReadHit(slot, 0, &hit_rec) == 1 &&
                actor->reticle_count < 7 &&
                actor->reticles[actor->reticle_count]) {
                delta_interact[0] = cam_pos.x - pair_interact[0];
                delta_interact[1] = cam_pos.z - pair_interact[1];
                FC_Vec2NormalizeArr(delta_interact);
                pair_interact[0] += delta_interact[0];
                pair_interact[1] += delta_interact[1];
                FC_LockOnHitRecCopy(&actor->hit_recs[actor->reticle_count], &hit_rec);
                {
                    int target_id = actor->hit_recs[actor->reticle_count].target_id;
                    interact_height = 4096;
                    FC_TargetDefaultHeightGet(target_id, &interact_height);
                }
                FC_ReticleSetIconKind(actor->reticles[actor->reticle_count], 5);
                FC_Vec3SetRaw(&vec_interact, pair_interact[0], interact_height, pair_interact[1]);
                FC_ReticleSetWorldPos(actor->reticles[actor->reticle_count], &vec_interact);
                if (!actor->reticle_active[actor->reticle_count])
                    FC_ReticlePlayPopAnim(actor->reticles[actor->reticle_count]);
                FC_ReticleSetVisible(actor->reticles[actor->reticle_count], 1);
                actor->reticle_active[actor->reticle_count] = 1;
                actor->reticle_count++;
            }

            found_locked = 0;
            if (actor->lock_mode == 2 && actor->reticle_count < 7) {
                FcLockOnTarget *target = FC_EntityAsLockOnTarget(FC_EntityTableLookup(FC_EntityTableMgr, actor->primary_id));
                int sub_part = actor->primary_rec.sub_part;
                if (target && FC_TargetGetBonePos(target, sub_part, primary_pos)) {
                    int dx = primary_pos[0] - actor->pos_x;
                    int dz = primary_pos[2] - actor->pos_z;
                    found_locked = 1;
                    delta_primary[0] = dx;
                    delta_primary[1] = dz;
                    FC_Vec2NormalizeInt(delta_primary);
                    actor->primary_x = primary_pos[0];
                    actor->primary_z = primary_pos[2];
                    target->get_lock_height(actor->primary_rec.sub_part, &shared_height);
                    FC_Vec3SetRaw(&vec_primary, actor->primary_x, shared_height, actor->primary_z);
                    FC_ReticleSetWorldPos(actor->reticles[actor->reticle_count], &vec_primary);
                    if (!actor->reticle_active[actor->reticle_count])
                        FC_ReticlePlayPopAnim(actor->reticles[actor->reticle_count]);
                    FC_ReticleSetVisible(actor->reticles[actor->reticle_count], 1);
                    actor->reticle_active[actor->reticle_count] = 1;
                    actor->reticle_count++;
                }
            }

            if (!found_locked) {
                actor->primary_id = -1;
                actor->primary_range = 0;
            }

            actor->candidate_count = 0;
            actor->slot0_count = 0;

            for (idx = 0; idx < 3; idx++) {
                int page = FC_HudGetActivePage(FC_HudMgrGetInstance());
                if (page >= 0 && page < 2) {
                    int action_kind = -1;
                    if (actor->slot_order[page][idx] > -1 && actor->slot_order[page][idx] < 3)
                        action_kind = FC_HudGetSlotAction(FC_HudMgrGetInstance(), actor->slot_order[page][idx]);
                    slot = FC_ActorGetHitSlotInfo(actor, actor->slot_order[page][idx]);
                    if (slot && actor->reticle_count < 7 && action_kind >= 0 && action_kind < 44 && FC_ActionLockOnFlags[action_kind]) {
                        u8 hit_total = slot->hit_count;
                        u8 hit_idx;
                        FC_MemZero(pair_scan, 12);
                        for (hit_idx = 0; hit_idx < hit_total; hit_idx++) {
                            if (FC_WeaponColGetHitPoint(slot, hit_idx, pair_scan) == 1 &&
                                actor->reticle_count < 7 &&
                                actor->reticles[actor->reticle_count]) {
                                int is_unique = 1;
                                if (FC_WeaponColReadHit(slot, hit_idx, &hit_rec) == 1) {
                                    int dup_idx;
                                    for (dup_idx = 0; dup_idx < actor->reticle_count; dup_idx++) {
                                        if (hit_rec.target_id == actor->hit_recs[dup_idx].target_id ||
                                            hit_rec.target_id == actor->primary_id) {
                                            is_unique = 0;
                                            break;
                                        }
                                    }
                                    if (is_unique == 1) {
                                        int sub_part;
                                        u32 target_id;
                                        FcLockOnTarget *target;
                                        delta_scan[0] = cam_pos.x - pair_scan[0];
                                        delta_scan[1] = cam_pos.z - pair_scan[1];
                                        FC_Vec2NormalizeArr(delta_scan);
                                        if (!actor->candidate_count && actor->primary_id == -1 && actor->action_state != 15) {
                                            actor->primary_x = pair_scan[0];
                                            actor->primary_z = pair_scan[1];
                                            actor->primary_id = hit_rec.target_id;
                                            actor->primary_range = actor->slot_range[page][actor->slot_order[page][idx]];
                                            FC_LockOnHitRecCopy(&actor->primary_rec, &hit_rec);
                                        }
                                        pair_scan[0] += delta_scan[0];
                                        pair_scan[1] += delta_scan[1];
                                        FC_LockOnHitRecCopy(&actor->hit_recs[actor->reticle_count], &hit_rec);
                                        switch (actor->slot_order[page][idx]) {
                                        case 0:
                                            FC_ReticleSetIconKind(actor->reticles[actor->reticle_count], 1);
                                            break;
                                        case 1:
                                            FC_ReticleSetIconKind(actor->reticles[actor->reticle_count], 4);
                                            break;
                                        case 2:
                                            FC_ReticleSetIconKind(actor->reticles[actor->reticle_count], 2);
                                            break;
                                        }
                                        sub_part = actor->hit_recs[actor->reticle_count].sub_part;
                                        target_id = actor->hit_recs[actor->reticle_count].target_id;
                                        target = FC_EntityAsLockOnTarget(FC_EntityTableLookup(FC_EntityTableMgr, target_id));
                                        if (target) {
                                            target->get_lock_height(sub_part, &shared_height);
                                            FC_TargetGetBonePos(target, sub_part, target_pos);
                                            pair_scan[0] = target_pos[0];
                                            pair_scan[1] = target_pos[2];
                                        } else
                                            FC_TargetDefaultHeightGet(target_id, &shared_height);
                                        FC_Vec3SetRaw(&vec_scan, pair_scan[0], shared_height, pair_scan[1]);
                                        FC_ReticleSetWorldPos(actor->reticles[actor->reticle_count], &vec_scan);
                                        if (!actor->reticle_active[actor->reticle_count])
                                            FC_ReticlePlayPopAnim(actor->reticles[actor->reticle_count]);
                                        FC_ReticleSetVisible(actor->reticles[actor->reticle_count], 1);
                                        actor->reticle_active[actor->reticle_count] = 1;
                                        actor->reticle_count++;
                                        actor->candidate_count++;
                                        if (!actor->slot_order[page][idx])
                                            actor->slot0_count++;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
